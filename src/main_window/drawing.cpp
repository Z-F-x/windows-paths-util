#include "main_window.h"
#include "theme_manager.h"
#include "windows_wrappers.h"
#include <windows.h>
#include <array>

namespace windows_paths_util {

void main_window::handle_draw_item(LPARAM lparam) {
    auto* lpdis = reinterpret_cast<LPDRAWITEMSTRUCT>(lparam);

    if (lpdis->CtlType != ODT_BUTTON) {
        return;
    }

    HDC hdc = lpdis->hDC;
    RECT rect = lpdis->rcItem;

    bool is_pressed = (lpdis->itemState & ODS_SELECTED) != 0;
    bool is_focused = (lpdis->itemState & ODS_FOCUS) != 0;

    COLORREF bg_color = is_pressed ? theme_manager::dark_background : theme_manager::dark_control;
    COLORREF border_color = is_focused ? theme_manager::dark_focused_border : theme_manager::dark_border;

    brush_handle brush(CreateSolidBrush(bg_color));
    FillRect(hdc, &rect, brush.get());

    pen_handle pen(CreatePen(PS_SOLID, 1, border_color));
    HPEN old_pen = static_cast<HPEN>(SelectObject(hdc, pen.get()));
    HBRUSH old_brush = static_cast<HBRUSH>(SelectObject(hdc, GetStockObject(NULL_BRUSH)));

    Rectangle(hdc, rect.left, rect.top, rect.right, rect.bottom);

    SelectObject(hdc, old_pen);
    SelectObject(hdc, old_brush);

    SetBkMode(hdc, TRANSPARENT);
    SetTextColor(hdc, theme_manager::dark_text);

    std::array<wchar_t, 256> text{};
    GetWindowTextW(lpdis->hwndItem, text.data(), static_cast<int>(text.size()));

    DrawTextW(hdc, text.data(), -1, &rect, DT_CENTER | DT_VCENTER | DT_SINGLELINE);
}

void main_window::handle_paint() {
    PAINTSTRUCT ps{};
    HDC hdc = BeginPaint(hwnd_, &ps);

    if (list_view_) {
        RECT list_rect{};
        GetWindowRect(list_view_->get_handle(), &list_rect);
        MapWindowPoints(HWND_DESKTOP, hwnd_, reinterpret_cast<LPPOINT>(&list_rect), 2);
        InflateRect(&list_rect, 1, 1);

        pen_handle pen(CreatePen(PS_SOLID, 1, theme_manager::dark_border));
        HPEN old_pen = static_cast<HPEN>(SelectObject(hdc, pen.get()));
        HBRUSH old_brush = static_cast<HBRUSH>(SelectObject(hdc, GetStockObject(NULL_BRUSH)));

        Rectangle(hdc, list_rect.left, list_rect.top, list_rect.right, list_rect.bottom);

        SelectObject(hdc, old_pen);
        SelectObject(hdc, old_brush);
    }

    EndPaint(hwnd_, &ps);
}

} // namespace windows_paths_util
