#ifndef WINDOWS_PATHS_UTIL_DIALOG_MANAGER_H
#define WINDOWS_PATHS_UTIL_DIALOG_MANAGER_H

#include <windows.h>
#include <string>
#include <optional>

namespace windows_paths_util {

class dialog_manager {
public:
    explicit dialog_manager(HINSTANCE instance) noexcept;
    ~dialog_manager() = default;

    // Non-copyable, movable
    dialog_manager(const dialog_manager&) = delete;
    dialog_manager& operator=(const dialog_manager&) = delete;
    dialog_manager(dialog_manager&&) noexcept = default;
    dialog_manager& operator=(dialog_manager&&) noexcept = default;

    [[nodiscard]] std::optional<std::wstring> show_input_dialog(
        HWND parent,
        const wchar_t* title,
        const std::wstring& initial_value = L""
    ) const noexcept;

    static void show_message(
        HWND parent,
        const wchar_t* message,
        const wchar_t* title,
        UINT type = MB_OK
    ) noexcept;

    static bool show_confirmation(
        HWND parent,
        const wchar_t* message,
        const wchar_t* title
    ) noexcept;

private:
    HINSTANCE instance_;
    static constexpr const wchar_t* dialog_class_name_ = L"InputDialogClass";
    static bool is_class_registered_;

    static void register_dialog_class(HINSTANCE instance) noexcept;
    static LRESULT CALLBACK dialog_proc(HWND hdlg, UINT msg, WPARAM wparam, LPARAM lparam) noexcept;
};

} // namespace windows_paths_util

#endif // WINDOWS_PATHS_UTIL_DIALOG_MANAGER_H
