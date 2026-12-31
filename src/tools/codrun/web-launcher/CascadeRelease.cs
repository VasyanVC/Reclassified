using System.Diagnostics;
using System.Net;
using System.Net.Http;
using System.Text.Json;
using System.Text.RegularExpressions;

internal sealed partial class Shell
{
    private Uri? availableReleasePage;

    private static Version? ReleaseNumber(string text)
    {
        if (!Version.TryParse(text.TrimStart('v', 'V'), out var parsed)) return null;
        return new Version(parsed.Major, parsed.Minor, Math.Max(parsed.Build, 0), Math.Max(parsed.Revision, 0));
    }

    private async Task<object?> ReleaseAction(string action)
    {
        if (ManagedByRL)
        {
            if (action == "release-open") throw new InvalidOperationException("RecompLauncher");
            return new { installed = typeof(Shell).Assembly.GetName().Version!.ToString(3), available = (string?)null, notes = "", installedNotes = "",
                status = "managed", hasInputs = !string.IsNullOrEmpty(Environment.GetEnvironmentVariable("ATIV_RL_GAME")) };
        }
        if (action == "release-open")
        {
            if (availableReleasePage is null || availableReleasePage.Scheme != "https" || availableReleasePage.Host != "github.com")
                throw new InvalidOperationException("Доступный выпуск не найден.");
            using var browser = Process.Start(new ProcessStartInfo(availableReleasePage.AbsoluteUri) { UseShellExecute = true });
            return null;
        }

        availableReleasePage = null;
        string? installed = null, available = null;
        var notes = "";
        var installedNotes = "";
        var status = "offline";
        try
        {
            using var manifest = JsonDocument.Parse(await File.ReadAllTextAsync(Path.Combine(AppContext.BaseDirectory, "manifest.json")));
            var node = manifest.RootElement;
            installed = node.GetProperty("release").GetString();
            if (node.TryGetProperty("release_notes", out var local) && local.ValueKind == JsonValueKind.String)
            {
                var text = local.GetString() ?? "";
                notes = text[..Math.Min(text.Length, 65536)];
            }
            installedNotes = notes;
            var current = ReleaseNumber(installed ?? "");
            if (current is null) throw new InvalidDataException("Invalid package release");
            var repository = node.TryGetProperty("release_repository", out var source) ? source.GetString() : null;
            if (string.IsNullOrWhiteSpace(repository)) status = "local";
            else if (Regex.IsMatch(repository, @"\A[A-Za-z0-9][A-Za-z0-9-]{0,38}/[A-Za-z0-9_][A-Za-z0-9._-]{0,99}\z"))
            {
                using var handler = new HttpClientHandler { AllowAutoRedirect = false };
                using var client = new HttpClient(handler) { Timeout = TimeSpan.FromSeconds(6), MaxResponseContentBufferSize = 512 * 1024 };
                client.DefaultRequestHeaders.UserAgent.ParseAdd("Reclassified-Launcher/1");
                client.DefaultRequestHeaders.Accept.ParseAdd("application/vnd.github+json");
                using var response = await client.GetAsync($"https://api.github.com/repos/{repository}/releases/latest");
                if (response.StatusCode == HttpStatusCode.OK)
                {
                    using var document = JsonDocument.Parse(await response.Content.ReadAsByteArrayAsync());
                    var release = document.RootElement;
                    var tag = release.GetProperty("tag_name").GetString() ?? "";
                    var latest = ReleaseNumber(tag);
                    if (latest is not null && !release.GetProperty("draft").GetBoolean() && !release.GetProperty("prerelease").GetBoolean())
                    {
                        bool newer = latest > current;
                        status = newer ? "update" : "current";
                        available = newer ? tag.TrimStart('v', 'V') : null;
                        if (newer) notes = "";
                        if (latest >= current && release.TryGetProperty("body", out var body) && body.ValueKind == JsonValueKind.String)
                        {
                            var text = body.GetString() ?? "";
                            notes = text[..Math.Min(text.Length, 65536)];
                        }
                        if (newer) availableReleasePage = new Uri($"https://github.com/{repository}/releases/tag/{Uri.EscapeDataString(tag)}");
                    }
                }
            }
        }
        catch (Exception ex) when (ex is IOException or UnauthorizedAccessException or JsonException or KeyNotFoundException
                                   or InvalidOperationException or HttpRequestException or TaskCanceledException)
        {
            status = "offline";
        }
        return new { installed, available, notes, installedNotes = status == "current" ? notes : installedNotes, status };
    }
}
