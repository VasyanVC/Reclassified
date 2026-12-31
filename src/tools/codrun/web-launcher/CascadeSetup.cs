using System.Text;
using System.Text.Json;
using System.Text.RegularExpressions;

internal sealed partial class Shell
{
    private string? chosenTitle, chosenGame, chosenUpdate, chosenFirmware;
    private string? chosenGameVersion, chosenUpdateVersion, chosenGameOrigin, chosenFirmwareVersion;
    private readonly List<string> setupDirectories = [];

    private sealed record SourceChoice(string name, string title, string version, string[] languages);
    private sealed record ArchiveSource(string kind, string title, string version, string path);
    private sealed record ArchiveChoice(string directory, ArchiveSource[] sources);

    private static string SourceVersion(string value)
    {
        return Version.TryParse(value, out var version) ? $"{version.Major}.{version.Minor:D2}" : "";
    }

    private SourceChoice SelectGameSources(string origin, ArchiveSource[] sources)
    {
        var name = Path.GetFileName(origin);
        var source = sources.FirstOrDefault(item => item.kind == "update") ?? sources[0];
        if (chosenTitle != source.title)
        {
            chosenGame = chosenGameVersion = chosenGameOrigin = chosenUpdate = chosenUpdateVersion = null;
            chosenTitle = null;
        }
        if (source.title is not (TitleId or UsId or EuId or JpId))
        {
            ReleaseUnusedArchives();
            return new(name, source.title, SourceVersion(source.version), []);
        }
        chosenTitle = source.title;
        foreach (var item in sources)
        {
            if (item.kind == "update") (chosenUpdate, chosenUpdateVersion) = (item.path, SourceVersion(item.version));
            else (chosenGame, chosenGameVersion, chosenGameOrigin) = (item.path, SourceVersion(item.version), origin);
        }
        ReleaseUnusedArchives();
        return new(name, source.title, chosenUpdateVersion ?? chosenGameVersion ?? "", EditionLanguages(source.title));
    }

    // Keep an extracted base and patch until neither selected path needs them.
    // Only directories returned by this session's archive importer are tracked.
    private void ReleaseUnusedArchives()
    {
        for (var index = setupDirectories.Count - 1; index >= 0; --index)
        {
            string directory = setupDirectories[index];
            string root = Path.TrimEndingDirectorySeparator(Path.GetFullPath(directory));
            bool Uses(string? path) => path != null &&
                (string.Equals(root, Path.GetFullPath(path), StringComparison.OrdinalIgnoreCase) ||
                 Path.GetFullPath(path).StartsWith(root + Path.DirectorySeparatorChar, StringComparison.OrdinalIgnoreCase));
            if (Uses(chosenGame) || Uses(chosenUpdate) || Uses(chosenFirmware)) continue;
            RemoveSetupDirectory(directory);
            if (!Directory.Exists(directory)) setupDirectories.RemoveAt(index);
        }
    }

    private async Task<SourceChoice> StageGameSource(string path)
    {
        var result = await Native("source-check:" + path);
        var kind = Regex.Match(result, @"(?m)^(game|update) (PCS[A-Z]\d{5})[ \t]+([^\r\n ]*)");
        if (!kind.Success) throw new InvalidOperationException("Не удалось определить тип выбранного источника.");
        return SelectGameSources(path, [new(kind.Groups[1].Value, kind.Groups[2].Value, kind.Groups[3].Value, path)]);
    }

    private static string ArchiveTempRoot()
    {
        // The archive importer returns an absolute, resolved path. Resolve
        // redirected temp folders too, without following an extraction link.
        var path = Path.TrimEndingDirectorySeparator(Path.GetFullPath(Path.GetTempPath()));
        var root = Path.GetPathRoot(path)!;
        var resolved = root;
        foreach (var part in path[root.Length..].Split(Path.DirectorySeparatorChar, StringSplitOptions.RemoveEmptyEntries))
        {
            var directory = new DirectoryInfo(Path.Combine(resolved, part));
            resolved = directory.ResolveLinkTarget(true)?.FullName ?? directory.FullName;
        }
        return resolved;
    }

