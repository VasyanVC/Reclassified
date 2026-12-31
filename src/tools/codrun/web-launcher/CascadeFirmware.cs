using System.Net;
using System.Net.Http;
using System.Runtime.InteropServices;
using System.Security.Cryptography;
using System.Text;
using System.Text.Json;
using System.Text.RegularExpressions;

internal sealed partial class Shell
{
    private static string SonyFirmwareVersion => SonyPup.Current.Version;
    private static long SonyFirmwareBytes => SonyPup.Current.Bytes;
    private static string SonyFirmwareSha256 => SonyPup.Current.Sha256;
    private const string SonyFirmwarePath = "support/hardware/psvita/system-software/";
    private static string SonyImagePath => SonyPup.Current.ImagePath;
    private static readonly Uri SonyInternationalPage = new("https://www.playstation.com/" + SonyFirmwarePath);
    private static readonly Uri SonyUsPage = new("https://www.playstation.com/en-us/" + SonyFirmwarePath);
    private static readonly HttpClient FirmwareHttp = new(new HttpClientHandler { AllowAutoRedirect = false, UseCookies = false });

    [DllImport("kernel32.dll", CharSet = CharSet.Unicode, ExactSpelling = true)]
    private static extern int GetUserDefaultGeoName(StringBuilder name, int capacity);

    // Regional storefront locales from the PlayStation country selector.
    private static readonly Dictionary<string, string> FirmwareLocales = (
        "es-ar en-au de-at ar-bh fr-be es-bo pt-br en-bg en-ca es-cl zh-cn es-co es-cr en-hr en-cy cs-cz da-dk es-ec es-sv " +
        "fi-fi fr-fr de-de el-gr es-gt es-hn en-hk hu-hu en-in en-id en-ie en-is he-il it-it ja-jp ko-kr ar-kw ar-lb de-lu en-my " +
        "en-mt es-mx nl-nl en-nz es-ni no-no ar-om es-pa es-py es-pe en-ph pl-pl pt-pt ar-qa ro-ro ru-ru ar-sa sr-rs en-sg " +
        "sk-sk sl-si en-za es-es sv-se de-ch en-tw en-th tr-tr uk-ua en-ae en-gb en-us es-uy en-vn")
        .Split(' ').ToDictionary(locale => locale[3..], StringComparer.OrdinalIgnoreCase);

    internal static Uri FirmwarePageFor(string country) => FirmwareLocales.TryGetValue(country, out var locale)
        ? new($"https://www.playstation.com/{locale}/{SonyFirmwarePath}") : SonyInternationalPage;

    private static string FirmwareCountry()
    {
        var country = new StringBuilder(16);
        return GetUserDefaultGeoName(country, country.Capacity) != 0 ? country.ToString() : "";
    }

    private static bool IsSonyFirmwarePage(Uri address) => address.Scheme == Uri.UriSchemeHttps &&
        address.Host == "www.playstation.com" && address.IsDefaultPort && address.UserInfo.Length == 0 &&
        Regex.IsMatch(address.AbsolutePath, @"\A/(?:[a-z]{2}-[a-z]{2}/)?support/hardware/psvita/system-software/\z");

    private static async Task<Uri?> FindSonyFirmware(Uri page, CancellationToken token)
    {
        for (int attempt = 0; attempt < 4 && IsSonyFirmwarePage(page); attempt++)
        {
            using var response = await FirmwareHttp.GetAsync(page, HttpCompletionOption.ResponseHeadersRead, token);
            if ((int)response.StatusCode is >= 300 and < 400 && response.Headers.Location is { } location)
            {
                page = new Uri(page, location);
                continue;
            }
            if (!response.IsSuccessStatusCode) return null;
            var html = await response.Content.ReadAsStringAsync(token);
            foreach (Match match in Regex.Matches(html, "href=[\"']([^\"']+\\.pup)[\"']", RegexOptions.IgnoreCase))
            {
                if (!Uri.TryCreate(WebUtility.HtmlDecode(match.Groups[1].Value), UriKind.Absolute, out var image)) continue;
                if (image.IsDefaultPort && image.UserInfo.Length == 0 && image.Query.Length == 0 && image.Fragment.Length == 0 &&
                    image.Scheme is "http" or "https" && image.AbsolutePath == SonyImagePath &&
                    Regex.IsMatch(image.Host, @"\Ad[a-z]{2}\d{2}\.psv\.update\.playstation\.net\z")) return image;
            }
            return null;
        }
        return null;
    }

