using System.Text;
using System.Text.Json;
using System.Text.Json.Nodes;

internal sealed partial class Shell
{
    // Hardware choices belong to this profile, outside portable graphics presets.
    private const string AudioOutputKey = "launcher_audio_output";
    private const string DisplayOutputKey = "launcher_display_output";
    private const string RendererKey = "launcher_renderer";
    private static string OutputsPath(JsonObject data) => OutputsPath(data["savePath"]!.GetValue<string>());
    private static string OutputsPath(string savePath) =>
        Path.Combine(Path.GetDirectoryName(ProfileHudFile(savePath))!, "outputs.json");

    private async Task<string> PlayWithOutputs(JsonElement profile, string? controller)
    {
        // Keep the launching profile even if the active account changes during play.
        var path = OutputsPath(profile.GetProperty("savePath").GetString()!);
        var settings = profile.GetProperty("settings");
        var monitors = await Task.Run(() => DisplayInventory());
        var existed = File.Exists(path);
        var audioReply = NewOutputReply();
        var displayReply = NewOutputReply();
        try
        {
            return await Native("play:" + Edition(profile), gamepadGuid: controller, outputs: settings,
                expectedProfile: profile.GetProperty("active").GetString(),
                outputReply: audioReply, displayReply: displayReply, monitors: monitors,
                noHud: profile.TryGetProperty("hudPresets", out var presets) &&
                    presets.ValueKind == JsonValueKind.Object && HudString(presets, "activePreset") == "nohud");
        }
        finally
        {
            await FinishOutputReply(audioReply, path, settings.GetProperty(AudioOutputKey).GetString()!, existed);
            await FinishOutputReply(displayReply, path, settings.GetProperty(DisplayOutputKey).GetString()!, existed, monitors);
        }
    }

    private static string? NewOutputReply()
    {
        try { return Path.GetTempFileName(); }
        catch (Exception ex) when (ex is IOException or UnauthorizedAccessException)
        {
            Console.Error.WriteLine("Output persistence unavailable for this launch.");
            return null;
        }
    }

    private static async Task FinishOutputReply(string? reply, string path, string initial, bool existed,
        MonitorList? monitors = null)
    {
        if (reply == null) return;
        try
        {
            if (monitors == null) await MergePlaybackReply(reply, path, initial, existed);
            else
            {
                var name = ReadOutputReply(reply, "display:");
                if (name == null) return;
                string id = "";
                if (name.Length != 0)
                {
                    var current = await Task.Run(() => DisplayInventory());
                    var previous = monitors.display.FirstOrDefault(m => m.Gdi == name);
                    var selected = current.display.FirstOrDefault(m => m.Gdi == name);
                    // A detached screen may have handed its GDI number to another monitor.
                    if (selected == null || (previous != null && selected.id != previous.id)) return;
                    id = selected.id;
                }
                MergeOutput(path, DisplayOutputKey, initial, existed, id);
            }
        }
        catch (Exception ex) when (ex is IOException or UnauthorizedAccessException or JsonException or ArgumentException or InvalidOperationException)
        {
            Console.Error.WriteLine("Could not save the game output.");
        }
        finally
        {
            try { File.Delete(reply); }
            catch (Exception ex) when (ex is IOException or UnauthorizedAccessException)
            {
                Console.Error.WriteLine("Could not remove the output reply.");
            }
        }
    }

    private static string? ReadOutputReply(string reply, string prefix)
    {
        // An untouched file carries no instruction. Only an explicit empty name selects Auto.
        var file = new FileInfo(reply);
        if (!file.Exists || file.Length < prefix.Length || file.Length > prefix.Length + 4096) return null;
        var text = new UTF8Encoding(false, true).GetString(File.ReadAllBytes(reply));
        if (!text.StartsWith(prefix, StringComparison.Ordinal) || text.Any(char.IsControl)) return null;
        return text[prefix.Length..];
    }

    private static async Task MergePlaybackReply(string reply, string path, string initial, bool existed)
    {
        var name = ReadOutputReply(reply, "output:");
        if (name == null) return;
        var id = await Task.Run(() => OutputDevices.PlaybackId(name));
        MergeOutput(path, AudioOutputKey, initial, existed, id);
    }

    private static void MergeOutput(string path, string key, string initial, bool existed, string? id)
    {
        if (id == null || id == initial || id.Length > 1024 || id.Any(char.IsControl)) return;

        // Merge into the latest document and give a concurrent edit priority.
        // Leave removed, malformed or oversized settings untouched.
        var current = new FileInfo(path);
        if (existed && !current.Exists || current.Exists && current.Length > 16384) return;
        var before = current.Exists ? File.ReadAllText(path) : null;
        if (JsonNode.Parse(before ?? "{}") is not JsonObject values) return;
        if ((values[key]?.GetValue<string>() ?? "") != initial) return;
        values[key] = id;
        WriteOutputs(path, values, before, checkSource: true);
    }

    private static JsonObject ReadOutputs(string path)
    {
        var result = new JsonObject { [AudioOutputKey] = "", [RendererKey] = "", [DisplayOutputKey] = "" };
        if (File.Exists(path) && new FileInfo(path).Length <= 16384)
        {
            try
            {
                var values = JsonNode.Parse(File.ReadAllText(path)) as JsonObject;
                foreach (var key in new[] { AudioOutputKey, RendererKey, DisplayOutputKey })
                    if (values?[key] is JsonValue entry && entry.TryGetValue<string>(out var text) &&
                        text.Length <= 1024 && !text.Any(char.IsControl)) result[key] = text;
            }
            catch (System.Text.Json.JsonException) { /* Damaged optional settings use Auto. */ }
        }
        return result;
    }

    private async Task WriteSettingsWithOutputs(string value, string expectedProfile)
    {
        var lines = new List<string>();
        var patch = new Dictionary<string, string>();
        foreach (var line in value.Split('\n'))
        {
            var pair = line.Split('=', 2);
            if (pair[0] is not (AudioOutputKey or RendererKey or DisplayOutputKey)) { lines.Add(line); continue; }
            if (pair.Length != 2 || pair[1].Length > 1024 || pair[1].Any(char.IsControl))
                throw new InvalidDataException("Некорректное устройство.");
            patch[pair[0]] = pair[1];
        }
        JsonObject? owner = null;
        if (patch.Count != 0)
        {
            owner = JsonNode.Parse(await Native("profile-state"))!.AsObject();
            if (owner["active"]?.GetValue<string>() != expectedProfile)
                throw new InvalidOperationException("Активный профиль изменился.");
        }
        if (lines.Count > 0) await Native("settings-write:" + string.Join('\n', lines), expectedProfile: expectedProfile);
        if (owner == null) return;
        var path = OutputsPath(owner);
        var values = ReadOutputs(path);
        foreach (var entry in patch) values[entry.Key] = entry.Value;
        WriteOutputs(path, values);
    }

    private static void WriteOutputs(string path, JsonObject values, string? before = null, bool checkSource = false)
    {
        var json = values.ToJsonString();
        if (SameText(path, json) || Encoding.UTF8.GetByteCount(json) > 16384) return;
        var temp = path + "." + Guid.NewGuid().ToString("N") + ".tmp";
        try
        {
            File.WriteAllText(temp, json);
            if (checkSource && before != null && File.ReadAllText(path) != before) return;
            File.Move(temp, path, overwrite: !checkSource || before != null);
        }
        finally { File.Delete(temp); }
    }
}
