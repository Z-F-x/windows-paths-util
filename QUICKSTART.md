# Quick Start Guide - Visual Studio 2022 (MSVC)

## Prerequisites

- Visual Studio 2022 Community Edition (or higher)
- C++ Desktop Development workload installed
- CMake 3.20+ (included with VS 2022)
- Windows SDK 10.0.22621.0 or later

## Build Steps

### Option 1: VS Code with CMake Tools (Recommended)

1. Open the project folder in VS Code
2. Press `Ctrl+Shift+P` and select "CMake: Select a Kit"
3. Choose "Visual Studio Community 2022 Release - amd64"
4. Press `F7` or `Ctrl+Shift+B` to build
5. Press `F5` to run with debugging

### Option 2: Command Line Build

```cmd
REM Navigate to project directory
cd e:\Personal\Tech\Developement\C++\windows-paths-util

REM Configure with CMake
cmake -G "Visual Studio 17 2022" -A x64 -B build

REM Build Release
cmake --build build --config Release -j 8

REM Run the application
build\bin\Release\FolderWindow.exe
```

### Option 3: Use build.bat script

```cmd
REM Clean build
build.bat --clean --msvc

REM Regular build
build.bat --msvc

REM Debug build
build.bat --msvc --debug
```

## VS Code Keyboard Shortcuts

- `F7` or `Ctrl+Shift+B` - Build (Release)
- `F5` - Debug (with breakpoints)
- `Ctrl+F5` - Run without debugging
- `Ctrl+Shift+P` then "CMake: Clean" - Clean build artifacts

## Build Configurations

### Release
- Full optimizations (`/O2`)
- No debug symbols
- Static analysis enabled (`/analyze`)
- All warnings as errors (`/WX`)

### Debug
- No optimizations (`/Od`)
- Full debug symbols (`/Zi`)
- Runtime checks enabled
- Better debugger experience

### RelWithDebInfo
- Optimizations enabled
- Debug symbols included
- Best for profiling

## Static Analysis

MSVC includes powerful `/analyze` static analyzer:

```cmd
cmake --build build --config Release -- /p:RunCodeAnalysis=true
```

Or use the VS Code task: "MSVC: Static Analysis"

## Compiler Warnings

The project is configured with maximum warnings:

- `/W4` - Warning level 4
- `/WX` - Treat warnings as errors
- `/permissive-` - Standards conformance
- `/analyze` - Static code analysis
- `/sdl` - Security Development Lifecycle checks

All these ensure C++ Core Guidelines compliance.

## Output Locations

- **Release**: `build/bin/Release/FolderWindow.exe`
- **Debug**: `build/bin/Debug/FolderWindow.exe`
- **Libraries**: `build/lib/`

## Troubleshooting

### CMake can't find Visual Studio

Ensure Visual Studio 2022 is installed with C++ tools:
- Open Visual Studio Installer
- Modify your installation
- Check "Desktop development with C++"
- Check "C++ CMake tools for Windows"

### Linking errors

Make sure all Windows SDK libraries are available:
- comctl32.lib
- shell32.lib
- user32.lib
- gdi32.lib
- advapi32.lib
- dwmapi.lib
- uxtheme.lib

### IntelliSense not working

1. Delete `.vscode/.cache` folder
2. Press `Ctrl+Shift+P`
3. Run "C/C++: Reset IntelliSense Database"
4. Run "CMake: Delete Cache and Reconfigure"

## Next Steps

1. Build the project: `F7`
2. Review compiler output for any warnings
3. Run static analysis
4. Test the application
5. Review the architecture in `README.md`

## C++ Core Guidelines Compliance

All code follows strict C++ Core Guidelines:
- RAII for all resources
- No raw pointers (except Windows API interop)
- Type-safe interfaces
- Exception-safe code
- Full const-correctness
- Modern C++20 features

Run static analysis to verify compliance:
```cmd
cmake --build build --config Release -- /p:RunCodeAnalysis=true
```
