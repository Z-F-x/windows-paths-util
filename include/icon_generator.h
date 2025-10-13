#ifndef WINDOWS_PATHS_UTIL_ICON_GENERATOR_H
#define WINDOWS_PATHS_UTIL_ICON_GENERATOR_H

#include <windows.h>

namespace windows_paths_util {

/// @brief Generates an icon from a Unicode character for use as application icon
/// @details Creates a 32x32 icon with the specified character rendered on a dark background
class icon_generator final {
public:
    /// @brief Creates an icon from a Unicode character
    /// @param character The Unicode character to render (e.g., L"🗔")
    /// @param size Icon size in pixels (default: 32)
    /// @return Handle to the created icon, or nullptr on failure
    /// @note Caller is responsible for destroying the icon with DestroyIcon()
    [[nodiscard]] static HICON create_from_character(
        const wchar_t* character,
        int size = 32
    ) noexcept;

private:
    icon_generator() = delete;
    ~icon_generator() = delete;
    icon_generator(const icon_generator&) = delete;
    icon_generator& operator=(const icon_generator&) = delete;
    icon_generator(icon_generator&&) = delete;
    icon_generator& operator=(icon_generator&&) = delete;
};

} // namespace windows_paths_util

#endif // WINDOWS_PATHS_UTIL_ICON_GENERATOR_H
