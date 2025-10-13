#ifndef WINDOWS_PATHS_UTIL_PERSISTENCE_MANAGER_H
#define WINDOWS_PATHS_UTIL_PERSISTENCE_MANAGER_H

#include <string>
#include <vector>
#include <optional>

namespace windows_paths_util {

/**
 * Manages JSON-based persistence for folder paths
 * Follows C++ Core Guidelines for resource management and type safety
 */
class persistence_manager {
public:
    persistence_manager() noexcept;
    ~persistence_manager() = default;

    // Non-copyable, movable
    persistence_manager(const persistence_manager&) = delete;
    persistence_manager& operator=(const persistence_manager&) = delete;
    persistence_manager(persistence_manager&&) noexcept = default;
    persistence_manager& operator=(persistence_manager&&) noexcept = default;

    /**
     * Load paths from JSON file
     * Returns loaded paths or std::nullopt on error
     */
    [[nodiscard]] std::optional<std::vector<std::wstring>> load_paths() const noexcept;

    /**
     * Save paths to JSON file
     * Returns true on success, false on error
     */
    [[nodiscard]] bool save_paths(const std::vector<std::wstring>& paths) const noexcept;

    /**
     * Get the configuration file path
     */
    [[nodiscard]] std::wstring get_config_path() const noexcept;

private:
    std::wstring config_path_;

    [[nodiscard]] std::wstring get_appdata_path() const noexcept;
    [[nodiscard]] bool ensure_config_directory() const noexcept;
};

} // namespace windows_paths_util

#endif // WINDOWS_PATHS_UTIL_PERSISTENCE_MANAGER_H
