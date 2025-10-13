#include "main_window.h"
#include "theme_manager.h"
#include "windows_wrappers.h"
#include "icon_generator.h"
#include <windows.h>

namespace windows_paths_util {

// Static member definition
bool main_window::is_class_registered_ = false;

void main_window::register_window_class(HINSTANCE instance) {
    if (is_class_registered_) {
        return;
    }

    brush_handle background_brush(CreateSolidBrush(theme_manager::dark_background));

    // Create application icons from Unicode character 🗀
    HICON large_icon = icon_generator::create_from_character(L"🗀", 32);
    HICON small_icon = icon_generator::create_from_character(L"🗀", 16);

    WNDCLASSEXW wc{};
    wc.cbSize = sizeof(WNDCLASSEXW);
    wc.lpfnWndProc = window_proc;
    wc.hInstance = instance;
    wc.lpszClassName = class_name_;
    wc.hCursor = LoadCursorW(nullptr, IDC_ARROW);
    wc.hbrBackground = background_brush.release();
    wc.hIcon = large_icon;         // Large icon (title bar and Alt+Tab)
    wc.hIconSm = small_icon;       // Small icon (taskbar)

    if (RegisterClassExW(&wc) != 0) {
        is_class_registered_ = true;
    }
}

} // namespace windows_paths_util
