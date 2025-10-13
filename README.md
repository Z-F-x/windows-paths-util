# Windows Paths Utility

A modern, C++ Core Guidelines-compliant Windows application for managing and accessing important folder paths.

## Overview

This application provides a clean, dark-themed interface for organizing, opening, and managing frequently-accessed Windows folder paths. Built following strict C++ Core Guidelines with emphasis on type safety, RAII, and modern C++ practices.

## Features

- Dark theme with Windows 11 Mica effect
- Add, edit, and delete folder paths
- Quick open in File Explorer
- Copy paths to clipboard
- Folder icons in list view
- Keyboard shortcuts (double-click to open, right-click to copy)

## Architecture

The application follows a modular architecture with strict separation of concerns:

### Module Structure

```
include/
├── windows_wrappers.h      - RAII wrappers for Windows API handles
├── clipboard_manager.h     - Clipboard operations
├── theme_manager.h         - Dark theme and Mica effects
├── dialog_manager.h        - Input dialogs
├── list_view_manager.h     - ListView control management
└── main_window.h           - Main application window

src/
├── windows_wrappers.cpp
├── clipboard_manager.cpp
├── theme_manager.cpp
├── dialog_manager.cpp
├── list_view_manager.cpp
├── main_window.cpp
└── main.cpp                - Entry point
```

### Design Principles

1. **RAII Everywhere**: All Windows API handles wrapped in RAII classes
2. **No Global Variables**: All state encapsulated in classes
3. **Type Safety**: No raw pointers, const-correctness enforced
4. **Error Handling**: `std::optional` for nullable returns, exceptions for errors
5. **Modern C++**: C++20 features, `[[nodiscard]]`, `noexcept` specifications
6. **300-Line Limit**: Each file under 300 lines for maintainability

## Building

### Requirements

- CMake 3.20 or higher
- C++20-capable compiler:
  - MSVC 2019 or later (recommended for Windows)
  - GCC 10 or later with MinGW-w64
  - Clang 11 or later
- Windows SDK

### Build Instructions

#### Using CMake with MSVC

```cmd
mkdir build
cd build
cmake .. -G "Visual Studio 16 2019" -A x64
cmake --build . --config Release
```

#### Using CMake with MinGW

```cmd
mkdir build
cd build
cmake .. -G "MinGW Makefiles" -DCMAKE_BUILD_TYPE=Release
cmake --build .
```

#### Direct Compilation (MinGW)

```cmd
g++ -std=c++20 ^
    -Iinclude ^
    src/*.cpp ^
    -o FolderWindow.exe ^
    -municode -mwindows ^
    -lcomctl32 -lshell32 -luser32 -lgdi32 -ladvapi32 -ldwmapi -luxtheme ^
    -static-libgcc -static-libstdc++ ^
    -Wall -Wextra -Wpedantic -Werror
```

### Output

The compiled executable will be in:
- `build/bin/FolderWindow.exe` (CMake build)
- `FolderWindow.exe` (Direct compilation)

## Usage

1. Launch `FolderWindow.exe`
2. Browse predefined folder paths in the list
3. Use buttons to:
   - **Open Selected**: Opens folder in File Explorer
   - **Copy Selected**: Copies path to clipboard
   - **Add**: Add new folder path
   - **Edit**: Modify selected path
   - **Delete**: Remove selected path
4. Double-click any path to open it
5. Right-click any path to copy it

## C++ Core Guidelines Compliance

This project strictly adheres to the C++ Core Guidelines:

### Key Compliance Points

- **R.1-R.37**: RAII for all resources (handles, brushes, pens, icons)
- **I.1-I.30**: Interface design with clear ownership semantics
- **F.1-F.55**: Function design with `[[nodiscard]]` and `noexcept`
- **C.1-C.170**: Class design with proper special members
- **ES.1-ES.107**: Expression safety, no C-style casts
- **Con.1-Con.5**: Const-correctness throughout
- **E.1-E.31**: Error handling with exceptions and `std::optional`
- **SF.1-SF.22**: Source file organization
- **NL.1-NL.27**: Naming and layout conventions

### Safety Guarantees

- No undefined behavior
- No memory leaks
- No buffer overruns
- No dangling pointers
- Exception-safe throughout

### Static Analysis

The project is configured for maximum compiler warnings and static analysis:

- MSVC: `/W4 /WX /analyze /sdl`
- GCC/Clang: `-Wall -Wextra -Wpedantic -Werror`

## Code Organization

Each module is self-contained with:
- Public header in `include/`
- Implementation in `src/`
- Under 300 lines per file
- Clear single responsibility
- Minimal dependencies

## Contributing

When contributing, ensure:

1. Code passes all compiler warnings
2. Each file stays under 300 lines
3. All new APIs documented
4. RAII for all resources
5. No global variables
6. Full const-correctness
7. `[[nodiscard]]` on functions returning values
8. `noexcept` where appropriate

## License

See `docs/CppCoreGuidelines/LICENSE` for licensing information.

## References

- [C++ Core Guidelines](https://isocpp.github.io/CppCoreGuidelines/CppCoreGuidelines)
- [Microsoft GSL](https://github.com/microsoft/GSL)
- [Windows API Documentation](https://docs.microsoft.com/en-us/windows/win32/)

## Acknowledgments

Built following the C++ Core Guidelines by Bjarne Stroustrup and Herb Sutter.
