#include "main_window.h"
#include <commctrl.h>
#include <windows.h>

namespace windows_paths_util {

bool initialize_common_controls_once() {
    static bool initialized = false;
    if (!initialized) {
        // Critical: Load comctl32.dll explicitly to ensure v6 is loaded
        HMODULE hComCtl = LoadLibraryW(L"comctl32.dll");
        if (!hComCtl) {
            MessageBoxW(nullptr, L"Failed to load comctl32.dll!", L"Fatal Error", MB_OK | MB_ICONERROR);
            return false;
        }

        // Initialize with all classes
        INITCOMMONCONTROLSEX icex{};
        icex.dwSize = sizeof(INITCOMMONCONTROLSEX);
        icex.dwICC = ICC_WIN95_CLASSES | ICC_LISTVIEW_CLASSES | ICC_BAR_CLASSES | ICC_STANDARD_CLASSES;

        if (!InitCommonControlsEx(&icex)) {
            DWORD error = GetLastError();

            // Fallback: Try deprecated InitCommonControls
            InitCommonControls();

            // Try again with just ListView
            icex.dwICC = ICC_LISTVIEW_CLASSES;
            if (!InitCommonControlsEx(&icex)) {
                error = GetLastError();
                wchar_t msg[512];
                wsprintfW(msg, L"InitCommonControlsEx failed! Error: %lu\nTrying to continue...", error);
                MessageBoxW(nullptr, msg, L"Warning", MB_OK | MB_ICONWARNING);
            }
        }

        // Verify the class is registered
        WNDCLASSW test_wc{};
        if (!GetClassInfoW(nullptr, L"SysListView32", &test_wc)) {
            // Last resort: Try to register it manually by creating and destroying a window
            HWND temp_parent = CreateWindowExW(0, L"STATIC", L"", WS_POPUP, 0, 0, 1, 1, nullptr, nullptr, GetModuleHandleW(nullptr), nullptr);
            if (temp_parent) {
                HWND temp_list = CreateWindowExW(0, L"SysListView32", L"", WS_CHILD, 0, 0, 1, 1, temp_parent, nullptr, GetModuleHandleW(nullptr), nullptr);
                if (temp_list) {
                    DestroyWindow(temp_list);
                }
                DestroyWindow(temp_parent);
            }
        }

        initialized = true;
    }
    return true;
}

} // namespace windows_paths_util
