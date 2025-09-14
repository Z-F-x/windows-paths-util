// Compile with
// g++ FolderWindow.cpp -o FolderWindow.exe -municode -mwindows -lcomctl32 -lshell32 -luser32 -lgdi32 -ladvapi32 -ldwmapi -luxtheme -static-libgcc -static-libstdc++

#define WIN32_LEAN_AND_MEAN
#include <windows.h> // MUST be first
#include <commctrl.h>
#include <lmcons.h> // For UNLEN and GetUserNameW
#include <memory>
#include <shellapi.h>
#include <shlobj.h>
#include <string>
#include <vector>
#include <windowsx.h> // For GET_X_LPARAM and GET_Y_LPARAM
#include <dwmapi.h> // For Mica material
#include <uxtheme.h> // For modern theming

#pragma comment(lib, "comctl32.lib")
#pragma comment(lib, "shell32.lib")
#pragma comment(lib, "user32.lib")
#pragma comment(lib, "gdi32.lib")
#pragma comment(lib, "advapi32.lib")
#pragma comment(lib, "dwmapi.lib")
#pragma comment(lib, "uxtheme.lib")

HINSTANCE hInst;
HWND hListView;
std::vector<std::wstring> g_paths;
HWND hOpenButton;
HWND hCopyButton;
HWND hMainWnd;
HWND hHeader;
WNDPROC g_oldHeaderProc;

std::wstring GetCurrentUsername() {
  wchar_t username[UNLEN + 1];
  DWORD size = UNLEN + 1;
  GetUserNameW(username, &size);
  return username;
}

std::wstring ExpandEnvVars(const std::wstring &path) {
  wchar_t buffer[MAX_PATH];
  ExpandEnvironmentStringsW(path.c_str(), buffer, MAX_PATH);
  return std::wstring(buffer);
}

void AddListViewItem(const std::wstring &path, int index) {
  SHFILEINFOW shfi = {0};
  SHGetFileInfoW(path.c_str(), 0, &shfi, sizeof(shfi),
                 SHGFI_ICON | SHGFI_SMALLICON);

  if (shfi.hIcon) {
    ListView_SetImageList(
        hListView, ImageList_Create(16, 16, ILC_COLOR32 | ILC_MASK, 1, 1),
        LVSIL_SMALL);
    HIMAGELIST imgList = ListView_GetImageList(hListView, LVSIL_SMALL);
    int imageIndex = ImageList_AddIcon(imgList, shfi.hIcon);
    DestroyIcon(shfi.hIcon);

    LVITEMW item = {0};
    item.mask = LVIF_TEXT | LVIF_IMAGE;
    item.iItem = index;
    item.iImage = imageIndex;
    item.pszText = const_cast<LPWSTR>(path.c_str());

    ListView_InsertItem(hListView, &item);
  }
}

bool IsDarkThemeEnabled() {
  HKEY hKey;
  if (RegOpenKeyExW(HKEY_CURRENT_USER, L"Software\\Microsoft\\Windows\\CurrentVersion\\Themes\\Personalize", 0, KEY_READ, &hKey) == ERROR_SUCCESS) {
    DWORD value = 1; // Default to light theme
    DWORD size = sizeof(DWORD);
    if (RegQueryValueExW(hKey, L"AppsUseLightTheme", nullptr, nullptr, (LPBYTE)&value, &size) == ERROR_SUCCESS) {
      RegCloseKey(hKey);
      return value == 0; // 0 = dark theme, 1 = light theme
    }
    RegCloseKey(hKey);
  }
  return false; // Default to light theme if we can't detect
}

