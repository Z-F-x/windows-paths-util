#include "windows_wrappers.h"
#include <lmcons.h>
#include <array>
#include <vector>
#include <sstream>

namespace windows_paths_util {

// windows_error implementation
windows_error::windows_error(const std::string& message, DWORD error_code)
    : std::runtime_error(message), error_code_(error_code) {}

// window_handle implementation
window_handle::window_handle(HWND hwnd) noexcept : hwnd_(hwnd) {}

window_handle::~window_handle() noexcept {
    if (hwnd_ != nullptr) {
        DestroyWindow(hwnd_);
    }
}

window_handle::window_handle(window_handle&& other) noexcept
    : hwnd_(other.hwnd_) {
    other.hwnd_ = nullptr;
}

window_handle& window_handle::operator=(window_handle&& other) noexcept {
    if (this != &other) {
        if (hwnd_ != nullptr) {
            DestroyWindow(hwnd_);
        }
        hwnd_ = other.hwnd_;
        other.hwnd_ = nullptr;
    }
    return *this;
}

void window_handle::reset(HWND hwnd) noexcept {
    if (hwnd_ != nullptr && hwnd_ != hwnd) {
        DestroyWindow(hwnd_);
    }
    hwnd_ = hwnd;
}

// brush_handle implementation
brush_handle::brush_handle(HBRUSH brush) noexcept : brush_(brush) {}

brush_handle::~brush_handle() noexcept {
    if (brush_ != nullptr) {
        DeleteObject(brush_);
    }
}

brush_handle::brush_handle(brush_handle&& other) noexcept
    : brush_(other.brush_) {
    other.brush_ = nullptr;
}

brush_handle& brush_handle::operator=(brush_handle&& other) noexcept {
    if (this != &other) {
        if (brush_ != nullptr) {
            DeleteObject(brush_);
        }
        brush_ = other.brush_;
        other.brush_ = nullptr;
    }
    return *this;
}

HBRUSH brush_handle::release() noexcept {
    HBRUSH temp = brush_;
    brush_ = nullptr;
    return temp;
}

// pen_handle implementation
pen_handle::pen_handle(HPEN pen) noexcept : pen_(pen) {}

pen_handle::~pen_handle() noexcept {
    if (pen_ != nullptr) {
        DeleteObject(pen_);
    }
}

pen_handle::pen_handle(pen_handle&& other) noexcept
    : pen_(other.pen_) {
    other.pen_ = nullptr;
}

pen_handle& pen_handle::operator=(pen_handle&& other) noexcept {
    if (this != &other) {
        if (pen_ != nullptr) {
            DeleteObject(pen_);
        }
        pen_ = other.pen_;
        other.pen_ = nullptr;
    }
    return *this;
}

// icon_handle implementation
icon_handle::icon_handle(HICON icon) noexcept : icon_(icon) {}

icon_handle::~icon_handle() noexcept {
    if (icon_ != nullptr) {
        DestroyIcon(icon_);
    }
}

icon_handle::icon_handle(icon_handle&& other) noexcept
    : icon_(other.icon_) {
    other.icon_ = nullptr;
}

icon_handle& icon_handle::operator=(icon_handle&& other) noexcept {
    if (this != &other) {
        if (icon_ != nullptr) {
            DestroyIcon(icon_);
        }
        icon_ = other.icon_;
        other.icon_ = nullptr;
    }
    return *this;
}

// registry_key implementation
registry_key::registry_key(HKEY key) noexcept : key_(key) {}

registry_key::~registry_key() noexcept {
    if (key_ != nullptr) {
        RegCloseKey(key_);
    }
}

registry_key::registry_key(registry_key&& other) noexcept
    : key_(other.key_) {
    other.key_ = nullptr;
}

registry_key& registry_key::operator=(registry_key&& other) noexcept {
    if (this != &other) {
        if (key_ != nullptr) {
            RegCloseKey(key_);
        }
        key_ = other.key_;
        other.key_ = nullptr;
    }
    return *this;
}

std::optional<DWORD> registry_key::query_dword(const wchar_t* value_name) const noexcept {
    if (key_ == nullptr) {
        return std::nullopt;
    }

    DWORD value = 0;
    DWORD size = sizeof(DWORD);

    if (RegQueryValueExW(key_, value_name, nullptr, nullptr,
                         reinterpret_cast<LPBYTE>(&value), &size) == ERROR_SUCCESS) {
        return value;
    }

    return std::nullopt;
}

// Utility functions
std::wstring get_current_username() {
    std::array<wchar_t, UNLEN + 1> username{};
    DWORD size = static_cast<DWORD>(username.size());

    if (GetUserNameW(username.data(), &size)) {
        return std::wstring(username.data());
    }

    return L"Unknown";
}

std::wstring expand_environment_variables(const std::wstring& path) {
    constexpr DWORD buffer_size = 32767; // Maximum path length for ExpandEnvironmentStrings
    std::vector<wchar_t> buffer(buffer_size);

    DWORD result = ExpandEnvironmentStringsW(path.c_str(), buffer.data(), buffer_size);

    if (result > 0 && result <= buffer_size) {
        return std::wstring(buffer.data());
    }

    return path;
}

registry_key open_registry_key(HKEY root, const wchar_t* subkey, REGSAM access) noexcept {
    HKEY key = nullptr;

    if (RegOpenKeyExW(root, subkey, 0, access, &key) == ERROR_SUCCESS) {
        return registry_key(key);
    }

    return registry_key();
}

} // namespace windows_paths_util
