#ifndef WINDOWS_PATHS_UTIL_THEME_MANAGER_H
#define WINDOWS_PATHS_UTIL_THEME_MANAGER_H

#include <windows.h>

namespace windows_paths_util {

class theme_manager {
public:
    theme_manager() = default;
    ~theme_manager() = default;

    // Non-copyable, non-movable
    theme_manager(const theme_manager&) = delete;
    theme_manager& operator=(const theme_manager&) = delete;
    theme_manager(theme_manager&&) = delete;
    theme_manager& operator=(theme_manager&&) = delete;

    [[nodiscard]] static bool is_dark_theme_enabled() noexcept;
    static void enable_mica_effect(HWND hwnd) noexcept;
    static void apply_dark_mode(HWND hwnd) noexcept;
    static void apply_modern_theme(HWND hwnd, const wchar_t* theme_name = L"Explorer") noexcept;

    // Color constants for dark theme
    static constexpr COLORREF dark_background = RGB(0x1A, 0x1A, 0x1A);
    static constexpr COLORREF dark_control = RGB(0x2D, 0x2D, 0x2D);
    static constexpr COLORREF dark_border = RGB(0x40, 0x40, 0x40);
    static constexpr COLORREF dark_text = RGB(0xFF, 0xFF, 0xFF);
    static constexpr COLORREF dark_focused_border = RGB(0x60, 0x60, 0x60);
};

} // namespace windows_paths_util

#endif // WINDOWS_PATHS_UTIL_THEME_MANAGER_H