LRESULT CALLBACK HeaderSubclassProc(HWND hWnd, UINT message, WPARAM wParam, LPARAM lParam) {
  switch (message) {
  case WM_PAINT: {
    PAINTSTRUCT ps;
    HDC hdc = BeginPaint(hWnd, &ps);

    // Fill header background with dark color
    RECT rect;
    GetClientRect(hWnd, &rect);
    HBRUSH hBrush = CreateSolidBrush(RGB(0x2D, 0x2D, 0x2D));
    FillRect(hdc, &rect, hBrush);
    DeleteObject(hBrush);

    // Draw header text in white
    SetBkMode(hdc, TRANSPARENT);
    SetTextColor(hdc, RGB(255, 255, 255));

    // Get header text
    wchar_t text[256];
    GetWindowTextW(hWnd, text, 256);
    if (wcslen(text) == 0) {
      wcscpy_s(text, L"📁 Folder Path");
    }

    // Draw text
    DrawTextW(hdc, text, -1, &rect, DT_CENTER | DT_VCENTER | DT_SINGLELINE);

    EndPaint(hWnd, &ps);
    return 0;
  }
  }

  return CallWindowProc(g_oldHeaderProc, hWnd, message, wParam, lParam);
}

void EnableMica(HWND hWnd) {
  // Enable Mica material for Windows 11
  DWORD value = 1; // DWMSBT_MAINWINDOW
  DwmSetWindowAttribute(hWnd, DWMWA_SYSTEMBACKDROP_TYPE, &value, sizeof(value));

  // Enable modern title bar with rounded corners
  DWORD value2 = 1;
  DwmSetWindowAttribute(hWnd, DWMWA_WINDOW_CORNER_PREFERENCE, &value2, sizeof(value2));

  // Try multiple dark mode approaches
  BOOL isDark = TRUE; // Force dark mode
  DwmSetWindowAttribute(hWnd, DWMWA_USE_IMMERSIVE_DARK_MODE, &isDark, sizeof(isDark));

  // Also try the newer Windows 11 dark mode attribute
  DWORD darkMode = 1; // Force dark mode
  DwmSetWindowAttribute(hWnd, 20, &darkMode, sizeof(darkMode)); // DWMWA_USE_IMMERSIVE_DARK_MODE_OLD

  // Create a custom dark gray brush (#1A1A1A)
  HBRUSH hDarkBrush = CreateSolidBrush(RGB(0x1A, 0x1A, 0x1A));
  SetClassLongPtr(hWnd, GCLP_HBRBACKGROUND, (LONG_PTR)hDarkBrush);
}

void OpenInExplorer(const std::wstring &path) {
  ShellExecuteW(nullptr, L"open", path.c_str(), nullptr, nullptr, SW_SHOW);
}

void CopyToClipboard(const std::wstring &text) {
  if (OpenClipboard(nullptr)) {
    EmptyClipboard();
    size_t size = (text.size() + 1) * sizeof(wchar_t);
    HGLOBAL hGlob = GlobalAlloc(GMEM_MOVEABLE, size);
    if (hGlob) {
      memcpy(GlobalLock(hGlob), text.c_str(), size);
      GlobalUnlock(hGlob);
      SetClipboardData(CF_UNICODETEXT, hGlob);
    }
    CloseClipboard();
  }
}