    private static void RemoveSetupDirectory(string path)
    {
        try
        {
            var directory = new DirectoryInfo(Path.GetFullPath(path));
            if (directory.Exists && directory.Name.StartsWith("reclassified-source-", StringComparison.Ordinal) &&
                string.Equals(directory.Parent?.FullName, ArchiveTempRoot(), StringComparison.OrdinalIgnoreCase) &&
                (directory.Attributes & FileAttributes.ReparsePoint) == 0)
                directory.Delete(recursive: true);
        }
        catch (IOException error) { Console.Error.WriteLine(error.Message); }
        catch (UnauthorizedAccessException error) { Console.Error.WriteLine(error.Message); }
    }

    private void DiscardSources()
    {
        chosenTitle = chosenGame = chosenUpdate = chosenFirmware = chosenGameVersion = chosenUpdateVersion = null;
        chosenGameOrigin = chosenFirmwareVersion = null;
        // A temporary file lock may disappear by the next selection or close.
        ReleaseUnusedArchives();
    }

    private async Task<SourceChoice> StageArchive(string path)
    {
        var result = Regex.Match(await Native("source-archive:" + path), @"(?m)^archive-result (\{[^\r\n]+\})");
        var archive = result.Success ? JsonSerializer.Deserialize<ArchiveChoice>(result.Groups[1].Value) : null;
        if (archive is null || archive.sources.Length == 0) throw new InvalidOperationException("Файлы игры в архиве не найдены.");
        setupDirectories.Add(archive.directory);
        return SelectGameSources(path, archive.sources);
    }
    private const string TitleId = "PCSB00232";
    private const string UsId = "PCSE00097";
    private const string JpId = "PCSG00135";
    private const string EuId = "PCSB00213";
    private static string[] EditionLanguages(string id) => id switch {
        JpId => ["japanese"], UsId => ["english_us"], EuId => ["english_gb","german","french","italian","spanish"],
        _ => ["russian","polish"]
    };
    private static string InstalledVersion(string library, string id)
    {
        var path = Path.Combine(library,"decrypted",id,"version");
        return File.Exists(path) ? File.ReadAllText(path).Trim() : "";
    }
    private static string Assets(string library, string id, string? version = null) =>
        Path.Combine(library,"decrypted",id,(version ?? InstalledVersion(library,id)) == "1.00" ? "app0" : "app0_patched");
    private static string Edition(JsonElement state) =>
        state.GetProperty("settings").TryGetProperty("codbod_edition", out var id) && id.GetString() is UsId or EuId or JpId ? id.GetString()! : TitleId;

    private static void EnsureDefaultProfile()
    {
        var root = Environment.GetEnvironmentVariable("ATIV_CODBOD_LEGACY_PROFILE");
        var library = Environment.GetEnvironmentVariable("ATIV_DUMP");
        if (string.IsNullOrEmpty(root) || string.IsNullOrEmpty(library)) return;
        var fs = Path.Combine(root, "fs");
        Directory.CreateDirectory(fs);
        Directory.CreateDirectory(Path.Combine(root,"launcher"));
        void CreateMissing(string path, string value)
        {
            if (File.Exists(path)) return;
            using var file = new FileStream(path,FileMode.CreateNew,FileAccess.Write);
            using var writer = new StreamWriter(file, new UTF8Encoding(false));
            writer.WriteLine(value);
        }
        var settings = Path.Combine(root, "settings.ini");
        // Only the first player gets the starter values. Never merge them on resume,
        // import, device changes or repair of an older profile with a missing INI.
        if (!File.Exists(settings))
        {
            var step = Path.Combine(root, "setup-step.txt");
            var store = Environment.GetEnvironmentVariable("ATIV_CODBOD_PROFILE_STORE");
            var first = !File.Exists(Path.Combine(root, "profile-name.txt"))
                && !File.Exists(Path.Combine(root, "playtime-sessions.txt"))
                && !Directory.Exists(Path.Combine(fs, "savedata0"))
                && !File.Exists(Path.Combine(root, "launcher", "settings.ini"))
                && !File.Exists(Path.Combine(root, "hud-presets.json"))
                && !File.Exists(Path.Combine(root, "outputs.json"))
                && (!File.Exists(step) || ReadSetupStep(step) == 0)
                && (string.IsNullOrEmpty(store) || !Directory.Exists(store)
                    || (!File.Exists(Path.Combine(store, "default-deleted"))
                        && !File.Exists(Path.Combine(store, "active.txt"))
                        && !Directory.EnumerateDirectories(store).Any(p => File.Exists(Path.Combine(p, "profile-name.txt")))));
            if (first)
            {
                using var template = typeof(Shell).Assembly.GetManifestResourceStream("Reclassified.FirstProfile")
                    ?? throw new InvalidDataException("Missing first profile settings.");
                CreateMissing(step, "0");
                // Publish only the complete file. An interrupted write can be retried.
                var staging = Path.Combine(root, Path.GetRandomFileName());
                var output = new FileStream(staging, FileMode.CreateNew, FileAccess.Write);
                try
                {
                    using (output) template.CopyTo(output);
                    File.Move(staging, settings);
                }
                catch (IOException) when (File.Exists(settings)) { /* Another instance won. */ }
                finally { File.Delete(staging); }
            }
            else CreateMissing(settings, "input_mode = kbm");
        }
        var link = Path.Combine(fs, "app0.link");
        if (File.Exists(link)) return;
        var installed = new[]{TitleId, UsId, EuId, JpId}.FirstOrDefault(id => Directory.Exists(Assets(library,id)));
        var mount = installed is UsId or EuId or JpId ? Assets(library,installed) : Path.Combine(library,"decrypted",TitleId,"recomp","fs","app0");
        CreateMissing(link, Path.GetRelativePath(fs,mount));
    }
    private sealed record Installation(string game, string firmware, bool prepared, string edition, string version, string[] editions, Dictionary<string,string> versions, bool localCopy, bool managed, bool pendingImport);
    private static string CacheDir(JsonElement state) => state.GetProperty("shaderCachePath").GetString() ?? "";
    private static string SelectedBinary(string id, string version) => Path.Combine(Environment.GetEnvironmentVariable("RECOMP_FROZEN_BUILD") ?? AppContext.BaseDirectory,
        "game_" + Environment.GetEnvironmentVariable("ATIV_CODBOD_BIN") + (version == "1.00" ? $"_{id}_100.exe" : id == UsId ? "_us.exe" : ".exe"));

