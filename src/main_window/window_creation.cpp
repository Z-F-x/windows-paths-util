#include "main_window.h"
#include "theme_manager.h"
#include "icon_generator.h"
#include <windows.h>
#include <stdexcept>

namespace windows_paths_util {

// Forward declaration
extern bool initialize_common_controls_once();

main_window::main_window(HINSTANCE instance)
    : instance_(instance)
    , persistence_(std::make_unique<persistence_manager>()) {
    // Initialize common controls before anything else
    if (!initialize_common_controls_once()) {
        throw std::runtime_error("Failed to initialize common controls");
    }
    register_window_class(instance);

    // Create application icon for later use
    app_icon_ = icon_generator::create_from_character(L"🗀", 32);
}

bool main_window::create(int cmd_show) {
    // Get screen dimensions for centering
    int screen_width = GetSystemMetrics(SM_CXSCREEN);
    int screen_height = GetSystemMetrics(SM_CYSCREEN);

    // Define window dimensions
    constexpr int window_width = 700;
    constexpr int window_height = 550;

    // Calculate centered position
    int x = (screen_width - window_width) / 2;
    int y = (screen_height - window_height) / 2;

    hwnd_ = CreateWindowExW(
        0,
        class_name_,
        L"",  // Empty title - icon will still show in title bar
        WS_OVERLAPPEDWINDOW | WS_VISIBLE,
        x, y,  // Centered position instead of CW_USEDEFAULT
        window_width, window_height,
        nullptr,
        nullptr,
        instance_,
        this
    );

    if (hwnd_ == nullptr) {
        MessageBoxW(nullptr, L"Failed to create main window!", L"Error", MB_OK | MB_ICONERROR);
        return false;
    }

    // Set window icons for title bar and taskbar
    if (app_icon_ != nullptr) {
        SendMessageW(hwnd_, WM_SETICON, ICON_BIG, reinterpret_cast<LPARAM>(app_icon_));
        SendMessageW(hwnd_, WM_SETICON, ICON_SMALL, reinterpret_cast<LPARAM>(app_icon_));
    }

    ShowWindow(hwnd_, cmd_show);
    UpdateWindow(hwnd_);

    return true;
}

int main_window::run_message_loop() {
    MSG msg{};

    while (GetMessageW(&msg, nullptr, 0, 0)) {
        TranslateMessage(&msg);
        DispatchMessageW(&msg);
    }

    return static_cast<int>(msg.wParam);
}

} // namespace windows_paths_util
