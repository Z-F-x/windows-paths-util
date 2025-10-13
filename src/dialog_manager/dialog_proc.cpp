#include "dialog_manager.h"
#include "theme_manager.h"
#include "windows_wrappers.h"
#include <dwmapi.h>
#include <array>
#include <memory>

#pragma comment(lib, "dwmapi.lib")

namespace windows_paths_util {

// Dialog state structure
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

// Control IDs
constexpr int ID_STATIC_LABEL = 100;
constexpr int ID_EDIT_TEXT = 101;
constexpr int ID_BTN_OK = 102;
constexpr int ID_BTN_CANCEL = 103;

// Modern dialog styling
constexpr int DIALOG_PADDING = 20;
constexpr int CONTROL_SPACING = 12;
constexpr int BUTTON_HEIGHT = 32;
constexpr int BUTTON_WIDTH = 100;
constexpr int EDIT_HEIGHT = 32;
constexpr int LABEL_HEIGHT = 20;

LRESULT CALLBACK dialog_manager::dialog_proc(
    HWND hdlg,
    UINT msg,
    WPARAM wparam,
    LPARAM lparam
) noexcept {
    auto* state = reinterpret_cast<dialog_state*>(GetWindowLongPtrW(hdlg, GWLP_USERDATA));

    switch (msg) {
    case WM_CREATE: {
        auto* create_struct = reinterpret_cast<CREATESTRUCT*>(lparam);
        auto* init_state = static_cast<dialog_state*>(create_struct->lpCreateParams);

        if (init_state == nullptr) {
            return -1;
        }

        // Allocate permanent state using std::make_unique to satisfy analyzer
        auto new_state_ptr = std::make_unique<dialog_state>();
        auto* new_state = new_state_ptr.release(); // Transfer ownership

        new_state->result = init_state->result;
        new_state->ok_pressed = false;
        new_state->ok_pressed_out = init_state->ok_pressed_out;
        new_state->edit_control = nullptr;
        new_state->label_control = nullptr;
        new_state->ok_button = nullptr;
        new_state->cancel_button = nullptr;
        new_state->bg_brush = CreateSolidBrush(theme_manager::dark_background);
        new_state->control_brush = CreateSolidBrush(theme_manager::dark_control);

        SetWindowLongPtrW(hdlg, GWLP_USERDATA, reinterpret_cast<LONG_PTR>(new_state));

        // Enable dark mode for the dialog
        BOOL dark_mode = TRUE;
        DwmSetWindowAttribute(hdlg, DWMWA_USE_IMMERSIVE_DARK_MODE, &dark_mode, sizeof(dark_mode));

        // Create modern styled label with more width
        new_state->label_control = CreateWindowExW(
            0,
            L"STATIC",
            L"Enter folder path:",
            WS_CHILD | WS_VISIBLE | SS_LEFT,
            DIALOG_PADDING,
            DIALOG_PADDING,
            480,  // Increased from 400 to 480
            LABEL_HEIGHT,
            hdlg,
            reinterpret_cast<HMENU>(static_cast<UINT_PTR>(ID_STATIC_LABEL)),
            nullptr,
            nullptr
        );

        // Create modern styled edit control with more width
        new_state->edit_control = CreateWindowExW(
            WS_EX_CLIENTEDGE,
            L"EDIT",
            L"",
            WS_CHILD | WS_VISIBLE | WS_TABSTOP | ES_AUTOHSCROLL,
            DIALOG_PADDING,
            DIALOG_PADDING + LABEL_HEIGHT + CONTROL_SPACING,
            480,  // Increased from 400 to 480
            EDIT_HEIGHT,
            hdlg,
            reinterpret_cast<HMENU>(static_cast<UINT_PTR>(ID_EDIT_TEXT)),
            nullptr,
            nullptr
        );

        // Set initial value if provided
        if (new_state->result && !new_state->result->empty()) {
            SetWindowTextW(new_state->edit_control, new_state->result->c_str());
            SendMessageW(new_state->edit_control, EM_SETSEL, 0, -1); // Select all text
        }

        // Calculate button positions
        int buttons_y = DIALOG_PADDING + LABEL_HEIGHT + CONTROL_SPACING + EDIT_HEIGHT + CONTROL_SPACING * 2;
        int dialog_width = 520;  // Updated from 440 to match new dialog size
        int buttons_start_x = dialog_width - (2 * BUTTON_WIDTH) - CONTROL_SPACING - DIALOG_PADDING;

        // Create OK button with owner-draw style for custom theming
        new_state->ok_button = CreateWindowExW(
            0,
            L"BUTTON",
            L"OK",
            WS_CHILD | WS_VISIBLE | WS_TABSTOP | BS_OWNERDRAW,
            buttons_start_x,
            buttons_y,
            BUTTON_WIDTH,
            BUTTON_HEIGHT,
            hdlg,
            reinterpret_cast<HMENU>(static_cast<UINT_PTR>(ID_BTN_OK)),
            nullptr,
            nullptr
        );

        // Create Cancel button
        new_state->cancel_button = CreateWindowExW(
            0,
            L"BUTTON",
            L"Cancel",
            WS_CHILD | WS_VISIBLE | WS_TABSTOP | BS_OWNERDRAW,
            buttons_start_x + BUTTON_WIDTH + CONTROL_SPACING,
            buttons_y,
            BUTTON_WIDTH,
            BUTTON_HEIGHT,
            hdlg,
            reinterpret_cast<HMENU>(static_cast<UINT_PTR>(ID_BTN_CANCEL)),
            nullptr,
            nullptr
        );

        // Apply dark theme to controls
        theme_manager::apply_modern_theme(new_state->label_control, L"DarkMode_Explorer");
        theme_manager::apply_modern_theme(new_state->edit_control, L"DarkMode_Explorer");
        theme_manager::apply_modern_theme(new_state->ok_button, L"DarkMode_Explorer");
        theme_manager::apply_modern_theme(new_state->cancel_button, L"DarkMode_Explorer");

        // Set focus to edit control
        SetFocus(new_state->edit_control);
        return 0;
    }

    case WM_COMMAND: {
        if (state == nullptr) {
            break;
        }

        int id = LOWORD(wparam);

        if (id == ID_BTN_OK) {
            std::array<wchar_t, MAX_PATH> buffer{};
            GetWindowTextW(state->edit_control, buffer.data(), MAX_PATH);

            if (state->result != nullptr) {
                *state->result = buffer.data();
            }

            state->ok_pressed = true;

            // Set the output ok_pressed flag
            if (state->ok_pressed_out != nullptr) {
                *state->ok_pressed_out = true;
            }

            DestroyWindow(hdlg);
            return 0;
        }

        if (id == ID_BTN_CANCEL) {
            state->ok_pressed = false;

            // Set the output ok_pressed flag
            if (state->ok_pressed_out != nullptr) {
                *state->ok_pressed_out = false;
            }

            DestroyWindow(hdlg);
            return 0;
        }

        // Handle Enter key in edit control
        if (id == ID_EDIT_TEXT && HIWORD(wparam) == EN_CHANGE) {
            // Could add real-time validation here
        }
        break;
    }

    case WM_DRAWITEM: {
        auto* lpdis = reinterpret_cast<LPDRAWITEMSTRUCT>(lparam);

        if (lpdis->CtlType != ODT_BUTTON || state == nullptr) {
            break;
        }

        HDC hdc = lpdis->hDC;
        RECT rect = lpdis->rcItem;

        bool is_pressed = (lpdis->itemState & ODS_SELECTED) != 0;
        bool is_focused = (lpdis->itemState & ODS_FOCUS) != 0;
        bool is_ok_button = (lpdis->CtlID == ID_BTN_OK);

        // Modern button colors
        COLORREF bg_color = is_ok_button ? RGB(0, 120, 212) : theme_manager::dark_control;
        if (is_pressed) {
            bg_color = is_ok_button ? RGB(0, 90, 180) : theme_manager::dark_background;
        }

        COLORREF border_color = is_focused ? RGB(0, 120, 212) : theme_manager::dark_border;

        // Fill background
        brush_handle brush(CreateSolidBrush(bg_color));
        FillRect(hdc, &rect, brush.get());

        // Draw border
        pen_handle pen(CreatePen(PS_SOLID, is_focused ? 2 : 1, border_color));
        HPEN old_pen = static_cast<HPEN>(SelectObject(hdc, pen.get()));
        HBRUSH old_brush = static_cast<HBRUSH>(SelectObject(hdc, GetStockObject(NULL_BRUSH)));

        Rectangle(hdc, rect.left, rect.top, rect.right, rect.bottom);

        SelectObject(hdc, old_pen);
        SelectObject(hdc, old_brush);

        // Draw text
        SetBkMode(hdc, TRANSPARENT);
        SetTextColor(hdc, RGB(255, 255, 255));

        std::array<wchar_t, 256> text{};
        GetWindowTextW(lpdis->hwndItem, text.data(), static_cast<int>(text.size()));

        DrawTextW(hdc, text.data(), -1, &rect, DT_CENTER | DT_VCENTER | DT_SINGLELINE);

        return TRUE;
    }

    case WM_CTLCOLORSTATIC:
    case WM_CTLCOLOREDIT: {
        if (state == nullptr) {
            break;
        }

        HDC hdc = reinterpret_cast<HDC>(wparam);
        SetBkColor(hdc, theme_manager::dark_control);
        SetTextColor(hdc, theme_manager::dark_text);

        return reinterpret_cast<LRESULT>(state->control_brush);
    }

    case WM_ERASEBKGND: {
        if (state == nullptr) {
            break;
        }

        HDC hdc = reinterpret_cast<HDC>(wparam);
        RECT rect;
        GetClientRect(hdlg, &rect);
        FillRect(hdc, &rect, state->bg_brush);
        return 1;
    }

    case WM_DESTROY: {
        if (state != nullptr) {
            if (state->bg_brush) {
                DeleteObject(state->bg_brush);
            }
            if (state->control_brush) {
                DeleteObject(state->control_brush);
            }
            delete state;
            SetWindowLongPtrW(hdlg, GWLP_USERDATA, 0);
        }
        return 0;
    }

    case WM_CLOSE:
        if (state != nullptr) {
            state->ok_pressed = false;

            // Set the output ok_pressed flag
            if (state->ok_pressed_out != nullptr) {
                *state->ok_pressed_out = false;
            }
        }
        DestroyWindow(hdlg);
        return 0;

    default:
        break;
    }

    return DefWindowProcW(hdlg, msg, wparam, lparam);
}

} // namespace windows_paths_util