    private static string Fingerprint(string path)
    {
        var file = new FileInfo(path);
        return file.Exists ? $"{file.FullName}|{file.Length}|{file.LastWriteTimeUtc.Ticks}" : "";
    }

    private static string PreparedModules(JsonElement state) =>
        Path.Combine(CacheDir(state), $"prepared-{Edition(state)}.spvpack");

    private static string ShaderStamp(JsonElement state, string? version = null)
    {
        var root = state.GetProperty("libraryPath").GetString()!;
        var cache = CacheDir(state);
        var binaryPath = SelectedBinary(Edition(state), version ?? InstalledVersion(root,Edition(state)));
        var binary = Fingerprint(binaryPath);
        if (binary.Length == 0 || !Directory.Exists(cache)) return "";
        // Drivers identify their own compiled shader objects. The receipt additionally binds the
        // verified run to its game, locally recorded shader set, and rendering scale.
        binary += "\nGPU " + OutputDevices.DriverStamp() + "\n" + Edition(state) + "\n" + Fingerprint(PreparedModules(state))
            + "\n" + Fingerprint(Path.Combine(cache,"recipes.txt"));
        // Remembering another version while FSR is off does not change the shader set.
        var settings = state.GetProperty("settings");
        var mode = settings.GetProperty("codbod_fsr_mode").GetString();
        if (mode != "0")
            binary += "\nFSR " + (settings.TryGetProperty("codbod_fsr_version", out var fsr) ? fsr.GetString() : "3.1.6");
        return string.Join("\n", binary, Fingerprint(Path.Combine(root, "decrypted", Edition(state), "elf", "eboot.bin.elf")),
            Fingerprint(Path.Combine(Path.GetDirectoryName(binaryPath)!, "shaders.txt")),
            settings.GetProperty("render_scale").GetString(),
            mode,
            settings.GetProperty("codbod_world_grid").GetString(),
            settings.GetProperty("codbod_shadow_atlas").GetString(),
            settings.GetProperty("shadow_filter").GetString(),
            settings.GetProperty("full_res_world").GetString(),
            (settings.TryGetProperty("launcher_renderer", out var renderer) ? (renderer.GetString() ?? "") : ""),
            (settings.TryGetProperty("launcher_display_output", out var displayOutput) ? (displayOutput.GetString() ?? "") : ""),
            // Keep the legacy field position. Audio routing cannot change a graphics pipeline.
            string.Empty,
            File.Exists(Path.Combine(cache,"warm.txt")) ? File.ReadLines(Path.Combine(cache,"warm.txt")).FirstOrDefault() : "");
    }

