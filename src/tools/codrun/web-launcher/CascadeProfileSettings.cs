
using System.Text;
using System.Text.Json;
using System.Text.Json.Nodes;
using System.Text.RegularExpressions;

internal sealed partial class Shell
{
    private const int HudPresetBytes = 256 * 1024;
    private const int HudPresetCount = 40;
    private static readonly Regex HudPresetId = new(
        @"\A(?:modern|[0-9a-f]{8}-(?:[0-9a-f]{4}-){3}[0-9a-f]{12})\z", RegexOptions.CultureInvariant);

    private static string SetupProgressFile(string savePath) =>
        Path.Combine(Path.GetDirectoryName(ProfileHudFile(savePath))!, "setup-step.txt");

    private static string ProfileHudFile(string savePath)
    {
        var fs = Path.GetDirectoryName(savePath) ?? throw new InvalidDataException("Папка профиля недоступна.");
        var profile = Path.GetDirectoryName(fs) ?? throw new InvalidDataException("Папка профиля недоступна.");
        return Path.Combine(profile, "hud-presets.json");
    }

    private static bool ValidHudPresetData(JsonElement data, int widgetCount, bool readLegacy = false)
    {
        if (data.ValueKind != JsonValueKind.Object || !data.TryGetProperty("presets", out var presets) ||
            presets.ValueKind != JsonValueKind.Array || presets.GetArrayLength() > HudPresetCount ||
            HudString(data, "activePreset") is not { } active)
            return false;
        if (data.TryGetProperty("editor", out var editor))
        {
            if (editor.ValueKind != JsonValueKind.Object) return false;
            if (editor.TryGetProperty("favs", out var favs) &&
                (favs.ValueKind != JsonValueKind.Array || favs.GetArrayLength() > widgetCount ||
                 favs.EnumerateArray().Any(id => id.ValueKind != JsonValueKind.Number ||
                     !id.TryGetInt32(out var index) || index < 0 || index >= widgetCount))) return false;
            if (editor.TryGetProperty("anchor", out var anchor) &&
                (anchor.ValueKind != JsonValueKind.Object || !HudNumber(anchor,"x",0,1) || !HudNumber(anchor,"y",0,1)))
                return false;
        }
        var ids = new HashSet<string>(StringComparer.Ordinal);
        foreach (var preset in presets.EnumerateArray())
        {
            if (preset.ValueKind != JsonValueKind.Object || HudString(preset, "id") is not { } id ||
                !HudPresetId.IsMatch(id) || !ids.Add(id) || HudString(preset, "name") is not { Length: > 0 and <= 40 } name ||
                string.IsNullOrWhiteSpace(name) || name.Any(char.IsControl) ||
                HudString(preset, "base") is not ("original" or "modern") ||
                !preset.TryGetProperty("slotLines", out var slotLines) || !HudBoolean(slotLines) ||
                !preset.TryGetProperty("qol", out var qol) || qol.ValueKind != JsonValueKind.Array ||
                qol.GetArrayLength() != 4 || !qol.EnumerateArray().All(HudBoolean) ||
                !preset.TryGetProperty("layers", out var layers) || layers.ValueKind != JsonValueKind.Object ||
                !layers.TryGetProperty("operations", out var layout) || layout.ValueKind != JsonValueKind.Array ||
                (layout.GetArrayLength() != widgetCount &&
                 !(readLegacy && widgetCount == 44 && layout.GetArrayLength() is 42 or 43)))
                return false;
            foreach (var item in layout.EnumerateArray())
            {
                if (item.ValueKind != JsonValueKind.Object ||
                    !HudNumber(item, "x", -100, 200) || !HudNumber(item, "y", -100, 200) ||
                    !HudNumber(item, "size", 50, 150) ||
                    !item.TryGetProperty("visible", out var visible) || !HudBoolean(visible))
                    return false;
            }
        }
        return active is "modern" or "nohud" || ids.Contains(active);
    }

    private static string? HudString(JsonElement data, string key) =>
        data.TryGetProperty(key, out var item) && item.ValueKind == JsonValueKind.String ? item.GetString() : null;

    private static bool HudBoolean(JsonElement item) => item.ValueKind is JsonValueKind.True or JsonValueKind.False;

    private static bool HudNumber(JsonElement item, string key, double min, double max) =>
        item.TryGetProperty(key, out var value) && value.ValueKind == JsonValueKind.Number &&
        value.TryGetDouble(out var number) && double.IsFinite(number) && number >= min && number <= max;

    private static JsonNode? ReadProfileHudPresets(string savePath, int widgetCount)
    {
        try
        {
            var file = new FileInfo(ProfileHudFile(savePath));
            if (!file.Exists || file.Length > HudPresetBytes || (file.Attributes & FileAttributes.ReparsePoint) != 0)
                return null;
            using var data = JsonDocument.Parse(File.ReadAllBytes(file.FullName), new JsonDocumentOptions { MaxDepth = 10 });
            return ValidHudPresetData(data.RootElement, widgetCount, readLegacy: true) ? JsonNode.Parse(data.RootElement.GetRawText()) : null;
        }
        catch (Exception error) when (error is IOException or UnauthorizedAccessException or JsonException)
        {
            return null;
        }
    }

    private async Task SaveProfileHudPresets(string value)
    {
        if (Encoding.UTF8.GetByteCount(value) > HudPresetBytes)
            throw new InvalidDataException("Слишком большой набор пресетов HUD.");
        using var request = JsonDocument.Parse(value, new JsonDocumentOptions { MaxDepth = 10 });
        var data = request.RootElement;
        using var snapshot = JsonDocument.Parse(await Native("profile-state"));
        var state = snapshot.RootElement;
        if (!ValidHudPresetData(data, state.GetProperty("hud").GetArrayLength()))
            throw new InvalidDataException("Неверные данные пресетов HUD.");
        if (HudString(data, "profileId") != state.GetProperty("active").GetString())
            throw new InvalidOperationException("Активный профиль изменился.");
        var savePath = state.GetProperty("savePath").GetString() ?? throw new InvalidDataException("Папка профиля недоступна.");
        var path = ProfileHudFile(savePath);
        var pending = path + "." + Guid.NewGuid().ToString("N") + ".new";
        var stored = new JsonObject
        {
            ["activePreset"] = HudString(data, "activePreset"),
            ["presets"] = JsonNode.Parse(data.GetProperty("presets").GetRawText())
        };
        if (data.TryGetProperty("editor", out var editor))
            stored["editor"] = JsonNode.Parse(editor.GetRawText());
        try
        {
            // Validate and write before replacing the previous presets.
            var text = stored.ToJsonString(new JsonSerializerOptions
            {
                Encoder = System.Text.Encodings.Web.JavaScriptEncoder.UnsafeRelaxedJsonEscaping
            });
            if (SameText(path, text)) return;
            File.WriteAllText(pending, text, new UTF8Encoding(false));
            File.Move(pending, path, overwrite: true);
        }
        finally { File.Delete(pending); }
    }
}

