#ifndef WINDOWS_PATHS_UTIL_LIST_VIEW_MANAGER_H
#define WINDOWS_PATHS_UTIL_LIST_VIEW_MANAGER_H

#include <windows.h>
#include <commctrl.h>
#include <string>
#include <vector>
#include <optional>

#pragma comment(lib, "comctl32.lib")

namespace windows_paths_util {

class list_view_manager {
public:
    explicit list_view_manager(HWND hwnd) noexcept;
    ~list_view_manager() = default;

    // Non-copyable, movable
    list_view_manager(const list_view_manager&) = delete;
    list_view_manager& operator=(const list_view_manager&) = delete;
    list_view_manager(list_view_manager&&) noexcept = default;
    list_view_manager& operator=(list_view_manager&&) noexcept = default;

    [[nodiscard]] HWND get_handle() const noexcept { return hwnd_; }
    [[nodiscard]] HWND get_header() const noexcept;

    void initialize_columns(const wchar_t* column_title, int column_width) noexcept;
    void apply_dark_theme() noexcept;
    void clear_items() noexcept;
    void add_item(const std::wstring& path, int index) noexcept;
    void update_items(const std::vector<std::wstring>& paths) noexcept;

    [[nodiscard]] std::optional<int> get_selected_item() const noexcept;
    [[nodiscard]] int get_item_count() const noexcept;

private:
    HWND hwnd_;
    HIMAGELIST image_list_{nullptr};
    WNDPROC original_header_proc_{nullptr};

    void setup_image_list() noexcept;
    void subclass_header() noexcept;
    static LRESULT CALLBACK header_subclass_proc(HWND hwnd, UINT msg, WPARAM wparam, LPARAM lparam, UINT_PTR uid, DWORD_PTR ref_data) noexcept;
};

} // namespace windows_paths_util

#endif // WINDOWS_PATHS_UTIL_LIST_VIEW_MANAGER_H