    private static bool ShaderStampMatches(string saved, string expected)
    {
        if (expected.Length == 0) return false;
        if (saved == expected) return true;

        // Older stamps stored an endpoint ID on the penultimate line. Only that
        // field may differ, with the same bounds as ProfileOutputs.ReadOutputs.
        // Match all other characters, including the warm signature.
        int slot = expected.LastIndexOf('\n');
        int length = saved.Length - expected.Length;
        if (slot < 1 || expected[slot - 1] != '\n' || length is < 1 or > 1024) return false;
        if (!saved.AsSpan(0, slot).SequenceEqual(expected.AsSpan(0, slot)) ||
            !saved.AsSpan(slot + length).SequenceEqual(expected.AsSpan(slot))) return false;
        for (int i = slot; i < slot + length; i++)
            if (char.IsControl(saved[i])) return false;
        return true;
    }

    private static Installation InspectInstallation(JsonElement state)
    {
        var library = state.GetProperty("libraryPath").GetString()!;
        bool Ready(string title, string version)
        {
            var path = Path.Combine(library, "decrypted", title);
            return (version is "1.00" or "1.02") &&
                File.Exists(Path.Combine(path,"elf","eboot.bin.elf")) && !File.Exists(Path.Combine(path,"unsupported")) &&
                File.Exists(SelectedBinary(title,version)) &&
                new[]{"game","libc","libgpu_es4","libgxm_es4","libfios2"}.All(m => File.Exists(Path.Combine(path,"recomp",m+".img"))) &&
                ((title == TitleId && version == "1.02") || File.Exists(Path.Combine(path,"recomp","cascade.entry")) ||
                 File.Exists(Path.Combine(path,"analysis","eboot.data.json")));
        }
        // One read per region per inspection. Never carry installation state across requests.
        var versions = new Dictionary<string,string>();
        var editions = new List<string>();
        foreach (var region in new[]{TitleId, UsId, EuId, JpId})
        {
            var version = InstalledVersion(library,region);
            if (!Ready(region,version)) continue;
            var assets = Assets(library,region,version);
            var voice = region == JpId ? "ja" : region == TitleId ? "ru" : "en";
            if (version == "1.02" && !File.Exists(Path.Combine(assets,"patch1.psa"))) continue;
            if (new[]{"build.psa","eboot.bin.elf","sce_sys/param.sfo",$"audio/vo/vo_ops_{voice}.fsb"}
                .All(file => File.Exists(Path.Combine(assets,file)))) { editions.Add(region); versions.Add(region,version); }
        }
        var id = Edition(state);
        var ready = editions.Contains(id);
        var gameVersion = ready ? versions[id] : "";
        var installed = SonyPup.InstalledVersion(library);
        var cache = CacheDir(state);
        var stamp = Path.Combine(cache, "reclassified-preflight.txt");
        var prepared = ready && installed != null && Directory.Exists(cache) && File.Exists(stamp) && File.Exists(PreparedModules(state)) &&
            File.Exists(Path.Combine(cache,"warm.txt")) && ShaderStampMatches(File.ReadAllText(stamp), ShaderStamp(state,gameVersion));
        return new(ready ? id + " · " + gameVersion : "", installed ?? "", prepared, ready ? id : "", ready ? gameVersion : "", editions.ToArray(), versions,
            ready && installed != null && ReadOrigins(library).localCopies?.GetValueOrDefault(id) == gameVersion, ManagedByRL, PendingEasySetup() != null);
    }

    private async Task<SourceChoice> StageSelectedFolder(string root, string? language)
    {
        var parts = new List<ArchiveSource>();
        try
        {
            var folders = await Task.Run(() => GameFolderSearch.Find(root));
            foreach (var folder in folders)
            {
                // Use the existing native SFO reader and version checks, never the path as a hint.
                var source = await CheckFolder(folder);
                if (parts.Any(p => p.kind == source.kind || p.title != source.title))
                    throw new InvalidDataException("Ambiguous game selection.");
                parts.Add(source);
            }
        }
        catch (Exception error) when (error is InvalidDataException or IOException or UnauthorizedAccessException)
        {
            throw new InvalidDataException(DialogCopy(DialogLabel.GameLayout, language), error);
        }

        // Do not change the draft until all components have passed validation.
        if (parts.Count == 2 && parts[0].kind == "update") parts.Reverse();
        if (parts.Count == 1 && parts[0].kind == "game" && chosenGame != null)
            chosenUpdate = chosenUpdateVersion = null;
        return SelectGameSources(root, parts.ToArray());
    }

