#include "main_window.h"
#include "dialog_manager.h"
#include "clipboard_manager.h"
#include "windows_wrappers.h"
#include <shellapi.h>
#include <windows.h>

namespace windows_paths_util {

// Control IDs (must match controls.cpp)
constexpr int ID_BTN_OPEN = 1002;
constexpr int ID_BTN_COPY = 1003;
constexpr int ID_BTN_ADD = 1004;
constexpr int ID_BTN_EDIT = 1005;
constexpr int ID_BTN_DELETE = 1006;

void main_window::initialize_paths() {
    // Try to load paths from JSON file
    if (persistence_) {
        auto loaded_paths = persistence_->load_paths();
        if (loaded_paths.has_value()) {
            paths_ = std::move(loaded_paths.value());
            if (list_view_) {
                list_view_->update_items(paths_);
            }
            return;
        }
    }

    // Fall back to default paths if no saved configuration
    std::wstring username = get_current_username();
    paths_ = {
        expand_environment_variables(
            L"%APPDATA%\\Microsoft\\Windows\\Start Menu\\Programs\\Startup"
        ),
        L"C:\\Users\\" + username + L"\\AppData\\",
        L"C:\\Users\\" + username + L"\\AppData\\Local",
        L"C:\\Users\\" + username + L"\\AppData\\Local\\nvim",
        L"C:\\Users\\" + username + L"\\Documents\\WindowsPowerShell\\"
    };

    if (list_view_) {
        list_view_->update_items(paths_);
    }

    // Save default paths to JSON file
    (void)save_paths();
}

void main_window::save_paths() {
    if (persistence_) {
        [[maybe_unused]] bool result = persistence_->save_paths(paths_);
    }
}

void main_window::handle_command(WPARAM wparam) {
    switch (LOWORD(wparam)) {
    case ID_BTN_OPEN:
        open_selected_path();
        break;
    case ID_BTN_COPY:
        copy_selected_path();
        break;
    case ID_BTN_ADD:
        add_new_path();
        break;
    case ID_BTN_EDIT:
        edit_selected_path();
        break;
    case ID_BTN_DELETE:
        delete_selected_path();
        break;
    default:
        break;
    }
}

void main_window::open_selected_path() {
    if (!list_view_) {
        return;
    }

    auto selected = list_view_->get_selected_item();
    if (!selected.has_value() || selected.value() >= static_cast<int>(paths_.size())) {
        dialog_manager::show_message(
            hwnd_,
            L"Please select a folder first!",
            L"Warning",
            MB_OK | MB_ICONWARNING
        );
        return;
    }

    open_path_in_explorer(paths_[selected.value()]);
}

void main_window::copy_selected_path() {
    if (!list_view_) {
        return;
    }

    auto selected = list_view_->get_selected_item();
    if (!selected.has_value() || selected.value() >= static_cast<int>(paths_.size())) {
        dialog_manager::show_message(
            hwnd_,
            L"Please select a folder first!",
            L"Warning",
            MB_OK | MB_ICONWARNING
        );
        return;
    }

    if (clipboard_manager::copy_to_clipboard(paths_[selected.value()])) {
        dialog_manager::show_message(
            hwnd_,
            L"Path copied to clipboard!",
            L"Success",
            MB_OK | MB_ICONINFORMATION
        );
    }
}

void main_window::add_new_path() {
    if (!dialog_) {
        return;
    }

    auto new_path = dialog_->show_input_dialog(hwnd_, L"Add Path");
    if (new_path.has_value() && !new_path.value().empty()) {
        paths_.push_back(new_path.value());
        if (list_view_) {
            list_view_->update_items(paths_);

            // Select and scroll to the newly added item
            HWND list_hwnd = list_view_->get_handle();
            int new_index = static_cast<int>(paths_.size()) - 1;
            ListView_SetItemState(list_hwnd, -1, 0, LVIS_SELECTED | LVIS_FOCUSED);
            ListView_SetItemState(list_hwnd, new_index, LVIS_SELECTED | LVIS_FOCUSED, LVIS_SELECTED | LVIS_FOCUSED);
            ListView_EnsureVisible(list_hwnd, new_index, FALSE);
        }
        save_paths();
    }
}

void main_window::edit_selected_path() {
    if (!list_view_ || !dialog_) {
        return;
    }

    auto selected = list_view_->get_selected_item();
    if (!selected.has_value() || selected.value() >= static_cast<int>(paths_.size())) {
        dialog_manager::show_message(
            hwnd_,
            L"Please select a folder to edit!",
            L"Warning",
            MB_OK | MB_ICONWARNING
        );
        return;
    }

    auto edited_path = dialog_->show_input_dialog(
        hwnd_,
        L"Edit Path",
        paths_[selected.value()]
    );

    if (edited_path.has_value() && !edited_path.value().empty()) {
        paths_[selected.value()] = edited_path.value();
        list_view_->update_items(paths_);
        save_paths();
    }
}

void main_window::delete_selected_path() {
    if (!list_view_) {
        return;
    }

    auto selected = list_view_->get_selected_item();
    if (!selected.has_value() || selected.value() >= static_cast<int>(paths_.size())) {
        dialog_manager::show_message(
            hwnd_,
            L"Please select a folder to delete!",
            L"Warning",
            MB_OK | MB_ICONWARNING
        );
        return;
    }

    if (dialog_manager::show_confirmation(
            hwnd_,
            L"Are you sure you want to delete this entry?",
            L"Confirm Delete"
        )) {
        paths_.erase(paths_.begin() + selected.value());
        list_view_->update_items(paths_);
        save_paths();
    }
}

void main_window::open_path_in_explorer(const std::wstring& path) const noexcept {
    ShellExecuteW(nullptr, L"open", path.c_str(), nullptr, nullptr, SW_SHOW);
}

} // namespace windows_paths_util
