#include "list_view_manager.h"
#include "theme_manager.h"
#include "windows_wrappers.h"
#include <shellapi.h>
#include <uxtheme.h>

#pragma comment(lib, "shell32.lib")

namespace windows_paths_util {

list_view_manager::list_view_manager(HWND hwnd) noexcept
    : hwnd_(hwnd) {
    setup_image_list();
}

void list_view_manager::setup_image_list() noexcept {
    if (hwnd_ == nullptr) {
        return;
    }

    image_list_ = ImageList_Create(16, 16, ILC_COLOR32 | ILC_MASK, 1, 1);
    if (image_list_ != nullptr) {
        ListView_SetImageList(hwnd_, image_list_, LVSIL_SMALL);
    }
}

HWND list_view_manager::get_header() const noexcept {
    return ListView_GetHeader(hwnd_);
}

void list_view_manager::initialize_columns(
    const wchar_t* column_title,
    int column_width
) noexcept {
    if (hwnd_ == nullptr) {
        return;
    }

    LVCOLUMNW col{};
    col.mask = LVCF_TEXT | LVCF_WIDTH;
    col.cx = column_width;
    col.pszText = const_cast<LPWSTR>(column_title);

    ListView_InsertColumn(hwnd_, 0, &col);

    // Set extended styles
    DWORD styles = LVS_EX_FULLROWSELECT | LVS_EX_DOUBLEBUFFER;
    ListView_SetExtendedListViewStyle(hwnd_, styles);
}

LRESULT CALLBACK list_view_manager::header_subclass_proc(
    HWND hwnd,
    UINT msg,
    WPARAM wparam,
    LPARAM lparam,
    UINT_PTR uid,
    DWORD_PTR /*ref_data*/
) noexcept {
    (void)wparam;  // Unused in this implementation
    (void)lparam;  // Unused in this implementation

    switch (msg) {
    case WM_PAINT: {
        PAINTSTRUCT ps{};
        HDC hdc = BeginPaint(hwnd, &ps);

        // Fill background with dark color
        RECT rc{};
        GetClientRect(hwnd, &rc);
        HBRUSH brush = CreateSolidBrush(RGB(45, 45, 45));
        FillRect(hdc, &rc, brush);
        DeleteObject(brush);

        // Get header item count
        int item_count = Header_GetItemCount(hwnd);

        // Draw each header item
        for (int i = 0; i < item_count; ++i) {
            RECT item_rc{};
            Header_GetItemRect(hwnd, i, &item_rc);

            // Get item text
            wchar_t buffer[256] = {};
            HDITEMW hdi{};
            hdi.mask = HDI_TEXT;
            hdi.pszText = buffer;
            hdi.cchTextMax = 256;
            SendMessageW(hwnd, HDM_GETITEMW, i, reinterpret_cast<LPARAM>(&hdi));

            // Draw text
            SetBkMode(hdc, TRANSPARENT);
            SetTextColor(hdc, RGB(255, 255, 255));
            item_rc.left += 10;
            DrawTextW(hdc, buffer, -1, &item_rc, DT_LEFT | DT_VCENTER | DT_SINGLELINE);
        }

        EndPaint(hwnd, &ps);
        return 0;
    }
    case WM_ERASEBKGND:
        return TRUE;  // We handle background in WM_PAINT
    case WM_NCDESTROY:
        RemoveWindowSubclass(hwnd, header_subclass_proc, uid);
        break;
    default:
        break;
    }

    return DefSubclassProc(hwnd, msg, wparam, lparam);
}

void list_view_manager::subclass_header() noexcept {
    HWND header = get_header();
    if (header != nullptr) {
        SetWindowSubclass(header, header_subclass_proc, 0, 0);
    }
}

void list_view_manager::apply_dark_theme() noexcept {
    if (hwnd_ == nullptr) {
        return;
    }

    // Apply modern theme
    theme_manager::apply_modern_theme(hwnd_, L"Explorer");

    // Set dark colors
    ListView_SetBkColor(hwnd_, theme_manager::dark_background);
    ListView_SetTextBkColor(hwnd_, theme_manager::dark_background);
    ListView_SetTextColor(hwnd_, theme_manager::dark_text);

    // Subclass the header to handle custom painting
    subclass_header();

    InvalidateRect(hwnd_, nullptr, TRUE);
}

void list_view_manager::clear_items() noexcept {
    if (hwnd_ != nullptr) {
        ListView_DeleteAllItems(hwnd_);
    }
}

void list_view_manager::add_item(const std::wstring& path, int index) noexcept {
    if (hwnd_ == nullptr) {
        return;
    }

    // Get file icon
    SHFILEINFOW shfi{};
    SHGetFileInfoW(
        path.c_str(),
        0,
        &shfi,
        sizeof(shfi),
        SHGFI_ICON | SHGFI_SMALLICON
    );

    int image_index = -1;
    if (shfi.hIcon != nullptr) {
        if (image_list_ != nullptr) {
            image_index = ImageList_AddIcon(image_list_, shfi.hIcon);
        }
        DestroyIcon(shfi.hIcon);
    }

    // Insert item
    LVITEMW item{};
    item.mask = LVIF_TEXT | LVIF_IMAGE;
    item.iItem = index;
    item.iImage = image_index;
    item.pszText = const_cast<LPWSTR>(path.c_str());

    ListView_InsertItem(hwnd_, &item);
}

void list_view_manager::update_items(const std::vector<std::wstring>& paths) noexcept {
    clear_items();

    for (size_t i = 0; i < paths.size(); ++i) {
        add_item(paths[i], static_cast<int>(i));
    }

    // Force visual refresh
    if (hwnd_ != nullptr) {
        InvalidateRect(hwnd_, nullptr, TRUE);
        UpdateWindow(hwnd_);
    }
}

std::optional<int> list_view_manager::get_selected_item() const noexcept {
    if (hwnd_ == nullptr) {
        return std::nullopt;
    }

    int selected = ListView_GetNextItem(hwnd_, -1, LVNI_SELECTED);
    if (selected >= 0) {
        return selected;
    }

    return std::nullopt;
}

int list_view_manager::get_item_count() const noexcept {
    if (hwnd_ == nullptr) {
        return 0;
    }

    return ListView_GetItemCount(hwnd_);
}

} // namespace windows_paths_util
