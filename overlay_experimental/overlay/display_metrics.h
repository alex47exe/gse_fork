#pragma once

#include "../overlay_bridge.h"

#include <cstring>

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
}

#if defined(_WIN32)

using GetDpiForWindowFn = UINT(WINAPI *)(HWND);
using GetDpiForSystemFn = UINT(WINAPI *)();
using GetDpiForMonitorFn = HRESULT(WINAPI *)(HMONITOR, int, UINT *, UINT *);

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

    out.system_dpi = system_dpi();
    out.system_dpi_scale = static_cast<float>(out.system_dpi) / 96.0f;

    HMONITOR game_monitor = nullptr;
    RECT game_monitor_rect{};
    bool has_game_monitor_rect = false;

    if (hwnd) {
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
    } else if (display_w > 1.0f && display_h > 1.0f) {
        out.game_resolution_width = static_cast<int32_t>(display_w + 0.5f);
        out.game_resolution_height = static_cast<int32_t>(display_h + 0.5f);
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

} // namespace gse_overlay_display
