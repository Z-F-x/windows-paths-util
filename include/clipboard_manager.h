#ifndef WINDOWS_PATHS_UTIL_CLIPBOARD_MANAGER_H
#define WINDOWS_PATHS_UTIL_CLIPBOARD_MANAGER_H

#include <string>
#include <optional>

namespace windows_paths_util {

class clipboard_manager {
public:
    clipboard_manager() = default;
    ~clipboard_manager() = default;

    // Non-copyable, non-movable (stateless utility class)
    clipboard_manager(const clipboard_manager&) = delete;
    clipboard_manager& operator=(const clipboard_manager&) = delete;
    clipboard_manager(clipboard_manager&&) = delete;
    clipboard_manager& operator=(clipboard_manager&&) = delete;

    [[nodiscard]] static bool copy_to_clipboard(const std::wstring& text) noexcept;
    [[nodiscard]] static std::optional<std::wstring> get_from_clipboard() noexcept;
};

} // namespace windows_paths_util

#endif // WINDOWS_PATHS_UTIL_CLIPBOARD_MANAGER_H