LRESULT CALLBACK WndProc(HWND hWnd, UINT message, WPARAM wParam,
                         LPARAM lParam) {
  switch (message) {
      case WM_CREATE: {
    InitCommonControls();

    // Enable modern theming
    SetWindowTheme(hWnd, L"Explorer", nullptr);

    hListView = CreateWindowW(
        WC_LISTVIEWW, L"", WS_CHILD | WS_VISIBLE | LVS_REPORT | LVS_SINGLESEL,
        10, 10, 620, 380, hWnd, (HMENU)1001, hInst, nullptr);

    // Enable modern ListView theming
    SetWindowTheme(hListView, L"Explorer", nullptr);
    ListView_SetExtendedListViewStyle(hListView, LVS_EX_FULLROWSELECT | LVS_EX_GRIDLINES | LVS_EX_DOUBLEBUFFER);

    // Enable custom drawing for dark theme - remove grid lines for cleaner look
    ListView_SetExtendedListViewStyle(hListView, ListView_GetExtendedListViewStyle(hListView) | LVS_EX_FULLROWSELECT | LVS_EX_DOUBLEBUFFER);



    // Set ListView background color to dark
    ListView_SetBkColor(hListView, RGB(0x1A, 0x1A, 0x1A));
    ListView_SetTextBkColor(hListView, RGB(0x1A, 0x1A, 0x1A));
    ListView_SetTextColor(hListView, RGB(255, 255, 255));

        // Get the header and apply dark theme
    hHeader = ListView_GetHeader(hListView);
    if (hHeader) {
      SetWindowTheme(hHeader, L"DarkMode_Explorer", nullptr);
      SendMessage(hHeader, WM_THEMECHANGED, 0, 0);



      // Subclass the header for custom drawing
      g_oldHeaderProc = (WNDPROC)SetWindowLongPtr(hHeader, GWLP_WNDPROC, (LONG_PTR)HeaderSubclassProc);
    }

    LVCOLUMNW col = {0};
    col.mask = LVCF_TEXT | LVCF_WIDTH;
    col.cx = 600;
    col.pszText = const_cast<LPWSTR>(L"📁 Folder Path");
    ListView_InsertColumn(hListView, 0, &col);

    std::wstring username = GetCurrentUsername();
    g_paths = {
        ExpandEnvVars(
            L"%APPDATA%\\Microsoft\\Windows\\Start Menu\\Programs\\Startup"),
        L"C:\\Users\\" + username + L"\\AppData\\",
        L"C:\\Users\\" + username + L"\\AppData\\Local",
        L"C:\\Users\\Workstation\\AppData\\Local\\nvim",
        L"C:\\Users\\" + username + L"\\Documents\\WindowsPowerShell\\"};

    for (int i = 0; i < g_paths.size(); ++i) {
      AddListViewItem(g_paths[i], i);
    }

            // Create modern styled buttons with better spacing - use owner-drawn for better control
    hOpenButton = CreateWindowW(L"BUTTON", L"🔓 Open Selected",
                               WS_CHILD | WS_VISIBLE | BS_OWNERDRAW,
                               10, 400, 160, 40, hWnd, (HMENU)1002, hInst, nullptr);

    hCopyButton = CreateWindowW(L"BUTTON", L"📋 Copy Selected",
                               WS_CHILD | WS_VISIBLE | BS_OWNERDRAW,
                               180, 400, 160, 40, hWnd, (HMENU)1003, hInst, nullptr);

    // Apply dark theme to buttons - try multiple approaches
    SetWindowTheme(hOpenButton, L"DarkMode_Explorer", nullptr);
    SetWindowTheme(hCopyButton, L"DarkMode_Explorer", nullptr);

    // Force button colors
    SendMessage(hOpenButton, WM_THEMECHANGED, 0, 0);
    SendMessage(hCopyButton, WM_THEMECHANGED, 0, 0);

    // Force repaint of all controls
    InvalidateRect(hOpenButton, nullptr, TRUE);
    InvalidateRect(hCopyButton, nullptr, TRUE);
    InvalidateRect(hListView, nullptr, TRUE);
    if (hHeader) {
      InvalidateRect(hHeader, nullptr, TRUE);
    }

        // Enable Mica material and force dark mode
    EnableMica(hWnd);

    // Force a repaint to apply dark theme
    InvalidateRect(hWnd, nullptr, TRUE);
    UpdateWindow(hWnd);

    // Apply dark theme to all controls
    SetWindowTheme(hListView, L"DarkMode_Explorer", nullptr);
    SetWindowTheme(hOpenButton, L"DarkMode_Explorer", nullptr);
    SetWindowTheme(hCopyButton, L"DarkMode_Explorer", nullptr);

    // Force another repaint
    InvalidateRect(hWnd, nullptr, TRUE);
    UpdateWindow(hWnd);
    break;
  }

  case WM_COMMAND: {
    if (LOWORD(wParam) == 1002) {
      // Open button
      int index = ListView_GetNextItem(hListView, -1, LVNI_SELECTED);
      if (index >= 0 && index < g_paths.size()) {
        OpenInExplorer(g_paths[index]);
      } else {
        MessageBoxW(hWnd, L"Please select a folder first!", L"Warning", MB_OK | MB_ICONWARNING);
      }
    }
    else if (LOWORD(wParam) == 1003) {
      // Copy button
      int index = ListView_GetNextItem(hListView, -1, LVNI_SELECTED);
      if (index >= 0 && index < g_paths.size()) {
        CopyToClipboard(g_paths[index]);
        MessageBoxW(hWnd, L"Path copied to clipboard!", L"Success", MB_OK | MB_ICONINFORMATION);
      } else {
        MessageBoxW(hWnd, L"Please select a folder first!", L"Warning", MB_OK | MB_ICONWARNING);
      }
    }
    break;
  }



  case WM_SIZE:
    MoveWindow(hListView, 10, 10, LOWORD(lParam) - 20, HIWORD(lParam) - 70, TRUE);
    MoveWindow(hOpenButton, 10, HIWORD(lParam) - 50, 160, 40, TRUE);
    MoveWindow(hCopyButton, 180, HIWORD(lParam) - 50, 160, 40, TRUE);
    break;

  case WM_ERASEBKGND: {
    HDC hdc = (HDC)wParam;
    RECT rect;
    GetClientRect(hWnd, &rect);

    // Fill the background with dark gray
    HBRUSH hBrush = CreateSolidBrush(RGB(0x1A, 0x1A, 0x1A));
    FillRect(hdc, &rect, hBrush);
    DeleteObject(hBrush);
    return TRUE;
  }

  case WM_THEMECHANGED:
    // Refresh theme when system theme changes
    EnableMica(hWnd);
    InvalidateRect(hWnd, nullptr, TRUE);
    break;

        case WM_NOTIFY: {
    LPNMHDR hdr = (LPNMHDR)lParam;
    if (hdr->idFrom == (UINT_PTR)1001) {
      if (hdr->code == NM_CUSTOMDRAW) {
        LPNMLVCUSTOMDRAW pnmcd = (LPNMLVCUSTOMDRAW)lParam;

        switch (pnmcd->nmcd.dwDrawStage) {
        case CDDS_PREPAINT:
          // Set the ListView background to dark
          SetBkColor(pnmcd->nmcd.hdc, RGB(0x1A, 0x1A, 0x1A));
          return CDRF_NOTIFYITEMDRAW;

        case CDDS_ITEMPREPAINT:
          // Set dark background for list items
          pnmcd->clrText = RGB(255, 255, 255); // White text
          pnmcd->clrTextBk = RGB(0x1A, 0x1A, 0x1A); // Dark gray background
          return CDRF_NEWFONT;


        }
      }
      else if (hdr->code == LVN_ITEMACTIVATE) {
        LPNMLISTVIEW pnmv = (LPNMLISTVIEW)lParam;
        if (pnmv->iItem >= 0 && pnmv->iItem < g_paths.size()) {
          OpenInExplorer(g_paths[pnmv->iItem]);
        }
      }
      else if (hdr->code == NM_RCLICK) {
        LPNMLISTVIEW pnmv = (LPNMLISTVIEW)lParam;
        if (pnmv->iItem >= 0 && pnmv->iItem < g_paths.size()) {
          CopyToClipboard(g_paths[pnmv->iItem]);
          MessageBoxW(hWnd, L"Path copied to clipboard!", L"Success", MB_OK | MB_ICONINFORMATION);
        }
      }
    }


    break;
  }

            case WM_DRAWITEM: {
    LPDRAWITEMSTRUCT lpdis = (LPDRAWITEMSTRUCT)lParam;

    if (lpdis->CtlType == ODT_BUTTON) {
      HDC hdc = lpdis->hDC;
      RECT rect = lpdis->rcItem;

      // Determine button state
      bool isPressed = (lpdis->itemState & ODS_SELECTED);
      bool isFocused = (lpdis->itemState & ODS_FOCUS);

      // Choose colors based on state
      COLORREF bgColor = isPressed ? RGB(0x1A, 0x1A, 0x1A) : RGB(0x2D, 0x2D, 0x2D);
      COLORREF borderColor = isFocused ? RGB(0x60, 0x60, 0x60) : RGB(0x40, 0x40, 0x40);
      COLORREF textColor = RGB(255, 255, 255);

      // Fill background
      HBRUSH hBrush = CreateSolidBrush(bgColor);
      FillRect(hdc, &rect, hBrush);
      DeleteObject(hBrush);

      // Draw border
      HPEN hPen = CreatePen(PS_SOLID, 1, borderColor);
      HPEN hOldPen = (HPEN)SelectObject(hdc, hPen);
      HBRUSH hOldBrush = (HBRUSH)SelectObject(hdc, GetStockObject(NULL_BRUSH));
      Rectangle(hdc, rect.left, rect.top, rect.right, rect.bottom);
      SelectObject(hdc, hOldPen);
      SelectObject(hdc, hOldBrush);
      DeleteObject(hPen);

      // Draw text
      SetBkMode(hdc, TRANSPARENT);
      SetTextColor(hdc, textColor);

      // Get button text
      wchar_t text[256];
      GetWindowTextW(lpdis->hwndItem, text, 256);

      // Center text
      DrawTextW(hdc, text, -1, &rect, DT_CENTER | DT_VCENTER | DT_SINGLELINE);

      return TRUE;
    }
    break;
  }

  case WM_CTLCOLORSTATIC:
  case WM_CTLCOLORBTN: {
    HDC hdc = (HDC)wParam;

    // Set button colors for dark theme
    SetBkColor(hdc, RGB(0x2D, 0x2D, 0x2D)); // Slightly lighter dark gray for buttons
    SetTextColor(hdc, RGB(255, 255, 255)); // White text

    // Create a persistent brush for the button
    static HBRUSH hButtonBrush = CreateSolidBrush(RGB(0x2D, 0x2D, 0x2D));
    return (LRESULT)hButtonBrush;
  }

    case WM_PAINT: {
    PAINTSTRUCT ps;
    HDC hdc = BeginPaint(hWnd, &ps);

    // Draw a subtle border around the ListView
    RECT listRect;
    GetWindowRect(hListView, &listRect);
    MapWindowPoints(HWND_DESKTOP, hWnd, (LPPOINT)&listRect, 2);

    // Inflate the rect to include border
    InflateRect(&listRect, 1, 1);

    // Draw dark border
    HPEN hPen = CreatePen(PS_SOLID, 1, RGB(0x40, 0x40, 0x40));
    HPEN hOldPen = (HPEN)SelectObject(hdc, hPen);
    HBRUSH hOldBrush = (HBRUSH)SelectObject(hdc, GetStockObject(NULL_BRUSH));

    Rectangle(hdc, listRect.left, listRect.top, listRect.right, listRect.bottom);

    SelectObject(hdc, hOldPen);
    SelectObject(hdc, hOldBrush);
    DeleteObject(hPen);

            // Also paint the header area dark
    if (hHeader) {
      RECT headerRect;
      GetWindowRect(hHeader, &headerRect);
      MapWindowPoints(HWND_DESKTOP, hWnd, (LPPOINT)&headerRect, 2);

      HBRUSH hHeaderBrush = CreateSolidBrush(RGB(0x2D, 0x2D, 0x2D));
      FillRect(hdc, &headerRect, hHeaderBrush);
      DeleteObject(hHeaderBrush);
    }



    EndPaint(hWnd, &ps);
    return 0;
  }

  case WM_DESTROY:
    PostQuitMessage(0);
    break;

  default:
    return DefWindowProcW(hWnd, message, wParam, lParam);
  }
  return 0;
}

int WINAPI wWinMain(HINSTANCE hInstance, HINSTANCE, PWSTR, int nCmdShow) {
  hInst = hInstance;

  WNDCLASSW wc = {0};
  wc.lpfnWndProc = WndProc;
  wc.hInstance = hInstance;
  wc.lpszClassName = L"FolderWindowClass";
  wc.hCursor = LoadCursor(nullptr, IDC_ARROW);
  wc.hbrBackground = CreateSolidBrush(RGB(0x1A, 0x1A, 0x1A)); // Dark gray background

  RegisterClassW(&wc);

  HWND hWnd = CreateWindowExW(0, L"FolderWindowClass", L"📁 Important Folders",
                              WS_OVERLAPPEDWINDOW, CW_USEDEFAULT, CW_USEDEFAULT,
                              680, 520, nullptr, nullptr, hInstance, nullptr);

  hMainWnd = hWnd;

  ShowWindow(hWnd, nCmdShow);
  UpdateWindow(hWnd);

  MSG msg = {0};
  while (GetMessageW(&msg, nullptr, 0, 0)) {
    TranslateMessage(&msg);
    DispatchMessageW(&msg);
  }
  return (int)msg.wParam;
}