    private async Task<object?> ChooseSource(string kind, string? uiLocale)
    {
        if (kind == "rl") return await StageRecompInputs();
        if (kind == "folder")
        {
            using var picker = new FolderBrowserDialog { Description = DialogCopy(DialogLabel.Folder, uiLocale), UseDescriptionForTitle = true };
            if (picker.ShowDialog(this) != DialogResult.OK) return null;
            return await StageSelectedFolder(picker.SelectedPath, uiLocale);
        }
        if (kind == "system-folder") return await SelectPreparedSystem(uiLocale);
        if (kind is not ("firmware" or "package")) throw new InvalidOperationException("Неизвестный тип файла.");
        using var file = new OpenFileDialog { Filter = kind == "firmware" ? "PUP (*.pup)|*.pup" :
            "PlayStation (*.pkg, *.zip, *.7z, *.rar)|*.pkg;*.zip;*.7z;*.rar" };
        file.Title = DialogCopy(kind == "firmware" ? DialogLabel.Pup : DialogLabel.Package, uiLocale);
        if (file.ShowDialog(this) != DialogResult.OK) return null;
        if (kind == "firmware")
        {
            using var stream = File.OpenRead(file.FileName);
            var release = await SonyPup.Verify(stream);
            chosenFirmware = file.FileName;
            chosenFirmwareVersion = release.Version;
            return new { name = Path.GetFileName(file.FileName), version = chosenFirmwareVersion };
        }
        if (Path.GetExtension(file.FileName).ToLowerInvariant() is ".zip" or ".7z" or ".rar")
        {
            try { return await StageArchive(file.FileName); }
            catch (InvalidOperationException error)
            {
                throw new InvalidDataException(DialogCopy(DialogLabel.GameArchive, uiLocale), error);
            }
        }
        return await StageGameSource(file.FileName);
    }

