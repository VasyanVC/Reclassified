// Folder names above the standard Vita metadata carry no edition or version information.
internal static class GameFolderSearch
{
    private const int MaxFolders = 4096;
    private static readonly EnumerationOptions Children = new()
    {
        RecurseSubdirectories = false,
        IgnoreInaccessible = false,
        AttributesToSkip = FileAttributes.ReparsePoint
    };

    private static bool RegularDirectory(string path) =>
        Directory.Exists(path) && (File.GetAttributes(path) & FileAttributes.ReparsePoint) == 0;

    private static bool HasMetadata(string folder)
    {
        var system = Path.Combine(folder, "sce_sys");
        var metadata = Path.Combine(system, "param.sfo");
        return RegularDirectory(system) && File.Exists(metadata) &&
               (File.GetAttributes(metadata) & FileAttributes.ReparsePoint) == 0;
    }

    public static List<string> Find(string root)
    {
        root = Path.TrimEndingDirectorySeparator(Path.GetFullPath(root));
        if (Path.GetPathRoot(root) == root || !RegularDirectory(root))
            throw new InvalidDataException("Choose a local game directory.");

        var results = new List<string>();
        var pending = new Stack<string>();
        pending.Push(root);
        var visited = 1;
        while (pending.TryPop(out var folder))
        {
            if (HasMetadata(folder))
            {
                // A derived, merged Nativ view contains both data files. It is
                // neither an original game nor a standalone update, even if renamed.
                if (File.Exists(Path.Combine(folder, "build.psa")) &&
                    File.Exists(Path.Combine(folder, "patch1.psa"))) continue;
                results.Add(folder);
                if (results.Count > 2) throw new InvalidDataException("Select one base and one update.");
                // A component is a leaf. Never search models, audio, or other game assets.
                continue;
            }

            foreach (var child in Directory.EnumerateDirectories(folder, "*", Children))
            {
                if (++visited > MaxFolders) throw new InvalidDataException("Choose a smaller folder.");
                pending.Push(child);
            }
        }
        if (results.Count == 0) throw new InvalidDataException("No game metadata found.");
        return results;
    }
}
