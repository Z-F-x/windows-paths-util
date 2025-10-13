#include "main_window.h"
#include "theme_manager.h"
#include <windows.h>
#include <commctrl.h>

namespace windows_paths_util {

// Control IDs (must match controls.cpp)
constexpr int ID_LISTVIEW = 1001;

LRESULT CALLBACK main_window::window_proc(
    HWND hwnd,
    UINT msg,
    WPARAM wparam,
    LPARAM lparam
) noexcept {
    main_window* window = nullptr;

    if (msg == WM_CREATE) {
        auto* create_struct = reinterpret_cast<CREATESTRUCT*>(lparam);
        window = static_cast<main_window*>(create_struct->lpCreateParams);
        SetWindowLongPtrW(hwnd, GWLP_USERDATA, reinterpret_cast<LONG_PTR>(window));
    } else {
        window = reinterpret_cast<main_window*>(GetWindowLongPtrW(hwnd, GWLP_USERDATA));
    }

    if (window != nullptr) {
        return window->handle_message(hwnd, msg, wparam, lparam);
    }

    return DefWindowProcW(hwnd, msg, wparam, lparam);
}

LRESULT main_window::handle_message(
    HWND hwnd,
    UINT msg,
    WPARAM wparam,
    LPARAM lparam
) noexcept {
    switch (msg) {
    case WM_CREATE:
        hwnd_ = hwnd;
        create_controls();
        initialize_paths();
        theme_manager::enable_mica_effect(hwnd);
        return 0;

    case WM_COMMAND:
        handle_command(wparam);
        return 0;

    case WM_SIZE:
        handle_size(lparam);
        return 0;

    case WM_NOTIFY: {
        auto* hdr = reinterpret_cast<LPNMHDR>(lparam);

        // Check if this is from the header control
        wchar_t class_name[256] = {};
        GetClassNameW(hdr->hwndFrom, class_name, 256);
        bool is_header = (wcscmp(class_name, WC_HEADERW) == 0);

        // Handle Header custom draw FIRST (dark theme: #2d2d2d background, white text)
        if (is_header && hdr->code == NM_CUSTOMDRAW) {
            auto* pnmhcd = reinterpret_cast<LPNMCUSTOMDRAW>(lparam);
            if (pnmhcd->dwDrawStage == CDDS_PREPAINT) {
                return CDRF_NOTIFYITEMDRAW;
            } else if (pnmhcd->dwDrawStage == CDDS_ITEMPREPAINT) {
                // Dark theme background: RGB(45, 45, 45) = #2d2d2d
                HBRUSH brush = CreateSolidBrush(RGB(45, 45, 45));
                FillRect(pnmhcd->hdc, &pnmhcd->rc, brush);
                DeleteObject(brush);

                // White text color
                SetTextColor(pnmhcd->hdc, RGB(255, 255, 255));
                SetBkMode(pnmhcd->hdc, TRANSPARENT);

                // Get header text
                wchar_t buffer[256] = {};
                HDITEMW hdi{};
                hdi.mask = HDI_TEXT;
                hdi.pszText = buffer;
                hdi.cchTextMax = 256;
                SendMessageW(pnmhcd->hdr.hwndFrom, HDM_GETITEMW, pnmhcd->dwItemSpec,
                            reinterpret_cast<LPARAM>(&hdi));

                // Draw text with padding
                RECT text_rect = pnmhcd->rc;
                text_rect.left += 10;
                DrawTextW(pnmhcd->hdc, buffer, -1, &text_rect,
                         DT_LEFT | DT_VCENTER | DT_SINGLELINE | DT_END_ELLIPSIS);

                return CDRF_SKIPDEFAULT;
            }
        }

        // Handle ListView custom draw
        if (hdr->idFrom == ID_LISTVIEW && hdr->code == NM_CUSTOMDRAW) {
            auto* pnmcd = reinterpret_cast<LPNMLVCUSTOMDRAW>(lparam);
            if (pnmcd->nmcd.dwDrawStage == CDDS_PREPAINT) {
                return CDRF_NOTIFYITEMDRAW;
            } else if (pnmcd->nmcd.dwDrawStage == CDDS_ITEMPREPAINT) {
                pnmcd->clrText = theme_manager::dark_text;
                pnmcd->clrTextBk = theme_manager::dark_background;
                return CDRF_NEWFONT;
            }
        }

        handle_notify(lparam);
        return 0;
    }

    case WM_DRAWITEM:
        handle_draw_item(lparam);
        return TRUE;

    case WM_CTLCOLORSTATIC:
    case WM_CTLCOLORBTN:
        SetBkColor(reinterpret_cast<HDC>(wparam), theme_manager::dark_background);
        SetTextColor(reinterpret_cast<HDC>(wparam), theme_manager::dark_text);
        return reinterpret_cast<LRESULT>(GetStockObject(BLACK_BRUSH));

    case WM_PAINT:
        handle_paint();
        return 0;

    case WM_THEMECHANGED:
        theme_manager::enable_mica_effect(hwnd);
        InvalidateRect(hwnd, nullptr, TRUE);
        return 0;

    case WM_DESTROY:
        PostQuitMessage(0);
        return 0;

    default:
        return DefWindowProcW(hwnd, msg, wparam, lparam);
    }
}

void main_window::handle_size(LPARAM lparam) {
    int width = LOWORD(lparam);
    int height = HIWORD(lparam);

    if (list_view_) {
        MoveWindow(list_view_->get_handle(), 10, 10, width - 20, height - 70, TRUE);
    }

    MoveWindow(btn_open_, 10, height - 50, 160, 40, TRUE);
    MoveWindow(btn_copy_, 180, height - 50, 160, 40, TRUE);
    MoveWindow(btn_add_, 350, height - 50, 100, 40, TRUE);
    MoveWindow(btn_edit_, 460, height - 50, 100, 40, TRUE);
    MoveWindow(btn_delete_, 570, height - 50, 100, 40, TRUE);
}

void main_window::handle_notify(LPARAM lparam) {
    auto* hdr = reinterpret_cast<LPNMHDR>(lparam);

    if (hdr->idFrom != ID_LISTVIEW) {
        return;
    }

    if (hdr->code == LVN_ITEMACTIVATE) {
        open_selected_path();
    } else if (hdr->code == NM_RCLICK) {
        copy_selected_path();
    }
}

} // namespace windows_paths_util
