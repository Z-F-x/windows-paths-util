#include "dialog_manager.h"
#include "theme_manager.h"
#include <windows.h>

namespace windows_paths_util {

// Static member initialization
bool dialog_manager::is_class_registered_ = false;

dialog_manager::dialog_manager(HINSTANCE instance) noexcept
    : instance_(instance) {
    register_dialog_class(instance);
}

void dialog_manager::register_dialog_class(HINSTANCE instance) noexcept {
    if (is_class_registered_) {
        return;
    }

    WNDCLASSW wc{};
    wc.lpfnWndProc = dialog_proc;
    wc.hInstance = instance;
    wc.lpszClassName = dialog_class_name_;
    wc.hbrBackground = CreateSolidBrush(theme_manager::dark_background);
    wc.hCursor = LoadCursorW(nullptr, IDC_ARROW);
    wc.style = CS_DROPSHADOW;

    if (RegisterClassW(&wc) != 0) {
        is_class_registered_ = true;
    }
}

} // namespace windows_paths_util
