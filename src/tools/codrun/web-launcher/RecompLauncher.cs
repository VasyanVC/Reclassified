using System.Text.RegularExpressions;

// Portable build only. Input paths never round-trip through the WebView.
internal sealed partial class Shell
{
    private static bool ManagedByRL => Environment.GetEnvironmentVariable("RECOMPLAUNCHER") == "1";

    private static string? Picked(string key)
    {
        var path = Environment.GetEnvironmentVariable("ATIV_RL_" + key);
        if (string.IsNullOrEmpty(path)) return null;
        if (!Path.IsPathFullyQualified(path) || path.Any(char.IsControl))
            throw new InvalidDataException("RecompLauncher: invalid selection.");
        return Path.TrimEndingDirectorySeparator(Path.GetFullPath(path));
    }

    private async Task<ArchiveSource> CheckFolder(string folder, string? expectedKind = null)
    {
        if (!Directory.Exists(folder))
            throw new DirectoryNotFoundException("RecompLauncher: folder unavailable.");
        var result = await Native("source-check:" + folder);
        var match = Regex.Match(result, @"(?m)^(game|update) (PCS[A-Z]\d{5})[ \t]+([0-9.]+)");
        if (!match.Success || (expectedKind != null && match.Groups[1].Value != expectedKind) ||
            match.Groups[2].Value is not (TitleId or EuId or UsId or JpId))
            throw new InvalidDataException("RecompLauncher: invalid edition.");
        string kind = match.Groups[1].Value;
        string version = SourceVersion(match.Groups[3].Value);
        if (version != (kind == "game" ? "1.00" : "1.02"))
            throw new InvalidDataException("RecompLauncher: expected base 1.00 or update 1.02.");
        return new(kind, match.Groups[2].Value, version, folder);
    }

    // Only the SDK prepare step sees the player's input paths. Play can run offline.
    private static string EasyReceipt => Path.Combine(
        Environment.GetEnvironmentVariable("ATIV_DUMP") ?? throw new InvalidDataException("Missing library."),
        "easy-setup.txt");

    private static void SaveEasyReceipt(string id, bool update, bool pending)
    {
        var path = EasyReceipt;
        var temp = path + "." + Guid.NewGuid().ToString("N");
        try
        {
            File.WriteAllLines(temp, [id, update ? "1.02" : "1.00", pending ? "pending" : "ready"]);
            File.Move(temp, path, true);
        }
        finally { File.Delete(temp); }
    }

    private static string[]? PendingEasySetup()
    {
        if (!ManagedByRL || !File.Exists(EasyReceipt) || new FileInfo(EasyReceipt).Length > 80) return null;
        var lines = File.ReadAllLines(EasyReceipt);
        return lines is [TitleId or UsId or EuId or JpId, "1.00" or "1.02", "pending"] ? lines : null;
    }

    private async Task<object> StageRecompInputs()
    {
        var receipt = PendingEasySetup() ?? throw new InvalidDataException("RecompLauncher: no pending selection.");
        var root = Path.Combine(Path.GetDirectoryName(EasyReceipt)!, "decrypted", receipt[0]);
        var game = await CheckFolder(Path.Combine(root, "app0"), "game");
        var files = new List<ArchiveSource> { game };
        if (receipt[1] == "1.02") files.Add(await CheckFolder(Path.Combine(root, "patch0"), "update"));
        if (files.Any(item => item.title != receipt[0]))
            throw new InvalidDataException("RecompLauncher: game and update regions differ.");
        chosenUpdate = chosenUpdateVersion = null;
        var result = SelectGameSources(game.path, files.ToArray());
        chosenGameOrigin = null;
        return new { name = game.title, result.title, result.version, result.languages };
    }

    internal async Task<int> PrepareEasySetup()
    {
        string? row = null;
        try
        {
            EnsureDefaultProfile();
            Console.WriteLine("progress 0.05 Checking the game edition");
            row = "game";
            var game = Picked("GAME") ?? throw new InvalidDataException();
            var files = new List<ArchiveSource> { await CheckFolder(game, "game") };
            var id = files[0].title;
            row = "update";
            if (Picked("UPDATE") is string update)
            {
                var patch = await CheckFolder(update, "update");
                if (patch.title != id) throw new InvalidDataException();
                files.Add(patch);
            }
            row = "system";
            Console.WriteLine("progress 0.18 Checking system software");
            if (Picked("SYSTEM") is string system)
            {
                if (Directory.Exists(system))
                {
                    chosenFirmware = SonyPup.VerifiedFolder(system) ?? throw new InvalidDataException();
                    chosenFirmwareVersion = SonyPup.Current.Version;
                }
                else
                {
                    using var stream = File.OpenRead(system);
                    chosenFirmwareVersion = (await SonyPup.Verify(stream)).Version;
                    chosenFirmware = system;
                }
            }

            row = null;
            var state = await ProfileState();
            var library = state.GetProperty("libraryPath").GetString()!;
            if (!string.Equals(Path.TrimEndingDirectorySeparator(Path.GetFullPath(library)),
                    Path.GetDirectoryName(EasyReceipt), StringComparison.OrdinalIgnoreCase))
                throw new InvalidDataException("Unexpected Easy Setup library.");
            var pending = chosenFirmware == null && SonyPup.InstalledVersion(library) == null;
            Console.WriteLine("progress 0.30 Importing the selected files");
            // Invalidate any previous completion before changing the local library.
            File.Delete(EasyReceipt);
            if (pending)
            {
                // A user may prefer to obtain the official system software in Reclassified.
                // Keep both inputs locally even if the original media is removed before Play.
                MarkLocalCopy(library, id, null);
                foreach (var file in files)
                {
                    await Native("source-stage:" + file.path);
                    var path = Path.Combine(library, "decrypted", id, file.kind == "game" ? "app0" : "patch0");
                    if ((await CheckFolder(path, file.kind)).title != id) throw new InvalidDataException();
                }
            }
            else
            {
                SelectGameSources(game, files.ToArray());
                var language = state.GetProperty("settings").TryGetProperty("game_language", out var lang)
                    ? lang.GetString() : null;
                var ready = await InstallSources(language != null && EditionLanguages(id).Contains(language) ? language : "",
                    state.GetProperty("active").GetString()!);
                var installation = ready.GetProperty("installation");
                if (!installation.GetProperty("localCopy").GetBoolean() ||
                    installation.GetProperty("edition").GetString() != id ||
                    (files.Count == 2 && installation.GetProperty("version").GetString() != "1.02"))
                    throw new InvalidDataException();
            }
            var updated = pending ? Directory.Exists(Path.Combine(library, "decrypted", id, "patch0"))
                : InstalledVersion(library, id) == "1.02";
            SaveEasyReceipt(id, updated, pending);
            Console.WriteLine(pending ? "progress 1 Add system software in Reclassified" : "progress 1 Library ready");
            return 0;
        }
        catch (Exception)
        {
            // Do not leak local file names or backend diagnostics to the host.
            Console.WriteLine(row switch
            {
                "game" => "wrong-input game Choose a supported base game folder (1.00).",
                "update" => "wrong-input update Choose a 1.02 update for the same region as the game.",
                "system" => "wrong-input system Choose Sony's unmodified PS Vita 3.74 PUP or a verified system folder.",
                _ => "Import failed. Check free space, write access and the game files, then retry Easy Setup."
            });
            return 1;
        }
        finally { DiscardSources(); }
    }
}
