#ifndef WINDOWS_PATHS_UTIL_MAIN_WINDOW_H
#define WINDOWS_PATHS_UTIL_MAIN_WINDOW_H

#include "list_view_manager.h"
#include "dialog_manager.h"
#include "persistence_manager.h"
#include <windows.h>
#include <string>
#include <vector>
#include <memory>

namespace windows_paths_util {

class main_window {
public:
    explicit main_window(HINSTANCE instance);
    ~main_window() = default;

    // Non-copyable, non-movable
    main_window(const main_window&) = delete;
    main_window& operator=(const main_window&) = delete;
    main_window(main_window&&) = delete;
    main_window& operator=(main_window&&) = delete;

    [[nodiscard]] bool create(int cmd_show);
    [[nodiscard]] int run_message_loop();
    [[nodiscard]] HWND get_handle() const noexcept { return hwnd_; }

private:
    HINSTANCE instance_;
    HWND hwnd_{nullptr};
    HICON app_icon_{nullptr};  // Application icon for title bar and taskbar
    std::unique_ptr<list_view_manager> list_view_;
    std::unique_ptr<dialog_manager> dialog_;
    std::unique_ptr<persistence_manager> persistence_;
    std::vector<std::wstring> paths_;

    // Control handles
    HWND btn_open_{nullptr};
    HWND btn_copy_{nullptr};
    HWND btn_add_{nullptr};
    HWND btn_edit_{nullptr};
    HWND btn_delete_{nullptr};

    static constexpr const wchar_t* class_name_ = L"FolderWindowClass";
    static bool is_class_registered_;

    static void register_window_class(HINSTANCE instance);
    static LRESULT CALLBACK window_proc(HWND hwnd, UINT msg, WPARAM wparam, LPARAM lparam) noexcept;

    LRESULT handle_message(HWND hwnd, UINT msg, WPARAM wparam, LPARAM lparam) noexcept;

    void create_controls();
    void initialize_paths();
    void save_paths();
    void handle_command(WPARAM wparam);
    void handle_size(LPARAM lparam);
    void handle_notify(LPARAM lparam);
    void handle_draw_item(LPARAM lparam);
    void handle_paint();

    void open_selected_path();
    void copy_selected_path();
    void add_new_path();
    void edit_selected_path();
    void delete_selected_path();

    void open_path_in_explorer(const std::wstring& path) const noexcept;
};

} // namespace windows_paths_util

#endif // WINDOWS_PATHS_UTIL_MAIN_WINDOW_H