    private async Task<JsonElement> InstallSources(string language, string expectedProfile)
    {
        if (language is not ("" or "russian" or "polish" or "english_us" or "english_gb" or "german" or "french" or "italian" or "spanish" or "japanese"))
            throw new InvalidOperationException("Выберите язык из списка языков игры.");
        var requiresGame = chosenGame != null || chosenUpdate != null || language.Length > 0;
        var initial = await ProfileState();
        if (initial.GetProperty("active").GetString() != expectedProfile)
            throw new InvalidOperationException("Активный профиль изменился.");
        var library = initial.GetProperty("libraryPath").GetString()!;
        var importing = chosenGame != null || chosenUpdate != null;
        if (chosenFirmware != null && Directory.Exists(chosenFirmware))
        {
            var from=chosenFirmware;
            await Task.Run(()=>SonyPup.CopyPrepared(from,library!));
            var installed=SonyPup.InstalledVersion(library!);
            if (installed != SonyPup.Current.Version) throw new InvalidDataException("PS Vita 3.74");
            RememberOrigin(library!, origin => origin with { software = from, softwareVersion = installed });
            chosenFirmware = chosenFirmwareVersion = null;
        }
        if (chosenFirmware != null)
        {
            // Recheck the selection and keep a read-only sharing lock through installation.
            var path = chosenFirmware;
            using var verified = File.OpenRead(path);
            var release = await SonyPup.Verify(verified, chosenFirmwareVersion);
            lastTaskLog = await Native("firmware:" + path);
            if (SonyPup.InstalledVersion(library!) != release.Version)
                throw new InvalidOperationException("Сначала установите системное ПО. Затем повторите проверку игры.");
            RememberOrigin(library!, origin => origin with { software = path, softwareVersion = release.Version });
            chosenFirmware = chosenFirmwareVersion = null;
        }
        if (requiresGame && SonyPup.InstalledVersion(initial.GetProperty("libraryPath").GetString()!) == null)
            throw new InvalidOperationException("Сначала установите системное ПО. Затем повторите проверку игры.");
        if (importing) MarkLocalCopy(library, chosenTitle!, null);
        if (chosenGame != null)
        {
            lastTaskLog = await Native((chosenUpdate == null ? "source-install:" : "source-stage:") + chosenGame);
            RememberOrigin(library!, origin => chosenTitle == JpId ? origin with { jpGame = chosenGameOrigin } : chosenTitle == EuId ? origin with { euGame = chosenGameOrigin } : chosenTitle == UsId ? origin with { usGame = chosenGameOrigin } : origin with { game = chosenGameOrigin });
            chosenGame = chosenGameOrigin = null;
        }
        if (chosenUpdate != null)
        {
            lastTaskLog = await Native("source-install:" + chosenUpdate);
            chosenUpdate = null;
        }
        var state = await ProfileState();
        if (state.GetProperty("active").GetString() != expectedProfile)
            throw new InvalidOperationException("Активный профиль изменился.");
        if (requiresGame)
        {
            var id = chosenTitle ?? (language == "japanese" ? JpId : language == "english_us" ? UsId : EditionLanguages(EuId).Contains(language) ? EuId : TitleId);
            if (!state.GetProperty("installation").GetProperty("editions").EnumerateArray().Any(item => item.GetString() == id))
                throw new InvalidOperationException("Проверьте файлы выбранного региона, версию игры и наличие базовой среды Reclassified.");
            if (language.Length == 0) language = EditionLanguages(id)[0];
            if (!EditionLanguages(id).Contains(language))
                throw new InvalidOperationException("Выбранный язык отсутствует в этом издании.");
            var root = state.GetProperty("libraryPath").GetString()!;
            RepairSetupMounts(state,root,id);
            var locale = language switch
            {
                "english_us" or "english_gb" => "en",
                "russian" => "ru", "polish" => "pl", "japanese" => "ja",
                "german" => "de", "french" => "fr", "italian" => "it", "spanish" => "es",
                _ => throw new InvalidOperationException("Unsupported game language.")
            };
            await Native($"settings-write:codbod_edition={id}\ngame_language={language}\nlauncher_language={locale}", expectedProfile: expectedProfile);
            state = await ProfileState();
            if (state.GetProperty("active").GetString() != expectedProfile)
                throw new InvalidOperationException("Активный профиль изменился.");
            // An inferred fallback is never an acknowledgement of a successful save.
            var saved = state.GetProperty("settings");
            if (state.TryGetProperty("inferredEdition", out _) ||
                state.GetProperty("installation").GetProperty("edition").GetString() != id ||
                saved.GetProperty("codbod_edition").GetString() != id ||
                saved.GetProperty("game_language").GetString() != language ||
                saved.GetProperty("launcher_language").GetString() != locale)
                throw new InvalidOperationException("Проверьте файлы выбранного региона, версию игры и наличие базовой среды Reclassified.");
            if (importing)
            {
                var version = state.GetProperty("installation").GetProperty("version").GetString();
                if (version is "1.00" or "1.02")
                {
                    MarkLocalCopy(library, id, version);
                    if (PendingEasySetup() != null)
                        SaveEasyReceipt(id, version == "1.02", false);
                    state = await ProfileState();
                    if (state.GetProperty("active").GetString() != expectedProfile)
                        throw new InvalidOperationException("Активный профиль изменился.");
                }
            }
        }
        DiscardSources();
        return state;
    }

