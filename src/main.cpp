#include "main_window.h"
#include <windows.h>

// Enable Common Controls v6 via linker pragma
#pragma comment(linker,"\"/manifestdependency:type='win32' name='Microsoft.Windows.Common-Controls' version='6.0.0.0' processorArchitecture='*' publicKeyToken='6595b64144ccf1df' language='*'\"")

int WINAPI wWinMain(
    _In_ HINSTANCE hInstance,
    _In_opt_ HINSTANCE hPrevInstance,
    _In_ PWSTR pCmdLine,
    _In_ int nCmdShow
) {
    (void)hPrevInstance;
    (void)pCmdLine;

    try {
        windows_paths_util::main_window window(hInstance);

        if (!window.create(nCmdShow)) {
            return 1;
        }

        return window.run_message_loop();
    }
    catch (const std::exception& e) {
        MessageBoxA(nullptr, e.what(), "Error", MB_OK | MB_ICONERROR);
        return 1;
    }
    catch (...) {
        MessageBoxW(nullptr, L"Unknown error occurred", L"Error", MB_OK | MB_ICONERROR);
        return 1;
    }
}
