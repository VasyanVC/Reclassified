using System.Security.Cryptography;
using System.Text.Json;

internal sealed partial record SonyPup(string Version, long Bytes, string Sha256, string ImagePath)
{
    // Newest first. Add releases only after checking Sony's original file and testing the runtime.
    private static readonly SonyPup[] VerifiedReleases =
    [
        new("3.74", 133834240, "6EF6DC8DA6DB026F28647713E473486D770087A605C52A8D751BFCA7478386CF",
            "/update/psv/image/2022_0209/rel_f2c7b12fe85496ec88a0391b514d6e3b/PSVUPDAT.PUP")
    ];

    internal static SonyPup Current => VerifiedReleases[0];

    // Share the runtime's release metadata without copying the entire game
    // catalog into LauncherShell. Cache only the small manifest, never a
    // positive result across library changes, transfers or repairs.
    private static readonly Lazy<Dictionary<string, string>> Components = new(() =>
    {
        var root = Environment.GetEnvironmentVariable("ATIV_ROOT");
        if (string.IsNullOrEmpty(root) || !Path.IsPathFullyQualified(root))
            throw new InvalidDataException("Missing runtime directory.");
        using var stream = File.OpenRead(Path.Combine(root, "pipeline", "cascade_pins.json"));
        using var doc = JsonDocument.Parse(stream);
        var required = doc.RootElement.GetProperty("firmware");
        var pins = new Dictionary<string, string>(StringComparer.Ordinal);
        foreach (var item in required.EnumerateObject())
        {
            if (item.Name.Split('/').Any(s => s is "" or "." or ".." || s.Contains('\\') || s.Contains(':'))
                || item.Value.GetString() is not { Length: 64 } digest || !pins.TryAdd(item.Name, digest))
                throw new InvalidDataException("Invalid system software metadata.");
        }
        if (!pins.ContainsKey("version.txt") || !pins.ContainsKey("os0/us/libgpu_es4.suprx.elf")
            || !pins.ContainsKey("os0/us/libgxm_es4.suprx.elf"))
            throw new InvalidDataException("Missing system software metadata.");
        return pins;
    });

    internal static string? InstalledVersion(string library)
    {
        string directory = Path.Combine(library, "firmware", Current.Version);
        if (!Directory.Exists(directory)) return null;
        try
        {
            foreach (var (name, expected) in Components.Value)
            {
                using var input = File.OpenRead(Path.Combine(directory, name));
                if (!Convert.ToHexString(SHA256.HashData(input)).Equals(expected, StringComparison.OrdinalIgnoreCase))
                    return null;
            }
            return Current.Version;
        }
        catch (Exception ex) when (ex is IOException or UnauthorizedAccessException or JsonException
            or InvalidOperationException or InvalidDataException or KeyNotFoundException or ArgumentException)
        {
            return null;
        }
    }

    internal static async Task<SonyPup> Verify(Stream input, string? expected = null, CancellationToken token = default)
    {
        const string message = "Нужен оригинальный файл PUP от Sony без изменений. Поддерживается 3.74 и более новые версии после проверки и добавления в лаунчер.";
        byte[] header = new byte[32];
        input.Position = 0;
        if (input.Length < header.Length) throw new InvalidOperationException(message);
        await input.ReadExactlyAsync(header, token);
        if (!header.AsSpan(0, 5).SequenceEqual("SCEUF"u8)) throw new InvalidOperationException(message);
        string version = $"{header[0x13]:x}.{header[0x12]:x2}";
        if ((expected != null && version != expected) ||
            !System.Version.TryParse(version, out var parsed) || parsed < new System.Version(3, 74))
            throw new InvalidOperationException(message);
        long bytes = input.Length;
        var release = Array.Find(VerifiedReleases, item => item.Version == version && item.Bytes == bytes);
        if (release == null) throw new InvalidOperationException(message);
        input.Position = 0;
        var sha = Convert.ToHexString(await SHA256.HashDataAsync(input, token));
        if (sha != release.Sha256) throw new InvalidOperationException(message);
        return release;
    }
}
