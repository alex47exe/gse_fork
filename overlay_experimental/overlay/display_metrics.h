#pragma once

#include "../overlay_bridge.h"

#include <cstdio>
#include <cstring>
#include <string>

#if defined(_WIN32)
#ifndef WIN32_LEAN_AND_MEAN
#define WIN32_LEAN_AND_MEAN
#endif
#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <windows.h>
#endif

namespace gse_overlay_display {

inline void reset_display_metrics(GSE_DisplayMetrics &out)
{
    std::memset(&out, 0, sizeof(out));
    out.struct_size = static_cast<uint32_t>(sizeof(GSE_DisplayMetrics));
    out.game_dpi = 96;
    out.system_dpi = 96;
    out.game_dpi_scale = 1.0f;
    out.system_dpi_scale = 1.0f;
    out.game_monitor_index = -1;
    out.game_window_mode = GSE_GAME_WINDOW_UNKNOWN;
    out.game_window_flags = 0;
    out.process_dpi_awareness = GSE_DPI_AWARENESS_UNKNOWN;
    out.window_dpi_awareness = GSE_DPI_AWARENESS_UNKNOWN;
}

inline const char* game_window_mode_name(uint32_t mode)
{
    switch (mode) {
    case GSE_GAME_WINDOW_WINDOWED: return "windowed";
    case GSE_GAME_WINDOW_BORDERLESS: return "borderless";
    case GSE_GAME_WINDOW_EXCLUSIVE_FULLSCREEN: return "exclusive fullscreen";
    default: return "unknown";
    }
}

inline const char* dpi_awareness_name(uint32_t awareness)
{
    switch (awareness) {
    case GSE_DPI_AWARENESS_UNAWARE: return "unaware";
    case GSE_DPI_AWARENESS_SYSTEM: return "system-aware";
    case GSE_DPI_AWARENESS_PER_MONITOR: return "per-monitor";
    default: return "unknown";
    }
}

inline bool game_window_geometry_is_unreliable(const GSE_DisplayMetrics &m)
{
    if (m.game_window_flags & GSE_WINFLAG_MINIMIZED)
        return true;
    if (m.game_resolution_width <= 0 || m.game_resolution_height <= 0)
        return true;
    if (m.game_resolution_width < 64 || m.game_resolution_height < 64)
        return true;
    if (m.game_window_width > 0 && m.game_window_height > 0 &&
        (m.game_window_width < 64 || m.game_window_height < 64))
        return true;
    return false;
}

inline void preserve_previous_game_geometry(GSE_DisplayMetrics &out, const GSE_DisplayMetrics &previous)
{
    if (!previous.available || previous.game_resolution_width < 64 || previous.game_resolution_height < 64)
        return;
    if (!game_window_geometry_is_unreliable(out))
        return;

    out.game_window_x = previous.game_window_x;
    out.game_window_y = previous.game_window_y;
    out.game_window_width = previous.game_window_width;
    out.game_window_height = previous.game_window_height;
    out.game_window_frame_x = previous.game_window_frame_x;
    out.game_window_frame_y = previous.game_window_frame_y;
    out.game_window_frame_width = previous.game_window_frame_width;
    out.game_window_frame_height = previous.game_window_frame_height;
    out.game_resolution_width = previous.game_resolution_width;
    out.game_resolution_height = previous.game_resolution_height;
    out.game_dpi = previous.game_dpi;
    out.game_dpi_scale = previous.game_dpi_scale;
    out.game_monitor_index = previous.game_monitor_index;
    out.game_window_mode = previous.game_window_mode;
}

#if defined(_WIN32)

using GetDpiForWindowFn = UINT(WINAPI *)(HWND);
using GetDpiForSystemFn = UINT(WINAPI *)();
using GetDpiForMonitorFn = HRESULT(WINAPI *)(HMONITOR, int, UINT *, UINT *);
using GetThreadDpiAwarenessContextFn = HANDLE(WINAPI *)();
using GetWindowDpiAwarenessContextFn = HANDLE(WINAPI *)(HWND);
using GetAwarenessFromDpiAwarenessContextFn = int(WINAPI *)(HANDLE);
using GetProcessDpiAwarenessFn = HRESULT(WINAPI *)(HANDLE, int *);

inline GetDpiForWindowFn get_dpi_for_window_fn()
{
    static GetDpiForWindowFn fn = []() -> GetDpiForWindowFn {
        HMODULE user32 = GetModuleHandleW(L"user32.dll");
        return user32 ? reinterpret_cast<GetDpiForWindowFn>(GetProcAddress(user32, "GetDpiForWindow")) : nullptr;
    }();
    return fn;
}

inline GetDpiForSystemFn get_dpi_for_system_fn()
{
    static GetDpiForSystemFn fn = []() -> GetDpiForSystemFn {
        HMODULE user32 = GetModuleHandleW(L"user32.dll");
        return user32 ? reinterpret_cast<GetDpiForSystemFn>(GetProcAddress(user32, "GetDpiForSystem")) : nullptr;
    }();
    return fn;
}

inline GetDpiForMonitorFn get_dpi_for_monitor_fn()
{
    static GetDpiForMonitorFn fn = []() -> GetDpiForMonitorFn {
        HMODULE shcore = LoadLibraryW(L"shcore.dll");
        return shcore ? reinterpret_cast<GetDpiForMonitorFn>(GetProcAddress(shcore, "GetDpiForMonitor")) : nullptr;
    }();
    return fn;
}

inline int fallback_system_dpi()
{
    HDC dc = GetDC(nullptr);
    if (!dc)
        return 96;
    int dpi = GetDeviceCaps(dc, LOGPIXELSX);
    ReleaseDC(nullptr, dc);
    return dpi > 0 ? dpi : 96;
}

inline int dpi_for_monitor(HMONITOR monitor)
{
    if (GetDpiForMonitorFn fn = get_dpi_for_monitor_fn()) {
        UINT xdpi = 96, ydpi = 96;
        // MDT_EFFECTIVE_DPI = 0
        if (SUCCEEDED(fn(monitor, 0, &xdpi, &ydpi)) && xdpi > 0)
            return static_cast<int>(xdpi);
    }
    return 0;
}

inline int system_dpi()
{
    if (GetDpiForSystemFn fn = get_dpi_for_system_fn()) {
        UINT dpi = fn();
        if (dpi > 0)
            return static_cast<int>(dpi);
    }
    HMONITOR primary = MonitorFromPoint(POINT{ 0, 0 }, MONITOR_DEFAULTTOPRIMARY);
    int dpi = primary ? dpi_for_monitor(primary) : 0;
    return dpi > 0 ? dpi : fallback_system_dpi();
}

inline int window_dpi(HWND hwnd, HMONITOR monitor, int fallback_dpi)
{
    if (hwnd) {
        if (GetDpiForWindowFn fn = get_dpi_for_window_fn()) {
            UINT dpi = fn(hwnd);
            if (dpi > 0)
                return static_cast<int>(dpi);
        }
    }
    int dpi = monitor ? dpi_for_monitor(monitor) : 0;
    return dpi > 0 ? dpi : fallback_dpi;
}

inline GetAwarenessFromDpiAwarenessContextFn get_awareness_from_context_fn()
{
    static GetAwarenessFromDpiAwarenessContextFn fn = []() -> GetAwarenessFromDpiAwarenessContextFn {
        HMODULE user32 = GetModuleHandleW(L"user32.dll");
        return user32 ? reinterpret_cast<GetAwarenessFromDpiAwarenessContextFn>(
            GetProcAddress(user32, "GetAwarenessFromDpiAwarenessContext")) : nullptr;
    }();
    return fn;
}

inline GetThreadDpiAwarenessContextFn get_thread_dpi_awareness_context_fn()
{
    static GetThreadDpiAwarenessContextFn fn = []() -> GetThreadDpiAwarenessContextFn {
        HMODULE user32 = GetModuleHandleW(L"user32.dll");
        return user32 ? reinterpret_cast<GetThreadDpiAwarenessContextFn>(
            GetProcAddress(user32, "GetThreadDpiAwarenessContext")) : nullptr;
    }();
    return fn;
}

inline GetWindowDpiAwarenessContextFn get_window_dpi_awareness_context_fn()
{
    static GetWindowDpiAwarenessContextFn fn = []() -> GetWindowDpiAwarenessContextFn {
        HMODULE user32 = GetModuleHandleW(L"user32.dll");
        return user32 ? reinterpret_cast<GetWindowDpiAwarenessContextFn>(
            GetProcAddress(user32, "GetWindowDpiAwarenessContext")) : nullptr;
    }();
    return fn;
}

inline GetProcessDpiAwarenessFn get_process_dpi_awareness_fn()
{
    static GetProcessDpiAwarenessFn fn = []() -> GetProcessDpiAwarenessFn {
        HMODULE shcore = LoadLibraryW(L"shcore.dll");
        return shcore ? reinterpret_cast<GetProcessDpiAwarenessFn>(
            GetProcAddress(shcore, "GetProcessDpiAwareness")) : nullptr;
    }();
    return fn;
}

inline int normalize_dpi_awareness(int awareness)
{
    switch (awareness) {
    case GSE_DPI_AWARENESS_UNAWARE:
    case GSE_DPI_AWARENESS_SYSTEM:
    case GSE_DPI_AWARENESS_PER_MONITOR:
        return awareness;
    default:
        return GSE_DPI_AWARENESS_UNKNOWN;
    }
}

inline int process_dpi_awareness()
{
    if (GetThreadDpiAwarenessContextFn thread_fn = get_thread_dpi_awareness_context_fn()) {
        if (GetAwarenessFromDpiAwarenessContextFn awareness_fn = get_awareness_from_context_fn()) {
            int awareness = awareness_fn(thread_fn());
            awareness = normalize_dpi_awareness(awareness);
            if (awareness != GSE_DPI_AWARENESS_UNKNOWN)
                return awareness;
        }
    }
    if (GetProcessDpiAwarenessFn fn = get_process_dpi_awareness_fn()) {
        int awareness = -1;
        if (SUCCEEDED(fn(GetCurrentProcess(), &awareness))) {
            awareness = normalize_dpi_awareness(awareness);
            if (awareness != GSE_DPI_AWARENESS_UNKNOWN)
                return awareness;
        }
    }
    return GSE_DPI_AWARENESS_UNKNOWN;
}

inline int window_dpi_awareness(HWND hwnd)
{
    if (hwnd) {
        if (GetWindowDpiAwarenessContextFn window_fn = get_window_dpi_awareness_context_fn()) {
            if (GetAwarenessFromDpiAwarenessContextFn awareness_fn = get_awareness_from_context_fn()) {
                int awareness = awareness_fn(window_fn(hwnd));
                awareness = normalize_dpi_awareness(awareness);
                if (awareness != GSE_DPI_AWARENESS_UNKNOWN)
                    return awareness;
            }
        }
    }
    return process_dpi_awareness();
}

inline void wide_to_utf8(const wchar_t *src, char *dst, size_t dst_size)
{
    if (!dst || dst_size == 0)
        return;
    dst[0] = '\0';
    if (!src || !src[0])
        return;
    WideCharToMultiByte(CP_UTF8, 0, src, -1, dst, static_cast<int>(dst_size), nullptr, nullptr);
    dst[dst_size - 1] = '\0';
}

inline HWND find_game_window()
{
    struct FindWindowCtx {
        DWORD pid = 0;
        HWND best = nullptr;
        long long best_area = -1;
    };

    FindWindowCtx ctx{ GetCurrentProcessId() };
    EnumWindows([](HWND hwnd, LPARAM lparam) -> BOOL {
        auto *c = reinterpret_cast<FindWindowCtx *>(lparam);
        if (!IsWindowVisible(hwnd))
            return TRUE;
        DWORD pid = 0;
        GetWindowThreadProcessId(hwnd, &pid);
        if (pid != c->pid)
            return TRUE;
        RECT rect{};
        if (!GetWindowRect(hwnd, &rect))
            return TRUE;
        long long w = static_cast<long long>(rect.right - rect.left);
        long long h = static_cast<long long>(rect.bottom - rect.top);
        if (w <= 0 || h <= 0)
            return TRUE;
        long long area = w * h;
        if (area > c->best_area) {
            c->best_area = area;
            c->best = hwnd;
        }
        return TRUE;
    }, reinterpret_cast<LPARAM>(&ctx));

    if (ctx.best)
        return ctx.best;

    HWND fg = GetForegroundWindow();
    if (fg) {
        DWORD pid = 0;
        GetWindowThreadProcessId(fg, &pid);
        if (pid == GetCurrentProcessId())
            return fg;
    }
    return nullptr;
}

struct MonitorEnumCtx {
    GSE_DisplayMetrics *metrics = nullptr;
    HMONITOR game_monitor = nullptr;
    RECT game_monitor_rect{};
    bool has_game_monitor_rect = false;
    int32_t primary_desktop_width = 0;
    int32_t primary_desktop_height = 0;
    bool has_primary_desktop_mode = false;
    int32_t primary_active_width = 0;
    int32_t primary_active_height = 0;
    int32_t primary_active_refresh_hz = 0;
    bool has_primary_active_mode = false;
};

inline BOOL CALLBACK enum_monitor_proc(HMONITOR hmon, HDC, LPRECT, LPARAM lparam)
{
    auto *ctx = reinterpret_cast<MonitorEnumCtx *>(lparam);
    if (!ctx || !ctx->metrics)
        return TRUE;
    if (ctx->metrics->monitor_count >= GSE_MAX_MONITORS)
        return FALSE;

    MONITORINFOEXW mi{};
    mi.cbSize = sizeof(mi);
    if (!GetMonitorInfoW(hmon, &mi))
        return TRUE;

    GSE_MonitorInfo &m = ctx->metrics->monitors[ctx->metrics->monitor_count];
    std::memset(&m, 0, sizeof(m));
    wide_to_utf8(mi.szDevice, m.device_name, sizeof(m.device_name));

    DISPLAY_DEVICEW dd{};
    dd.cb = sizeof(dd);
    if (EnumDisplayDevicesW(mi.szDevice, 0, &dd, 0) && dd.DeviceString[0])
        wide_to_utf8(dd.DeviceString, m.name, sizeof(m.name));
    if (!m.name[0])
        std::strncpy(m.name, m.device_name, sizeof(m.name) - 1);

    m.x = mi.rcMonitor.left;
    m.y = mi.rcMonitor.top;
    m.width = mi.rcMonitor.right - mi.rcMonitor.left;
    m.height = mi.rcMonitor.bottom - mi.rcMonitor.top;
    m.work_x = mi.rcWork.left;
    m.work_y = mi.rcWork.top;
    m.work_width = mi.rcWork.right - mi.rcWork.left;
    m.work_height = mi.rcWork.bottom - mi.rcWork.top;
    m.is_primary = (mi.dwFlags & MONITORINFOF_PRIMARY) ? 1 : 0;

    // Exclusive-fullscreen games temporarily change the current display mode to
    // the game resolution. The registry mode retains the desktop resolution the
    // user configured, so prefer it for monitor/desktop metrics and fall back to
    // the current mode when the registry value is unavailable.
    DEVMODEW dm{};
    dm.dmSize = sizeof(dm);
    const bool has_registry_mode =
        EnumDisplaySettingsW(mi.szDevice, ENUM_REGISTRY_SETTINGS, &dm) &&
        dm.dmPelsWidth > 0 && dm.dmPelsHeight > 0;
    if (!has_registry_mode) {
        dm = DEVMODEW{};
        dm.dmSize = sizeof(dm);
        if (!EnumDisplaySettingsW(mi.szDevice, ENUM_CURRENT_SETTINGS, &dm) ||
            dm.dmPelsWidth <= 0 || dm.dmPelsHeight <= 0) {
            dm.dmPelsWidth = 0;
            dm.dmPelsHeight = 0;
        }
    }
    if (dm.dmPelsWidth > 0 && dm.dmPelsHeight > 0) {
        m.width = static_cast<int32_t>(dm.dmPelsWidth);
        m.height = static_cast<int32_t>(dm.dmPelsHeight);
        m.refresh_hz = static_cast<int32_t>(dm.dmDisplayFrequency);
        m.bpc = static_cast<int32_t>(dm.dmBitsPerPel);
    }
    if (has_registry_mode && m.is_primary) {
        ctx->primary_desktop_width = m.width;
        ctx->primary_desktop_height = m.height;
        ctx->has_primary_desktop_mode = true;
    }

    DEVMODEW current_dm{};
    current_dm.dmSize = sizeof(current_dm);
    if (EnumDisplaySettingsW(mi.szDevice, ENUM_CURRENT_SETTINGS, &current_dm) &&
        current_dm.dmPelsWidth > 0 && current_dm.dmPelsHeight > 0) {
        m.current_width = static_cast<int32_t>(current_dm.dmPelsWidth);
        m.current_height = static_cast<int32_t>(current_dm.dmPelsHeight);
        m.current_refresh_hz = static_cast<int32_t>(current_dm.dmDisplayFrequency);
        m.current_bpc = static_cast<int32_t>(current_dm.dmBitsPerPel);
    } else {
        m.current_width = m.width;
        m.current_height = m.height;
        m.current_refresh_hz = m.refresh_hz;
        m.current_bpc = m.bpc;
    }
    if (m.is_primary && m.current_width > 0 && m.current_height > 0) {
        ctx->primary_active_width = m.current_width;
        ctx->primary_active_height = m.current_height;
        ctx->primary_active_refresh_hz = m.current_refresh_hz;
        ctx->has_primary_active_mode = true;
    }

    int dpi = dpi_for_monitor(hmon);
    if (dpi <= 0)
        dpi = 96;
    m.dpi_x = dpi;
    m.dpi_y = dpi;

    const bool is_game_monitor =
        (ctx->game_monitor && hmon == ctx->game_monitor) ||
        (ctx->has_game_monitor_rect &&
         mi.rcMonitor.left == ctx->game_monitor_rect.left &&
         mi.rcMonitor.top == ctx->game_monitor_rect.top &&
         mi.rcMonitor.right == ctx->game_monitor_rect.right &&
         mi.rcMonitor.bottom == ctx->game_monitor_rect.bottom);
    m.is_game_monitor = is_game_monitor ? 1 : 0;
    if (is_game_monitor)
        ctx->metrics->game_monitor_index = ctx->metrics->monitor_count;

    ctx->metrics->monitor_count++;
    return TRUE;
}

inline bool query_display_metrics(GSE_DisplayMetrics &out, float display_w = 0.0f, float display_h = 0.0f, void *game_hwnd = nullptr)
{
    reset_display_metrics(out);

    HWND hwnd = game_hwnd ? reinterpret_cast<HWND>(game_hwnd) : find_game_window();

    out.system_width = GetSystemMetrics(SM_CXSCREEN);
    out.system_height = GetSystemMetrics(SM_CYSCREEN);
    out.virtual_x = GetSystemMetrics(SM_XVIRTUALSCREEN);
    out.virtual_y = GetSystemMetrics(SM_YVIRTUALSCREEN);
    out.virtual_width = GetSystemMetrics(SM_CXVIRTUALSCREEN);
    out.virtual_height = GetSystemMetrics(SM_CYVIRTUALSCREEN);

    out.process_dpi_awareness = process_dpi_awareness();
    out.system_dpi = system_dpi();
    out.system_dpi_scale = static_cast<float>(out.system_dpi) / 96.0f;

    HMONITOR game_monitor = nullptr;
    RECT game_monitor_rect{};
    bool has_game_monitor_rect = false;
    LONG_PTR window_style = 0;
    RECT window_rect{};
    bool has_window_rect = false;

    if (hwnd) {
        if (IsWindowVisible(hwnd))
            out.game_window_flags |= GSE_WINFLAG_VISIBLE;
        if (IsIconic(hwnd))
            out.game_window_flags |= GSE_WINFLAG_MINIMIZED;
        if (IsZoomed(hwnd))
            out.game_window_flags |= GSE_WINFLAG_MAXIMIZED;
        if (GetForegroundWindow() == hwnd)
            out.game_window_flags |= GSE_WINFLAG_FOREGROUND;

        out.window_dpi_awareness = window_dpi_awareness(hwnd);
        window_style = GetWindowLongPtrW(hwnd, GWL_STYLE);
        if (GetWindowRect(hwnd, &window_rect)) {
            has_window_rect = true;
            out.game_window_frame_x = window_rect.left;
            out.game_window_frame_y = window_rect.top;
            out.game_window_frame_width = window_rect.right - window_rect.left;
            out.game_window_frame_height = window_rect.bottom - window_rect.top;
        }

        RECT client{};
        if (GetClientRect(hwnd, &client)) {
            out.game_window_width = client.right - client.left;
            out.game_window_height = client.bottom - client.top;
            POINT origin{ 0, 0 };
            if (ClientToScreen(hwnd, &origin)) {
                out.game_window_x = origin.x;
                out.game_window_y = origin.y;
            }
        }

        if (display_w > 1.0f && display_h > 1.0f) {
            out.game_resolution_width = static_cast<int32_t>(display_w + 0.5f);
            out.game_resolution_height = static_cast<int32_t>(display_h + 0.5f);
        } else {
            out.game_resolution_width = out.game_window_width;
            out.game_resolution_height = out.game_window_height;
        }

        game_monitor = MonitorFromWindow(hwnd, MONITOR_DEFAULTTONEAREST);
        if (game_monitor) {
            MONITORINFO mi{};
            mi.cbSize = sizeof(mi);
            if (GetMonitorInfoW(game_monitor, &mi)) {
                game_monitor_rect = mi.rcMonitor;
                has_game_monitor_rect = true;
            }
        }
    } else {
        out.window_dpi_awareness = out.process_dpi_awareness;
        if (display_w > 1.0f && display_h > 1.0f) {
            out.game_resolution_width = static_cast<int32_t>(display_w + 0.5f);
            out.game_resolution_height = static_cast<int32_t>(display_h + 0.5f);
        }
    }

    MonitorEnumCtx ctx{};
    ctx.metrics = &out;
    ctx.game_monitor = game_monitor;
    ctx.game_monitor_rect = game_monitor_rect;
    ctx.has_game_monitor_rect = has_game_monitor_rect;
    EnumDisplayMonitors(nullptr, nullptr, enum_monitor_proc, reinterpret_cast<LPARAM>(&ctx));

    if (ctx.has_primary_desktop_mode) {
        out.system_width = ctx.primary_desktop_width;
        out.system_height = ctx.primary_desktop_height;
        if (out.monitor_count == 1) {
            out.virtual_x = 0;
            out.virtual_y = 0;
            out.virtual_width = out.system_width;
            out.virtual_height = out.system_height;
        }
    }
    if (ctx.has_primary_active_mode) {
        out.active_width = ctx.primary_active_width;
        out.active_height = ctx.primary_active_height;
        out.active_refresh_hz = ctx.primary_active_refresh_hz;
    } else {
        out.active_width = out.system_width;
        out.active_height = out.system_height;
    }

    if (hwnd && !(out.game_window_flags & GSE_WINFLAG_MINIMIZED)) {
        const bool has_caption = (window_style & WS_CAPTION) == WS_CAPTION;
        const bool has_popup = (window_style & WS_POPUP) != 0;
        bool covers_monitor = false;
        if (has_window_rect && has_game_monitor_rect) {
            auto near_edge = [](LONG a, LONG b) { LONG d = a - b; return d >= -2 && d <= 2; };
            covers_monitor =
                near_edge(window_rect.left, game_monitor_rect.left) &&
                near_edge(window_rect.top, game_monitor_rect.top) &&
                near_edge(window_rect.right, game_monitor_rect.right) &&
                near_edge(window_rect.bottom, game_monitor_rect.bottom);
        }

        if (has_popup && !has_caption && covers_monitor) {
            bool active_mode_changed = false;
            if (out.game_monitor_index >= 0 && out.game_monitor_index < out.monitor_count) {
                const GSE_MonitorInfo &gm = out.monitors[out.game_monitor_index];
                active_mode_changed =
                    gm.width > 0 && gm.height > 0 &&
                    gm.current_width > 0 && gm.current_height > 0 &&
                    (gm.width != gm.current_width || gm.height != gm.current_height);
            }
            out.game_window_mode = active_mode_changed
                ? GSE_GAME_WINDOW_EXCLUSIVE_FULLSCREEN
                : GSE_GAME_WINDOW_BORDERLESS;
        } else if (has_popup && !has_caption) {
            out.game_window_mode = GSE_GAME_WINDOW_BORDERLESS;
        } else {
            out.game_window_mode = GSE_GAME_WINDOW_WINDOWED;
        }
    }

    out.game_dpi = window_dpi(hwnd, game_monitor, out.system_dpi);
    out.game_dpi_scale = static_cast<float>(out.game_dpi) / 96.0f;

    out.available = 1;
    return true;
}

#else

inline bool query_display_metrics(GSE_DisplayMetrics &out, float display_w = 0.0f, float display_h = 0.0f, void * = nullptr)
{
    reset_display_metrics(out);
    if (display_w > 1.0f && display_h > 1.0f) {
        out.game_resolution_width = static_cast<int32_t>(display_w + 0.5f);
        out.game_resolution_height = static_cast<int32_t>(display_h + 0.5f);
        out.available = 1;
        return true;
    }
    return false;
}

#endif

inline void append_display_metrics_diagnostics(std::string &out, const GSE_DisplayMetrics &m)
{
    char line[512];
    if (!m.available) {
        out += "display_metrics: unavailable\n";
        return;
    }

    snprintf(line, sizeof(line),
        "display_metrics:\n"
        "  game=%dx%d dpi=%d (%.2fx) window_client=%dx%d at (%d,%d) outer=%dx%d at (%d,%d)\n"
        "  mode=%s flags=0x%x (visible=%d minimized=%d maximized=%d foreground=%d)\n"
        "  dpi_awareness: process=%s window=%s\n"
        "  system_desktop=%dx%d active=%dx%d@%dHz virtual=%dx%d at (%d,%d) monitors=%d game_monitor=%d\n",
        m.game_resolution_width, m.game_resolution_height,
        m.game_dpi, m.game_dpi_scale,
        m.game_window_width, m.game_window_height, m.game_window_x, m.game_window_y,
        m.game_window_frame_width, m.game_window_frame_height,
        m.game_window_frame_x, m.game_window_frame_y,
        game_window_mode_name(m.game_window_mode),
        static_cast<unsigned>(m.game_window_flags),
        (m.game_window_flags & GSE_WINFLAG_VISIBLE) ? 1 : 0,
        (m.game_window_flags & GSE_WINFLAG_MINIMIZED) ? 1 : 0,
        (m.game_window_flags & GSE_WINFLAG_MAXIMIZED) ? 1 : 0,
        (m.game_window_flags & GSE_WINFLAG_FOREGROUND) ? 1 : 0,
        dpi_awareness_name(m.process_dpi_awareness),
        dpi_awareness_name(m.window_dpi_awareness),
        m.system_width, m.system_height,
        m.active_width, m.active_height, m.active_refresh_hz,
        m.virtual_width, m.virtual_height, m.virtual_x, m.virtual_y,
        m.monitor_count, m.game_monitor_index);
    out += line;

    for (int i = 0; i < m.monitor_count && i < GSE_MAX_MONITORS; ++i) {
        const GSE_MonitorInfo &mon = m.monitors[i];
        snprintf(line, sizeof(line),
            "  monitor[%d] \"%s\" (%s) desktop=%dx%d at (%d,%d) active=%dx%d@%dHz bpc=%d "
            "work=%dx%d at (%d,%d) dpi=%d primary=%d game=%d\n",
            i, mon.name, mon.device_name,
            mon.width, mon.height, mon.x, mon.y,
            mon.current_width, mon.current_height, mon.current_refresh_hz, mon.current_bpc,
            mon.work_width, mon.work_height, mon.work_x, mon.work_y,
            mon.dpi_x, mon.is_primary ? 1 : 0, mon.is_game_monitor ? 1 : 0);
        out += line;
    }
}

} // namespace gse_overlay_display
