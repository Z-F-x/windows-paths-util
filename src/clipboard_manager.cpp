#include "clipboard_manager.h"
#include <windows.h>

namespace windows_paths_util {

bool clipboard_manager::copy_to_clipboard(const std::wstring& text) noexcept {
    if (!OpenClipboard(nullptr)) {
        return false;
    }

    // RAII for clipboard closure
    struct clipboard_closer {
        ~clipboard_closer() { CloseClipboard(); }
    } closer;

    if (!EmptyClipboard()) {
        return false;
    }

    const size_t size = (text.size() + 1) * sizeof(wchar_t);
    HGLOBAL hGlob = GlobalAlloc(GMEM_MOVEABLE, size);

    if (hGlob == nullptr) {
        return false;
    }

    void* pGlob = GlobalLock(hGlob);
    if (pGlob == nullptr) {
        GlobalFree(hGlob);
        return false;
    }

    memcpy(pGlob, text.c_str(), size);
    GlobalUnlock(hGlob);

    if (SetClipboardData(CF_UNICODETEXT, hGlob) == nullptr) {
        GlobalFree(hGlob);
        return false;
    }

    return true;
}

std::optional<std::wstring> clipboard_manager::get_from_clipboard() noexcept {
    if (!OpenClipboard(nullptr)) {
        return std::nullopt;
    }

    // RAII for clipboard closure
    struct clipboard_closer {
        ~clipboard_closer() { CloseClipboard(); }
    } closer;

    HANDLE hData = GetClipboardData(CF_UNICODETEXT);
    if (hData == nullptr) {
        return std::nullopt;
    }

    const wchar_t* pData = static_cast<const wchar_t*>(GlobalLock(hData));
    if (pData == nullptr) {
        return std::nullopt;
    }

    std::wstring result(pData);
    GlobalUnlock(hData);

    return result;
}

} // namespace windows_paths_util
