#include "persistence_manager.h"
#include <windows.h>
#include <shlobj.h>
#include <fstream>
#include <sstream>
#include <algorithm>

#pragma comment(lib, "shell32.lib")

namespace windows_paths_util {

persistence_manager::persistence_manager() noexcept {
    config_path_ = get_appdata_path() + L"\\windows-paths-util\\config.json";
}

std::wstring persistence_manager::get_appdata_path() const noexcept {
    wchar_t* path = nullptr;
    if (SHGetKnownFolderPath(FOLDERID_RoamingAppData, 0, nullptr, &path) == S_OK) {
        std::wstring result(path);
        CoTaskMemFree(path);
        return result;
    }
    return L"";
}

bool persistence_manager::ensure_config_directory() const noexcept {
    std::wstring dir_path = get_appdata_path() + L"\\windows-paths-util";

    // Check if directory exists
    DWORD attrs = GetFileAttributesW(dir_path.c_str());
    if (attrs != INVALID_FILE_ATTRIBUTES && (attrs & FILE_ATTRIBUTE_DIRECTORY)) {
        return true;
    }

    // Create directory
    return CreateDirectoryW(dir_path.c_str(), nullptr) != 0;
}

std::wstring persistence_manager::get_config_path() const noexcept {
    return config_path_;
}

std::optional<std::vector<std::wstring>> persistence_manager::load_paths() const noexcept {
    std::ifstream file(config_path_);
    if (!file.is_open()) {
        return std::nullopt;
    }

    std::vector<std::wstring> paths;
    std::string line;
    bool in_paths_array = false;

    while (std::getline(file, line)) {
        // Simple JSON parser for our specific format
        if (line.find("\"paths\"") != std::string::npos) {
            in_paths_array = true;
            continue;
        }

        if (in_paths_array) {
            if (line.find("]") != std::string::npos) {
                break;
            }

            // Extract path from JSON string
            size_t first_quote = line.find('"');
            if (first_quote != std::string::npos) {
                size_t second_quote = line.find('"', first_quote + 1);
                if (second_quote != std::string::npos) {
                    std::string path_str = line.substr(first_quote + 1, second_quote - first_quote - 1);

                    // Unescape JSON strings
                    std::string unescaped;
                    unescaped.reserve(path_str.size());
                    for (size_t i = 0; i < path_str.size(); ++i) {
                        if (path_str[i] == '\\' && i + 1 < path_str.size()) {
                            if (path_str[i + 1] == '\\') {
                                unescaped += '\\';
                                ++i;
                            } else if (path_str[i + 1] == '"') {
                                unescaped += '"';
                                ++i;
                            } else {
                                unescaped += path_str[i];
                            }
                        } else {
                            unescaped += path_str[i];
                        }
                    }

                    // Convert to wide string
                    int size_needed = MultiByteToWideChar(CP_UTF8, 0, unescaped.c_str(),
                                                          static_cast<int>(unescaped.size()),
                                                          nullptr, 0);
                    if (size_needed > 0) {
                        std::wstring wpath(size_needed, 0);
                        MultiByteToWideChar(CP_UTF8, 0, unescaped.c_str(),
                                          static_cast<int>(unescaped.size()),
                                          &wpath[0], size_needed);
                        paths.push_back(wpath);
                    }
                }
            }
        }
    }

    return paths.empty() ? std::nullopt : std::make_optional(paths);
}

bool persistence_manager::save_paths(const std::vector<std::wstring>& paths) const noexcept {
    if (!ensure_config_directory()) {
        return false;
    }

    std::ofstream file(config_path_);
    if (!file.is_open()) {
        return false;
    }

    // Write JSON with proper formatting
    file << "{\n";
    file << "  \"version\": \"1.0\",\n";
    file << "  \"paths\": [\n";

    for (size_t i = 0; i < paths.size(); ++i) {
        // Convert wide string to UTF-8
        int size_needed = WideCharToMultiByte(CP_UTF8, 0, paths[i].c_str(),
                                              static_cast<int>(paths[i].size()),
                                              nullptr, 0, nullptr, nullptr);
        if (size_needed <= 0) {
            continue;
        }

        std::string utf8_path(size_needed, 0);
        WideCharToMultiByte(CP_UTF8, 0, paths[i].c_str(),
                           static_cast<int>(paths[i].size()),
                           &utf8_path[0], size_needed, nullptr, nullptr);

        // Escape JSON special characters
        std::string escaped;
        escaped.reserve(utf8_path.size());
        for (char c : utf8_path) {
            if (c == '\\') {
                escaped += "\\\\";
            } else if (c == '"') {
                escaped += "\\\"";
            } else {
                escaped += c;
            }
        }

        file << "    \"" << escaped << "\"";
        if (i < paths.size() - 1) {
            file << ",";
        }
        file << "\n";
    }

    file << "  ]\n";
    file << "}\n";

    return file.good();
}

} // namespace windows_paths_util
