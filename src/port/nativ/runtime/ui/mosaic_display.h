// Included by mosaic.h. All display state is owned by the SDL window thread.
#pragma once

struct DisplayTarget {
    SDL_DisplayID id = 0;
    std::string key;
};

static std::string display_key(SDL_DisplayID id) {
#ifdef _WIN32
    HMONITOR h = static_cast<HMONITOR>(SDL_GetPointerProperty(
        SDL_GetDisplayProperties(id), SDL_PROP_DISPLAY_WINDOWS_HMONITOR_POINTER, nullptr));
    MONITORINFOEXA info{};
    info.cbSize = sizeof info;
    if (h && GetMonitorInfoA(h, reinterpret_cast<MONITORINFO *>(&info)))
        return info.szDevice; // ASCII GDI name, not the localized hardware label
#else
    if (id) return std::to_string(id);
#endif
    return {};
}

static DisplayTarget display_target(const char *key) {
    if (!key || !*key) return {};
    int count = 0;
    auto ids = SDL_GetDisplays(&count);
    SDL_DisplayID match = 0;
    for (int i = 0; ids && i < count; ++i)
        if (display_key(ids[i]) == key) { match = ids[i]; break; }
    SDL_free(ids);
    return {match, match ? key : ""};
}

static DisplayTarget selected_display, pending_display;
static bool display_failed;

// Keep the last accepted primary separate from the window location. Dragging
// a window to another display must not cause it to snap back on every check.
static SDL_DisplayID accepted_primary, candidate_primary;
static Uint64 next_primary_check;

#ifdef _WIN32
static bool windows_primary(SDL_DisplayID id) {
    if (!id) return false;
    auto h = static_cast<HMONITOR>(SDL_GetPointerProperty(
        SDL_GetDisplayProperties(id), SDL_PROP_DISPLAY_WINDOWS_HMONITOR_POINTER, nullptr));
    MONITORINFO info{};
    info.cbSize = sizeof info;
    return h && GetMonitorInfoA(h, &info) && (info.dwFlags & MONITORINFOF_PRIMARY);
}
#endif

static SDL_DisplayID auto_display() {
    const auto first = SDL_GetPrimaryDisplay();
#ifdef _WIN32
    // WM_DISPLAYCHANGE can reach Windows before SDL reorders its display list.
    if (!windows_primary(first)) {
        int count = 0;
        auto ids = SDL_GetDisplays(&count);
        SDL_DisplayID primary = 0;
        for (int i = 0; ids && i < count; ++i) {
            if (windows_primary(ids[i])) { primary = ids[i]; break; }
        }
        SDL_free(ids);
        return primary;
    }
#endif
    return first;
}

// SDL may still report the old fullscreen mode during a desktop rearrangement.
static bool window_on_display(SDL_Window *window, SDL_DisplayID id) {
#ifdef _WIN32
    auto hwnd = static_cast<HWND>(SDL_GetPointerProperty(
        SDL_GetWindowProperties(window), SDL_PROP_WINDOW_WIN32_HWND_POINTER, nullptr));
    auto monitor = static_cast<HMONITOR>(SDL_GetPointerProperty(
        SDL_GetDisplayProperties(id), SDL_PROP_DISPLAY_WINDOWS_HMONITOR_POINTER, nullptr));
    if (hwnd && monitor) return MonitorFromWindow(hwnd, MONITOR_DEFAULTTONULL) == monitor;
#endif
    return SDL_GetDisplayForWindow(window) == id;
}

extern "C" SDL_DisplayID mosaic_initial_display(SDL_DisplayID point) {
    accepted_primary = candidate_primary = 0;
    next_primary_check = 0;
    selected_display = display_target(SDL_getenv("RECOMP_DISPLAY_OUTPUT"));
    if (selected_display.id) return selected_display.id;
    const auto primary = auto_display();
    return primary ? primary : point;
}

