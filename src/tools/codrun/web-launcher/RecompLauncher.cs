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

    private async Task<object> StageRecompInputs()
    {
        if (!ManagedByRL || Picked("GAME") is not string game)
            throw new InvalidOperationException("RecompLauncher: no game selected.");
        // Check the whole selection before changing the existing draft. Installation
        // still needs confirmation through setup-commit under the original profile.
        var sources = new List<ArchiveSource> { await CheckFolder(game, "game") };
        if (Picked("UPDATE") is string update)
        {
            var patch = await CheckFolder(update,"update");
            if (patch.title != sources[0].title)
                throw new InvalidDataException("RecompLauncher: game and update regions differ.");
            sources.Add(patch);
        }
        var system = Picked("SYSTEM");
        string? systemVersion = null;
        if (system != null)
        {
            if (Directory.Exists(system))
            {
                system = await Task.Run(() => SonyPup.VerifiedFolder(system))
                    ?? throw new InvalidDataException("RecompLauncher: PS Vita 3.74");
                systemVersion = SonyPup.Current.Version;
            }
            else
            {
                using var stream = File.OpenRead(system);
                systemVersion = (await SonyPup.Verify(stream)).Version;
            }
        }
        chosenTitle = chosenGame = chosenGameVersion = chosenGameOrigin = null;
        chosenUpdate = chosenUpdateVersion = null;
        if (system != null) (chosenFirmware, chosenFirmwareVersion) = (system, systemVersion);
        var result = SelectGameSources(game, sources.ToArray());
        return new { result.name, result.title, result.version, result.languages, systemVersion };
    }
}