    internal static async Task<Uri> ResolveSonyFirmware(string country, CancellationToken token)
    {
        foreach (var page in new[] { FirmwarePageFor(country), SonyInternationalPage, SonyUsPage }.Distinct())
        {
            try { if (await FindSonyFirmware(page, token) is { } source) return source; }
            catch (HttpRequestException) when (!token.IsCancellationRequested) { }
        }
        throw new InvalidOperationException($"Не удалось получить ссылку на ПО {SonyFirmwareVersion}. Можно выбрать файл PUP.");
    }

    internal static async Task FetchSonyFirmware(Uri source, string destination, CancellationToken token)
    {
        using var response = await FirmwareHttp.GetAsync(source, HttpCompletionOption.ResponseHeadersRead, token);
        if (response.StatusCode != HttpStatusCode.OK ||
            (response.Content.Headers.ContentLength is long length && length != SonyFirmwareBytes))
            throw new InvalidOperationException("Файл обновления загружен не полностью.");
        using var hash = IncrementalHash.CreateHash(HashAlgorithmName.SHA256);
        await using var input = await response.Content.ReadAsStreamAsync(token);
        await using var output = new FileStream(destination, FileMode.Create, FileAccess.Write, FileShare.None, 65536, useAsync: true);
        byte[] buffer = new byte[65536];
        long total = 0;
        int read;
        while ((read = await input.ReadAsync(buffer, token)) > 0)
        {
            total += read;
            if (total > SonyFirmwareBytes) throw new InvalidOperationException("Размер файла обновления не совпал.");
            hash.AppendData(buffer, 0, read);
            await output.WriteAsync(buffer.AsMemory(0, read), token);
        }
        // The Sony CDN advertises HTTP. Authenticate the entire file before passing it to the installer.
        if (total != SonyFirmwareBytes || Convert.ToHexString(hash.GetHashAndReset()) != SonyFirmwareSha256)
            throw new InvalidOperationException("Не удалось подтвердить целостность файла обновления.");
    }

    private async Task<JsonElement> DownloadFirmware()
    {
        using var timeout = new CancellationTokenSource(TimeSpan.FromMinutes(4));
        var state = await ProfileState();
        var library = state.GetProperty("libraryPath").GetString()!;
        var directory = Path.Combine(library, "sources", "firmware");
        Directory.CreateDirectory(directory);
        var sourceFile = Path.Combine(directory, $"PSP2UPDAT-{SonyFirmwareVersion}.PUP");
        var file = sourceFile + "." + Guid.NewGuid().ToString("N") + ".tmp";
        try
        {
            var source = await ResolveSonyFirmware(FirmwareCountry(), timeout.Token);
            await FetchSonyFirmware(source, file, timeout.Token);
            // Recheck after the transfer. An existing version folder may be
            // incomplete, or a component may have changed during the download.
            if (SonyPup.InstalledVersion(library) != SonyFirmwareVersion)
            {
                using var verified = File.OpenRead(file);
                await SonyPup.Verify(verified, SonyFirmwareVersion, timeout.Token);
                lastTaskLog = await Native("firmware:" + file);
                state = await ProfileState();
                if (state.GetProperty("installation").GetProperty("firmware").GetString() != SonyFirmwareVersion)
                    throw new InvalidOperationException("Не удалось подключить скачанную прошивку к лаунчеру.");
            }
            File.Move(file, sourceFile, overwrite: true);
            RememberOrigin(library, origin => origin with { software = sourceFile, softwareVersion = SonyFirmwareVersion });
            chosenFirmware = chosenFirmwareVersion = null;
            return await ProfileState();
        }
        catch (OperationCanceledException) when (timeout.IsCancellationRequested)
        {
            throw new InvalidOperationException("Истекло время загрузки ПО. Попробуйте ещё раз или выберите файл PUP.");
        }
        finally { File.Delete(file); }
    }
}