static bool move_display(SDL_Window *window, SDL_DisplayID id, SDL_WindowFlags flags) {
    // Restore maximized windows first. Windows ignores ordinary position requests
    // while maximized. Re-enter borderless mode only after the move is complete.
    const bool full = flags & SDL_WINDOW_FULLSCREEN;
    const bool maximized = !full && (flags & SDL_WINDOW_MAXIMIZED);
    if ((SDL_GetWindowFlags(window) & SDL_WINDOW_FULLSCREEN) &&
        (!SDL_SetWindowFullscreen(window, false) || !SDL_SyncWindow(window))) return false;
    if ((SDL_GetWindowFlags(window) & SDL_WINDOW_MAXIMIZED) &&
        (!SDL_RestoreWindow(window) || !SDL_SyncWindow(window))) return false;
    const int center = SDL_WINDOWPOS_CENTERED_DISPLAY(id);
    if (!SDL_SetWindowPosition(window, center, center) || !SDL_SyncWindow(window)) return false;
    if (full && (!SDL_SetWindowFullscreen(window, true) || !SDL_SyncWindow(window))) return false;
    if (maximized && (!SDL_MaximizeWindow(window) || !SDL_SyncWindow(window))) return false;
    const auto mask = full ? SDL_WINDOW_FULLSCREEN : SDL_WINDOW_FULLSCREEN | SDL_WINDOW_MAXIMIZED;
    return window_on_display(window, id) && (SDL_GetWindowFlags(window) & mask) == (flags & mask);
}

// Run between frames, never while ImGui owns a swapchain texture. The queue
// holds copies only, so a hotplug or a rescan cannot invalidate the request.
extern "C" void mosaic_apply_display(SDL_Window *window, SDL_DisplayID startup) {
    if (!window) return;
    const bool follow = !startup && !pending_display.id;
    SDL_DisplayID primary = 0;
    if (follow) {
        const Uint64 now = SDL_GetTicks();
        if (now < next_primary_check) return;
        next_primary_check = now + 400;
        if (SDL_GetWindowFlags(window) & SDL_WINDOW_MINIMIZED) return;
        // Preserve the saved manual preference while an unavailable output
        // is represented by Auto in the picker. Never overwrite the profile.
        if (selected_display.id && display_key(selected_display.id) == selected_display.key) {
            candidate_primary = accepted_primary = 0;
            return;
        }
        primary = auto_display();
        if (!primary || primary == accepted_primary) {
            candidate_primary = 0;
            return;
        }
        if (candidate_primary != primary) {
            candidate_primary = primary;
            next_primary_check = now + 160;
            return;
        }
    }
    const auto request = pending_display;
    pending_display = {};
    auto prior = SDL_GetDisplayForWindow(window);
#ifdef _WIN32
    // A failed manual move must roll back to the real monitor as well.
    if (!prior || !window_on_display(window, prior)) {
        int count = 0;
        auto ids = SDL_GetDisplays(&count);
        prior = 0;
        for (int i = 0; ids && i < count; ++i) {
            if (window_on_display(window, ids[i])) { prior = ids[i]; break; }
        }
        SDL_free(ids);
    }
#endif
    const auto flags = SDL_GetWindowFlags(window);
    const auto target = follow ? primary : startup ? startup : request.id;
    const bool valid = follow || startup || (request.key.empty() ? auto_display() == target
                                      : display_key(target) == request.key);
    const bool already = valid && window_on_display(window, target);
    const bool moved = valid && (already || move_display(window, target, flags));
    if (valid && !moved && prior && !move_display(window, prior, flags))
        SDL_Log("Could not restore display %u after failed move to %u", prior, target);
    display_failed = !moved;
    if (SDL_getenv("RECOMP_SETTINGS_AUDIT"))
        fprintf(stderr, "    display %s: requested=%u actual=%u fullscreen=%d success=%d\n",
                follow ? "auto" : startup ? "startup" : "selection", target, SDL_GetDisplayForWindow(window),
                !!(SDL_GetWindowFlags(window) & SDL_WINDOW_FULLSCREEN), moved);
    candidate_primary = 0;
    next_primary_check = SDL_GetTicks() + (moved ? 400 : 1500);
    if (follow) {
        if (moved) accepted_primary = primary;
        return; // A topology change is never a user preference change.
    }
    if (startup) {
        if (moved && !selected_display.id) accepted_primary = target;
        if (!moved) selected_display = {};
        return;
    }
    if (!moved) return;
    accepted_primary = request.key.empty() ? target : 0;
    selected_display = request.key.empty() ? DisplayTarget{} : request;
    const char *path = SDL_getenv("RECOMP_CODBOD_DISPLAY_REPLY");
    const std::string reply = "display:" + selected_display.key;
    if (path && *path && !SDL_SaveFile(path, reply.data(), reply.size()))
        SDL_Log("Could not save display preference");
}
