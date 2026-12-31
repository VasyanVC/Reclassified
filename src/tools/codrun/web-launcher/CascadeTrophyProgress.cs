using System.Buffers.Binary;
using System.Text.Json;
using System.Text.Json.Nodes;

internal sealed partial class Shell
{
    // A grant changes the journal, whereas stars are written to the mission records.
    // Reconstruct only the changed rank bytes in memory. Adjacent groups share words.
    private static void RestoreTrackedRanks(JsonObject state)
    {
        if (state["activeLocalCheats"] is not JsonArray actions ||
            state["trophyProgress"] is not JsonObject progress) return;
        var active = actions.Select(node => node?.GetValue<string>()).ToHashSet();
        if (!active.Overlaps(new[] { "mission-stars", "special-stars", "wave-stars" })) return;
        var save = state["savePath"]!.GetValue<string>();
        var archive = Path.Combine(Path.GetDirectoryName(save)!, ".local-cheats");
        try
        {
            using var file = File.OpenRead(Path.Combine(save, "profile.dat"));
            if (file.Length != 65536) return;
            var bytes = new byte[65536];
            file.ReadExactly(bytes);
            uint Read(int at) => BinaryPrimitives.ReadUInt32LittleEndian(bytes.AsSpan(at));
            var length = Read(4);
            var count = Read(12);
            if (Read(0) != 10 || length > bytes.Length || count is 0 or > 32 || length < 16 + count * 32) return;
            int start = -1;
            for (int i = 0; i < count; ++i)
            {
                int row = 16 + i * 32;
                if (!bytes.AsSpan(row + 4, 8).SequenceEqual("Profile\0"u8)) continue;
                uint offset = Read(row + 24), size = Read(row + 28);
                if (start >= 0 || offset < 16 + count * 32 || offset > length || size > length - offset || size < 28) return;
                if (!bytes.AsSpan((int)offset, 8).SequenceEqual("NPR\0\b\0\u0001\0"u8)) return;
                start = (int)offset + 8;
            }
            if (start < 0) return;
            var tracked = new JsonObject();
            foreach (var (action, first, total, starsId, completedId) in new[] {
                ("mission-stars", 0, 10, "31", "28"),
                ("special-stars", 10, 5, "32", "29"),
                ("wave-stars", 15, 5, "33", "")
            })
            {
                if (!active.Contains(action) || !progress.ContainsKey(starsId)) continue;
                var ranks = bytes.AsSpan(start + first, total).ToArray();
                var path = Path.Combine(archive, action + ".json");
                if (new FileInfo(path).Length > 65536) continue;
                using var record = JsonDocument.Parse(File.ReadAllBytes(path));
                if (!record.RootElement.TryGetProperty("fields", out var fields)) continue;
                foreach (var field in fields.EnumerateArray())
                {
                    if (field.GetArrayLength() != 3 || !field[0].TryGetInt32(out int pos) ||
                        pos < start + first - 3 || pos >= start + first + total) continue;
                    if (field[1].GetString() is not {Length: 8} oldHex ||
                        field[2].GetString() is not {Length: 8} newHex) continue;
                    var before = Convert.FromHexString(oldHex);
                    var after = Convert.FromHexString(newHex);
                    for (int j = 0; j < 4; ++j)
                    {
                        int slot = pos + j - start - first;
                        if ((uint)slot < total && ranks[slot] == 4 && after[j] == 4 &&
                            (before[j] <= 4 || before[j] == 255)) ranks[slot] = before[j];
                    }
                }
                tracked[starsId] = new JsonArray(ranks.Count(rank => rank == 4), total);
                if (completedId.Length != 0)
                    tracked[completedId] = new JsonArray(ranks.Count(rank => rank is >= 2 and <= 4), total);
            }
            state["trackedTrophyProgress"] = tracked;
        }
        catch (Exception e) when (e is IOException or UnauthorizedAccessException or JsonException or InvalidOperationException or FormatException)
        {
            // The profile can be in use. Leave the native snapshot intact.
        }
    }
}
