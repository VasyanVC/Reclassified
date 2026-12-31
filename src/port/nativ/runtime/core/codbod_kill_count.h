#ifndef RECLASSIFIED_KILL_COUNT_H
#define RECLASSIFIED_KILL_COUNT_H

#include <SDL3/SDL.h>
#include <stdint.h>
#include <stdlib.h>
#include <string.h>

/* Historical profiles store an imported total and a one-byte delta. Leave
 * both untouched. New records have one event type per byte so the aggregate
 * and its breakdown are always derived from the same atomic append. */
#define CODBOD_COMBAT_LOG "reclassified-combat.log"
#define CODBOD_COMBAT_MAX (8u * 1024u * 1024u)

static inline bool codbod_read_combat(const char *root, int64_t counts[256]) {
    memset(counts, 0, 256 * sizeof(*counts));
    if (!root || !*root) return false;
    char *file = NULL;
    if (SDL_asprintf(&file, "%s/%s", root, CODBOD_COMBAT_LOG) < 0) return false;
    SDL_PathInfo info;
    if (!SDL_GetPathInfo(file, &info)) { SDL_free(file); return true; }
    SDL_IOStream *in = info.type == SDL_PATHTYPE_FILE && info.size <= CODBOD_COMBAT_MAX
        ? SDL_IOFromFile(file, "rb") : NULL;
    SDL_free(file);
    if (!in) return false;
    unsigned char data[8192];
    for (uint64_t left = info.size; left;) {
        const size_t chunk = left > sizeof data ? sizeof data : (size_t)left;
        if (SDL_ReadIO(in, data, chunk) != chunk) { SDL_CloseIO(in); return false; }
        for (size_t i = 0; i < chunk; ++i) ++counts[data[i]];
        left -= chunk;
    }
    return SDL_CloseIO(in);
}

#define CODBOD_KILL_TOTAL "reclassified-kills.txt"
#define CODBOD_KILL_DELTA "reclassified-kills.log"
#define CODBOD_KILL_MAX INT64_C(9007199254740991)

static inline int64_t codbod_read_recorded_kills(const char *root) {
    if (!root || !*root) return -1;
    char *file = NULL;
    if (SDL_asprintf(&file, "%s/%s", root, CODBOD_KILL_TOTAL) < 0) return -1;
    SDL_PathInfo info;
    int64_t count = -1;
    if (SDL_GetPathInfo(file, &info)) {
        char digits[18];
        SDL_IOStream *in = info.type == SDL_PATHTYPE_FILE && info.size >= 2 && info.size <= 17
            ? SDL_IOFromFile(file, "rb") : NULL;
        const bool ok = in && SDL_ReadIO(in, digits, (size_t)info.size) == info.size;
        if (in) SDL_CloseIO(in);
        if (!ok || digits[info.size - 1] != '\n') { SDL_free(file); return -1; }
        count = 0;
        for (size_t i = 0; i + 1 < info.size; ++i) {
            if (digits[i] < '0' || digits[i] > '9') { SDL_free(file); return -1; }
            count = count * 10 + digits[i] - '0';
        }
        if (count > CODBOD_KILL_MAX) { SDL_free(file); return -1; }
    }
    SDL_free(file);
    if (SDL_asprintf(&file, "%s/%s", root, CODBOD_KILL_DELTA) < 0) return -1;
    if (SDL_GetPathInfo(file, &info)) {
        if (info.type != SDL_PATHTYPE_FILE || info.size > (uint64_t)(CODBOD_KILL_MAX - (count < 0 ? 0 : count)))
            { SDL_free(file); return -1; }
        count = (count < 0 ? 0 : count) + (int64_t)info.size;
    }
    SDL_free(file);
    int64_t counts[256];
    if (!codbod_read_combat(root, counts)) return -1;
    int64_t added = counts['a'] + counts['b'] + counts['g'] + counts['u'];
    for (int i = 'A'; i <= 'Z'; ++i) added += counts[i];
    for (const char *id = "kmthpx"; *id; ++id) added += counts[(unsigned char)*id];
    if (count < 0) count = 0;
    return added <= CODBOD_KILL_MAX - count ? count + added : -1;
}

#ifdef CODBOD_RECORD_KILLS
#ifdef _WIN32
#ifndef WIN32_LEAN_AND_MEAN
#define WIN32_LEAN_AND_MEAN
#endif
#include <windows.h>
#else
#include <fcntl.h>
#include <sys/stat.h>
#include <unistd.h>
#endif

static inline void codbod_combat_event(unsigned char type, unsigned amount) {
    if (!amount || amount > 32) return;
    unsigned char bytes[32];
    memset(bytes, type, amount);
    const char *practice = SDL_getenv("RECOMP_CODBOD_CHEAT_SESSION");
    const char *root = SDL_getenv(practice && *practice && strcmp(practice, "0")
        ? "RECOMP_CODBOD_STATS_FS" : "RECOMP_FS");
    if (!root || !*root) return;
    char *path = NULL;
    if (SDL_asprintf(&path, "%s/%s", root, CODBOD_COMBAT_LOG) < 0) return;
    bool ok = false;
#ifdef _WIN32
    wchar_t *wide = (wchar_t *)SDL_iconv_string("UTF-16LE", "UTF-8", path, strlen(path) + 1);
    HANDLE file = wide ? CreateFileW(wide, FILE_APPEND_DATA | FILE_READ_ATTRIBUTES, FILE_SHARE_READ | FILE_SHARE_WRITE,
        NULL, OPEN_ALWAYS, FILE_ATTRIBUTE_NORMAL | FILE_FLAG_OPEN_REPARSE_POINT, NULL) : INVALID_HANDLE_VALUE;
    SDL_free(wide);
    if (file != INVALID_HANDLE_VALUE) {
        DWORD written = 0;
        BY_HANDLE_FILE_INFORMATION info;
        ok = GetFileInformationByHandle(file, &info) &&
            !(info.dwFileAttributes & (FILE_ATTRIBUTE_DIRECTORY | FILE_ATTRIBUTE_REPARSE_POINT)) &&
            !info.nFileSizeHigh && info.nFileSizeLow <= CODBOD_COMBAT_MAX - amount &&
            WriteFile(file, bytes, amount, &written, NULL) && written == amount;
        CloseHandle(file);
    }
#else
    int file = open(path, O_WRONLY | O_APPEND | O_CREAT | O_NOFOLLOW, 0600);
    if (file >= 0) {
        struct stat info;
        ok = fstat(file, &info) == 0 && S_ISREG(info.st_mode) &&
            info.st_size <= CODBOD_COMBAT_MAX - amount && write(file, bytes, amount) == (ssize_t)amount;
        close(file);
    }
#endif
    if (!ok) SDL_Log("Could not record the profile combat event.");
    SDL_free(path);
}
#endif
#endif