    private static void RepairSetupMounts(JsonElement state, string root, string id)
    {
        // The retired default is still the template for new profiles and portable
        // storage. Only redirect the initial placeholder when its target is absent.
        var original = Path.Combine(root,"decrypted",TitleId,"recomp","fs","app0");
        var target = Assets(root,id);
        if (!Directory.Exists(target) || Directory.Exists(original) || File.Exists(original)) return;
        var owners = state.GetProperty("profiles").EnumerateArray()
            .Select(owner => owner.GetProperty("directory").GetString())
            .Append(Environment.GetEnvironmentVariable("ATIV_CODBOD_LEGACY_PROFILE"))
            .Distinct(StringComparer.OrdinalIgnoreCase);
        foreach (var baseline in owners)
        {
            if (string.IsNullOrEmpty(baseline) || !Path.IsPathFullyQualified(baseline)) continue;
            var fs = Path.Combine(baseline,"fs");
            var link = Path.Combine(fs,"app0.link");
            try
            {
                if (File.Exists(link) &&
                    (File.GetAttributes(baseline) & FileAttributes.ReparsePoint) == 0 &&
                    (File.GetAttributes(fs) & FileAttributes.ReparsePoint) == 0 &&
                    (File.GetAttributes(link) & FileAttributes.ReparsePoint) == 0)
                {
                    var text = File.ReadAllText(link).Trim();
                    if (text.Length > 0 &&
                        string.Equals(Path.GetFullPath(text, fs), Path.GetFullPath(original), StringComparison.OrdinalIgnoreCase))
                    {
                        var replacement = link + "." + Guid.NewGuid().ToString("N");
                        try
                        {
                            File.WriteAllText(replacement,Path.GetRelativePath(fs,target) + Environment.NewLine);
                            File.Move(replacement,link,true);
                        }
                        finally { File.Delete(replacement); }
                    }
                }
            }
            catch (Exception ex) when (ex is IOException or UnauthorizedAccessException or ArgumentException or NotSupportedException)
            {
                Console.Error.WriteLine($"Skipping app0.link repair for {baseline}: {ex.Message}");
            }
        }
    }

    private async Task<JsonElement> PrepareShaders(string expectedProfile)
    {
        var state = await ProfileState();
        if (state.GetProperty("active").GetString() != expectedProfile)
            throw new InvalidOperationException("Активный профиль изменился.");
        var setup = state.GetProperty("installation");
        if (string.IsNullOrEmpty(setup.GetProperty("game").GetString()) ||
            string.IsNullOrEmpty(setup.GetProperty("firmware").GetString())) throw new InvalidOperationException("Сначала завершите подготовку игры.");
        var cache = CacheDir(state);
        if (string.IsNullOrEmpty(cache)) throw new InvalidOperationException("Каталог шейдеров не задан.");
        var outputs = state.GetProperty("settings");
        var monitors = await Task.Run(() => DisplayInventory());
        lastTaskLog = await Native("prepare:" + setup.GetProperty("edition").GetString(), outputs: outputs, monitors: monitors,
            expectedProfile: expectedProfile);
        var match = Regex.Match(lastTaskLog, @"preflight ready: shaders=(\d+)/(\d+) missing=(\d+) failed=(\d+) scale_skipped=(\d+) pipelines=(\d+)/(\d+) blocked=(\d+) failed=(\d+)");
        int Count(int n) => int.Parse(match.Groups[n].Value);
        if (!match.Success || !lastTaskLog.Contains("prepared SPIR-V saved modules=", StringComparison.Ordinal)
            || !File.Exists(PreparedModules(state)) || Count(2) == 0 || Count(3) != 0 || Count(4) != 0 || Count(8) != 0 || Count(9) != 0 ||
            Count(1) + Count(5) < Count(2) || Count(6) < Count(7) || !Directory.Exists(cache) || !File.Exists(Path.Combine(cache,"warm.txt")))
            throw new InvalidOperationException("Подготовка шейдеров не завершена. Подробности в журнале сеанса.");
        var signature = ShaderStamp(state, setup.GetProperty("version").GetString());
        if (signature.Length == 0) throw new InvalidOperationException("Подготовка шейдеров не завершена. Подробности в журнале сеанса.");
        var stamp = Path.Combine(cache, "reclassified-preflight.txt");
        var temp = stamp + "." + Guid.NewGuid().ToString("N") + ".tmp";
        try
        {
            File.WriteAllText(temp, signature);
            File.Move(temp, stamp, true);
        }
        finally
        {
            try { File.Delete(temp); } catch (Exception ex) when (ex is IOException or UnauthorizedAccessException) { }
        }
        var refreshed = await ProfileState();
        if (refreshed.GetProperty("active").GetString() != expectedProfile)
            throw new InvalidOperationException("Активный профиль изменился.");
        var verified = refreshed.GetProperty("installation");
        if (!verified.GetProperty("prepared").GetBoolean() ||
            verified.GetProperty("edition").GetString() != setup.GetProperty("edition").GetString() ||
            verified.GetProperty("version").GetString() != setup.GetProperty("version").GetString() ||
            CacheDir(refreshed) != cache)
            throw new InvalidOperationException("Подготовка шейдеров не завершена. Подробности в журнале сеанса.");
        return refreshed;
    }
}
