#ifndef WINDOWS_PATHS_UTIL_WINDOWS_WRAPPERS_H
#define WINDOWS_PATHS_UTIL_WINDOWS_WRAPPERS_H

#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include <memory>
#include <optional>
#include <stdexcept>
#include <string>

namespace windows_paths_util {

// Exception types for Windows API errors
class windows_error : public std::runtime_error {
public:
    explicit windows_error(const std::string& message, DWORD error_code = GetLastError());
    [[nodiscard]] DWORD error_code() const noexcept { return error_code_; }

private:
    DWORD error_code_;
};

// RAII wrapper for HWND with proper lifetime management
class window_handle {
public:
    window_handle() noexcept = default;
    explicit window_handle(HWND hwnd) noexcept;
    ~window_handle() noexcept;

    // Non-copyable, movable
    window_handle(const window_handle&) = delete;
    window_handle& operator=(const window_handle&) = delete;
    window_handle(window_handle&& other) noexcept;
    window_handle& operator=(window_handle&& other) noexcept;

    [[nodiscard]] HWND get() const noexcept { return hwnd_; }
    [[nodiscard]] explicit operator bool() const noexcept { return hwnd_ != nullptr; }
    void reset(HWND hwnd = nullptr) noexcept;

private:
    HWND hwnd_{nullptr};
};

// RAII wrapper for HBRUSH
class brush_handle {
public:
    brush_handle() noexcept = default;
    explicit brush_handle(HBRUSH brush) noexcept;
    ~brush_handle() noexcept;

    // Non-copyable, movable
    brush_handle(const brush_handle&) = delete;
    brush_handle& operator=(const brush_handle&) = delete;
    brush_handle(brush_handle&& other) noexcept;
    brush_handle& operator=(brush_handle&& other) noexcept;

    [[nodiscard]] HBRUSH get() const noexcept { return brush_; }
    [[nodiscard]] explicit operator bool() const noexcept { return brush_ != nullptr; }
    HBRUSH release() noexcept;

private:
    HBRUSH brush_{nullptr};
};

// RAII wrapper for HPEN
class pen_handle {
public:
    pen_handle() noexcept = default;
    explicit pen_handle(HPEN pen) noexcept;
    ~pen_handle() noexcept;

    // Non-copyable, movable
    pen_handle(const pen_handle&) = delete;
    pen_handle& operator=(const pen_handle&) = delete;
    pen_handle(pen_handle&& other) noexcept;
    pen_handle& operator=(pen_handle&& other) noexcept;

    [[nodiscard]] HPEN get() const noexcept { return pen_; }
    [[nodiscard]] explicit operator bool() const noexcept { return pen_ != nullptr; }

private:
    HPEN pen_{nullptr};
};

// RAII wrapper for HICON
class icon_handle {
public:
    icon_handle() noexcept = default;
    explicit icon_handle(HICON icon) noexcept;
    ~icon_handle() noexcept;

    // Non-copyable, movable
    icon_handle(const icon_handle&) = delete;
    icon_handle& operator=(const icon_handle&) = delete;
    icon_handle(icon_handle&& other) noexcept;
    icon_handle& operator=(icon_handle&& other) noexcept;

    [[nodiscard]] HICON get() const noexcept { return icon_; }
    [[nodiscard]] explicit operator bool() const noexcept { return icon_ != nullptr; }

private:
    HICON icon_{nullptr};
};

// RAII wrapper for registry keys
class registry_key {
public:
    registry_key() noexcept = default;
    explicit registry_key(HKEY key) noexcept;
    ~registry_key() noexcept;

    // Non-copyable, movable
    registry_key(const registry_key&) = delete;
    registry_key& operator=(const registry_key&) = delete;
    registry_key(registry_key&& other) noexcept;
    registry_key& operator=(registry_key&& other) noexcept;

    [[nodiscard]] HKEY get() const noexcept { return key_; }
    [[nodiscard]] explicit operator bool() const noexcept { return key_ != nullptr; }

    [[nodiscard]] std::optional<DWORD> query_dword(const wchar_t* value_name) const noexcept;

private:
    HKEY key_{nullptr};
};

// Utility functions
[[nodiscard]] std::wstring get_current_username();
[[nodiscard]] std::wstring expand_environment_variables(const std::wstring& path);
[[nodiscard]] registry_key open_registry_key(
    HKEY root,
    const wchar_t* subkey,
    REGSAM access = KEY_READ
) noexcept;

} // namespace windows_paths_util

#endif // WINDOWS_PATHS_UTIL_WINDOWS_WRAPPERS_H
