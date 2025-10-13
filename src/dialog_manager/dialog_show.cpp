#include "dialog_manager.h"
#include <windows.h>

namespace windows_paths_util {

// Forward declaration
struct dialog_state {
    std::wstring* result;
    HWND edit_control;
    HWND label_control;
    HWND ok_button;
    HWND cancel_button;
    bool ok_pressed;
    HBRUSH bg_brush;
    HBRUSH control_brush;
    bool* ok_pressed_out;  // Pointer to return ok_pressed status
};

std::optional<std::wstring> dialog_manager::show_input_dialog(
    HWND parent,
    const wchar_t* title,
    const std::wstring& initial_value
) const noexcept {
    std::wstring result = initial_value;
    bool ok_pressed = false;

    // Create state on stack that includes ok_pressed tracking
    dialog_state init_state{};
    init_state.result = &result;
    init_state.ok_pressed = false;
    init_state.bg_brush = nullptr;
    init_state.control_brush = nullptr;
    init_state.ok_pressed_out = &ok_pressed;  // Track OK button status

    // Create modern dialog window with proper sizing
    HWND hdlg = CreateWindowExW(
        WS_EX_DLGMODALFRAME | WS_EX_TOPMOST,
        dialog_class_name_,
        title,
        WS_POPUP | WS_CAPTION | WS_SYSMENU | WS_VISIBLE,
        CW_USEDEFAULT, CW_USEDEFAULT,
        520, 220,  // Increased width from 440 to 520, height from 200 to 220
        parent,
        nullptr,
        instance_,
        &init_state
    );

    if (hdlg == nullptr) {
        return std::nullopt;
    }

    // Center dialog on parent
    if (parent) {
        RECT parent_rect, dialog_rect;
        GetWindowRect(parent, &parent_rect);
        GetWindowRect(hdlg, &dialog_rect);

        int x = parent_rect.left + (parent_rect.right - parent_rect.left - (dialog_rect.right - dialog_rect.left)) / 2;
        int y = parent_rect.top + (parent_rect.bottom - parent_rect.top - (dialog_rect.bottom - dialog_rect.top)) / 2;

        SetWindowPos(hdlg, HWND_TOP, x, y, 0, 0, SWP_NOSIZE);

        // Disable parent to make dialog modal
        EnableWindow(parent, FALSE);
    }

    // Modal message loop
    MSG msg{};
    bool dialog_active = true;

    while (dialog_active && GetMessageW(&msg, nullptr, 0, 0)) {
        if (msg.message == WM_QUIT) {
            PostQuitMessage(static_cast<int>(msg.wParam));
            break;
        }

        if (!IsWindow(hdlg)) {
            dialog_active = false;
            break;
        }

        // Handle dialog keyboard navigation
        if (msg.message == WM_KEYDOWN) {
            if (msg.wParam == VK_ESCAPE) {
                DestroyWindow(hdlg);
                dialog_active = false;
                break;
            }
            if (msg.wParam == VK_RETURN) {
                SendMessageW(hdlg, WM_COMMAND, MAKEWPARAM(102, 0), 0); // OK button
                continue;
            }
        }

        if (!IsDialogMessageW(hdlg, &msg)) {
            TranslateMessage(&msg);
            DispatchMessageW(&msg);
        }
    }

    // Re-enable parent window
    if (parent) {
        EnableWindow(parent, TRUE);
        SetForegroundWindow(parent);
    }

    // Check if OK was pressed and return result
    if (ok_pressed && !result.empty()) {
        return result;
    }

    return std::nullopt;
}

void dialog_manager::show_message(
    HWND parent,
    const wchar_t* message,
    const wchar_t* title,
    UINT type
) noexcept {
    MessageBoxW(parent, message, title, type);
}

bool dialog_manager::show_confirmation(
    HWND parent,
    const wchar_t* message,
    const wchar_t* title
) noexcept {
    return MessageBoxW(parent, message, title, MB_YESNO | MB_ICONQUESTION) == IDYES;
}

} // namespace windows_paths_util
