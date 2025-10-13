#include "theme_manager.h"
#include "windows_wrappers.h"
#include <dwmapi.h>
#include <uxtheme.h>

#pragma comment(lib, "dwmapi.lib")
#pragma comment(lib, "uxtheme.lib")

namespace windows_paths_util {

constexpr DWORD DWMWA_USE_IMMERSIVE_DARK_MODE_OLD = 19;
constexpr DWORD DWMWA_USE_IMMERSIVE_DARK_MODE_NEW = 20;
constexpr DWORD DWMWA_SYSTEMBACKDROP_TYPE = 38;
constexpr DWORD DWMWA_WINDOW_CORNER_PREFERENCE = 33;

bool theme_manager::is_dark_theme_enabled() noexcept {
    auto key = open_registry_key(
        HKEY_CURRENT_USER,
        L"Software\\Microsoft\\Windows\\CurrentVersion\\Themes\\Personalize"
    );

    if (!key) {
        return false;
    }

    auto value = key.query_dword(L"AppsUseLightTheme");
    return value.has_value() && value.value() == 0;
}

void theme_manager::enable_mica_effect(HWND hwnd) noexcept {
    if (hwnd == nullptr) {
        return;
    }

    // Enable Mica material for Windows 11
    DWORD backdrop_type = 1; // DWMSBT_MAINWINDOW
    DwmSetWindowAttribute(hwnd, DWMWA_SYSTEMBACKDROP_TYPE,
                         &backdrop_type, sizeof(backdrop_type));

    // Enable rounded corners
    DWORD corner_preference = 1; // DWMWCP_ROUND
    DwmSetWindowAttribute(hwnd, DWMWA_WINDOW_CORNER_PREFERENCE,
                         &corner_preference, sizeof(corner_preference));
}

void theme_manager::apply_dark_mode(HWND hwnd) noexcept {
    if (hwnd == nullptr) {
        return;
    }

    BOOL use_dark_mode = TRUE;

    // Try Windows 11 dark mode attribute
    DwmSetWindowAttribute(hwnd, DWMWA_USE_IMMERSIVE_DARK_MODE_NEW,
                         &use_dark_mode, sizeof(use_dark_mode));

    // Also try Windows 10 dark mode attribute for compatibility
    DwmSetWindowAttribute(hwnd, DWMWA_USE_IMMERSIVE_DARK_MODE_OLD,
                         &use_dark_mode, sizeof(use_dark_mode));

    // Apply dark background brush
    brush_handle dark_brush(CreateSolidBrush(dark_background));
    if (dark_brush) {
        SetClassLongPtrW(hwnd, GCLP_HBRBACKGROUND,
                        reinterpret_cast<LONG_PTR>(dark_brush.release()));
    }
}

void theme_manager::apply_modern_theme(HWND hwnd, const wchar_t* theme_name) noexcept {
    if (hwnd == nullptr || theme_name == nullptr) {
        return;
    }

    SetWindowTheme(hwnd, theme_name, nullptr);
    SendMessageW(hwnd, WM_THEMECHANGED, 0, 0);
}

} // namespace windows_paths_util
