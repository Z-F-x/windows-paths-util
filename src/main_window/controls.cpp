#include "main_window.h"
#include "dialog_manager.h"
#include "list_view_manager.h"
#include "theme_manager.h"
#include <commctrl.h>
#include <windows.h>

namespace windows_paths_util {

// Control IDs
constexpr int ID_LISTVIEW = 1001;
constexpr int ID_BTN_OPEN = 1002;
constexpr int ID_BTN_COPY = 1003;
constexpr int ID_BTN_ADD = 1004;
constexpr int ID_BTN_EDIT = 1005;
constexpr int ID_BTN_DELETE = 1006;

void main_window::create_controls() {
    // Create dialog manager
    dialog_ = std::make_unique<dialog_manager>(instance_);

    // Create ListView - use string literal for class name
    HWND list_hwnd = CreateWindowExW(
        WS_EX_CLIENTEDGE,
        L"SysListView32",
        L"",
        WS_CHILD | WS_VISIBLE | LVS_REPORT | LVS_SINGLESEL,
        10, 10, 660, 420,
        hwnd_,
        reinterpret_cast<HMENU>(static_cast<UINT_PTR>(ID_LISTVIEW)),
        instance_,
        nullptr
    );

    if (list_hwnd == nullptr) {
        DWORD error = GetLastError();
        wchar_t msg[256];
        wsprintfW(msg, L"Failed to create ListView! Error: %lu", error);
        MessageBoxW(hwnd_, msg, L"Error", MB_OK | MB_ICONERROR);
        return;
    }

    list_view_ = std::make_unique<list_view_manager>(list_hwnd);
    list_view_->initialize_columns(L"Folder Path", 640);
    list_view_->apply_dark_theme();

    // Create buttons
    btn_open_ = CreateWindowW(
        L"BUTTON", L"Open Selected",
        WS_CHILD | WS_VISIBLE | BS_OWNERDRAW,
        10, 450, 160, 40,
        hwnd_, reinterpret_cast<HMENU>(static_cast<UINT_PTR>(ID_BTN_OPEN)),
        instance_, nullptr
    );

    btn_copy_ = CreateWindowW(
        L"BUTTON", L"Copy Selected",
        WS_CHILD | WS_VISIBLE | BS_OWNERDRAW,
        180, 450, 160, 40,
        hwnd_, reinterpret_cast<HMENU>(static_cast<UINT_PTR>(ID_BTN_COPY)),
        instance_, nullptr
    );

    btn_add_ = CreateWindowW(
        L"BUTTON", L"Add",
        WS_CHILD | WS_VISIBLE | BS_OWNERDRAW,
        350, 450, 100, 40,
        hwnd_, reinterpret_cast<HMENU>(static_cast<UINT_PTR>(ID_BTN_ADD)),
        instance_, nullptr
    );

    btn_edit_ = CreateWindowW(
        L"BUTTON", L"Edit",
        WS_CHILD | WS_VISIBLE | BS_OWNERDRAW,
        460, 450, 100, 40,
        hwnd_, reinterpret_cast<HMENU>(static_cast<UINT_PTR>(ID_BTN_EDIT)),
        instance_, nullptr
    );

    btn_delete_ = CreateWindowW(
        L"BUTTON", L"Delete",
        WS_CHILD | WS_VISIBLE | BS_OWNERDRAW,
        570, 450, 100, 40,
        hwnd_, reinterpret_cast<HMENU>(static_cast<UINT_PTR>(ID_BTN_DELETE)),
        instance_, nullptr
    );

    // Apply themes to buttons
    theme_manager::apply_modern_theme(btn_open_, L"DarkMode_Explorer");
    theme_manager::apply_modern_theme(btn_copy_, L"DarkMode_Explorer");
    theme_manager::apply_modern_theme(btn_add_, L"DarkMode_Explorer");
    theme_manager::apply_modern_theme(btn_edit_, L"DarkMode_Explorer");
    theme_manager::apply_modern_theme(btn_delete_, L"DarkMode_Explorer");
}

} // namespace windows_paths_util
