#ifndef CODBOD_TROPHY_PROGRESS_H
#define CODBOD_TROPHY_PROGRESS_H

#include <algorithm>
#include <array>
#include <cstdio>
#include <string>
#include <cstdint>
#include <cstring>
#include <filesystem>
#include <fstream>
#include <utility>

namespace codbod_trophies {

// NPWR03875_00 uses IDs 0–33. A zero target means there is no saved metric.
using ProgressCounts = std::array<std::pair<int, int>, 34>;

namespace profile_detail {

struct Section {
    const uint8_t *bytes = nullptr;
    size_t size = 0;
};

inline uint32_t u32(const uint8_t *p) {
    return uint32_t(p[0]) | uint32_t(p[1]) << 8 | uint32_t(p[2]) << 16 | uint32_t(p[3]) << 24;
}

inline void read_ranks(Section profile, ProgressCounts &result, int *best_operation_ms) {
    constexpr uint8_t magic[] = {'N', 'P', 'R', 0, 8, 0, 1, 0};
    if (profile.size < sizeof magic + 20 || std::memcmp(profile.bytes, magic, sizeof magic)) return;
    const uint8_t *ranks = profile.bytes + sizeof magic;
    if (std::any_of(ranks, ranks + 20, [](uint8_t rank) { return rank > 4 && rank != 255; })) return;
    const auto completed = [&](int first, int end) {
        return int(std::count_if(ranks + first, ranks + end, [](uint8_t rank) { return rank >= 2 && rank <= 4; }));
    };
    result[28] = {completed(0, 10), 10};
    result[29] = {completed(10, 15), 5};
    result[31] = {int(std::count(ranks, ranks + 10, 4)), 10};
    result[32] = {int(std::count(ranks + 10, ranks + 15, 4)), 5};
    result[33] = {int(std::count(ranks + 15, ranks + 20, 4)), 5};
    constexpr size_t time_offset = 0xA8;
    if (best_operation_ms && profile.size >= time_offset+4*10) {
        uint32_t best = 0x80000000u;
        for (size_t operation=0;operation<10;++operation) {
            if (ranks[operation]<2 || ranks[operation]>4) continue;
            const uint32_t ms = u32(profile.bytes+time_offset+4*operation);
            if (ms && ms<best) best = ms;
        }
        if (best<0x80000000u) *best_operation_ms = int(best);
    }
}

inline void read_stats(Section stats, ProgressCounts &result, int *best_waves, int *operations_melee, int *vehicles_destroyed, std::array<int,3> *combat_records = nullptr) {
    constexpr uint32_t header_size = 0x28, slots = 124;
    if (stats.size < header_size || u32(stats.bytes) != 0x5a7e6a3e || u32(stats.bytes + 4) != 26) return;
    const uint32_t sparse_a = u32(stats.bytes + 8), sparse_b = u32(stats.bytes + 12);
    const uint32_t dense_a = u32(stats.bytes + 16), dense_b = u32(stats.bytes + 20);
    const uint32_t payload = u32(stats.bytes + 24);
    const uint64_t start = (uint64_t(dense_a) + dense_b) * 4 + uint64_t(sparse_a) * 8;
    if (sparse_a > 1 || sparse_b > slots || payload > stats.size - header_size || start + uint64_t(sparse_b) * 8 > payload)
        return;

    std::array<uint32_t, slots> values{};
    std::array<bool, slots> observed{};
    const uint8_t *records = stats.bytes + header_size + size_t(start);
    for (uint32_t slot = 0; slot < sparse_b; ++slot) {
        const uint8_t *entry = records + slot * 8;
        const uint32_t id = u32(entry);
        if (id >= slots || observed[id]) return;
        values[id] = u32(entry + 4);
        observed[id] = true;
    }
    struct Metric { int trophy; uint32_t stat, target; };
    static constexpr Metric metrics[] = {
        {3, 0x0f, 5}, {4, 0x0e, 10}, {5, 0x15, 20},
        {6, 0x0c, 100}, {7, 0x0d, 10}, {30, 0x10, 12},
    };
    for (const Metric &metric : metrics)
        if (observed[metric.stat])
            result[metric.trophy] = {int(std::min(values[metric.stat], metric.target)), int(metric.target)};
    // Personal bests can exceed the trophy thresholds.
    if (combat_records) for (uint32_t i=0; i<3; ++i) {
        const auto key=0x0du+i;
        if (observed[key] && values[key]<=0x7fffffffu) (*combat_records)[i]=int(values[key]);
    }
    if (best_waves && observed[0x10] && values[0x10] <= 0x7fffffffu)
        *best_waves = int(values[0x10]);
    if (operations_melee && observed[0x0c] && values[0x0c] <= 0x7fffffffu)
        *operations_melee = int(values[0x0c]);
    if (vehicles_destroyed && observed[0x15] && values[0x15] <= 0x7fffffffu)
        *vehicles_destroyed = int(values[0x15]);
}

// Match CascadeTrophyProgress.RestoreTrackedRanks on the in-memory copy only.
// A four-byte field can straddle two groups. Never undo a neighbour's ranks.
inline void tracked_ranks(const std::filesystem::path &root, uint8_t *bytes, int start) {
    struct Group { const char *name; int first, count; };
    constexpr Group groups[] = {{"mission-stars.json",0,10}, {"special-stars.json",10,5}, {"wave-stars.json",15,5}};
    for (const auto &group : groups) {
        std::ifstream input(root / group.name, std::ios::binary | std::ios::ate);
        const std::streamoff size = input.tellg();
        if (size <= 0 || size > 65536) continue;
        std::string data(static_cast<size_t>(size), '\0');
        input.seekg(0);
        if (!input.read(data.data(), size)) continue;
        auto at = data.find("\"fields\"");
        if (at == std::string::npos) continue;
        at = data.find('[', at);
        if (at == std::string::npos) continue;
        for (++at; at < data.size();) {
            at = data.find_first_not_of(" ,\t\r\n", at);
            if (at == std::string::npos || data[at] != '[') break;
            unsigned pos, before[4], after[4];
            int length = 0;
            if (std::sscanf(data.c_str()+at, "[ %5u , \"%2x%2x%2x%2x\" , \"%2x%2x%2x%2x\" ] %n",
                            &pos, before, before+1, before+2, before+3,
                            after, after+1, after+2, after+3, &length) != 9 || !length) break;
            at += length;
            for (int j=0; j<4; ++j) {
                const int slot = int(pos)+j-start-group.first;
                if (slot >= 0 && slot < group.count && bytes[pos+j] == 4 && after[j] == 4 &&
                    (before[j] <= 4 || before[j] == 255)) bytes[pos+j] = uint8_t(before[j]);
            }
        }
    }
}

} // namespace profile_detail

inline ProgressCounts read_progress(const std::filesystem::path &profile_path, int *best_waves = nullptr,
                                    int *best_operation_ms = nullptr, int *operations_melee = nullptr,
                                    int *vehicles_destroyed = nullptr, std::array<int,3> *combat_records = nullptr,
                                    bool tracked = false) {
    using namespace profile_detail;
    ProgressCounts result{};
    std::array<uint8_t, 65536> bytes;
    std::ifstream input(profile_path, std::ios::binary | std::ios::ate);
    if (!input || input.tellg() != std::streamoff(bytes.size())) return result;
    input.seekg(0);
    if (!input.read(reinterpret_cast<char *>(bytes.data()), bytes.size()) || u32(bytes.data()) != 10) return result;
    const uint32_t length = u32(bytes.data() + 4), count = u32(bytes.data() + 12);
    if (!count || count > 32 || length > bytes.size() || length < 16 + count * 32) return result;

    Section profile, stats;
    for (uint32_t row = 0; row < count; ++row) {
        const uint8_t *descriptor = bytes.data() + 16 + row * 32;
        const uint32_t offset = u32(descriptor + 24), size = u32(descriptor + 28);
        if (offset < 16 + count * 32 || offset > length || size > length - offset) return result;
        if (!std::memcmp(descriptor + 4, "Profile", sizeof "Profile")) {
            if (profile.bytes) return result;
            profile = {bytes.data() + offset, size};
        } else if (!std::memcmp(descriptor + 4, "StatManager", sizeof "StatManager")) {
            if (stats.bytes) return result;
            stats = {bytes.data() + offset, size};
        }
    }
    if (tracked && profile.size >= 28)
        tracked_ranks(profile_path.parent_path().parent_path() / ".local-cheats", bytes.data(),
                      int(profile.bytes - bytes.data()) + 8);
    read_ranks(profile, result, best_operation_ms);
    read_stats(stats, result, best_waves, operations_melee, vehicles_destroyed, combat_records);
    return result;
}

} // namespace codbod_trophies

#endif
