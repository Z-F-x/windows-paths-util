@echo off
REM Build script for Windows Paths Utility
REM Requires CMake and a C++20 compiler

setlocal enabledelayedexpansion

echo ==========================================
echo Windows Paths Utility Build Script
echo ==========================================
echo.

REM Check for CMake
where cmake >nul 2>&1
if %ERRORLEVEL% NEQ 0 (
    echo ERROR: CMake not found in PATH
    echo Please install CMake from https://cmake.org/
    exit /b 1
)

REM Parse arguments
set BUILD_TYPE=Release
set GENERATOR=
set CLEAN_BUILD=0

:parse_args
if "%~1"=="" goto end_parse
if /i "%~1"=="--debug" set BUILD_TYPE=Debug
if /i "%~1"=="--clean" set CLEAN_BUILD=1
if /i "%~1"=="--mingw" set GENERATOR=-G "MinGW Makefiles"
if /i "%~1"=="--msvc" set GENERATOR=-G "Visual Studio 16 2019" -A x64
if /i "%~1"=="--help" goto show_help
shift
goto parse_args
:end_parse

REM Clean build directory if requested
if %CLEAN_BUILD%==1 (
    echo Cleaning build directory...
    if exist build rmdir /s /q build
)

REM Create build directory
if not exist build mkdir build

echo.
echo Configuration:
echo   Build Type: %BUILD_TYPE%
echo   Generator: %GENERATOR%
echo.

REM Configure
echo Configuring CMake...
cd build
cmake .. %GENERATOR% -DCMAKE_BUILD_TYPE=%BUILD_TYPE%
if %ERRORLEVEL% NEQ 0 (
    echo.
    echo ERROR: CMake configuration failed
    cd ..
    exit /b 1
)

REM Build
echo.
echo Building...
cmake --build . --config %BUILD_TYPE%
if %ERRORLEVEL% NEQ 0 (
    echo.
    echo ERROR: Build failed
    cd ..
    exit /b 1
)

cd ..

echo.
echo ==========================================
echo Build completed successfully!
echo ==========================================
echo.
echo Executable location:
if "%BUILD_TYPE%"=="Debug" (
    echo   build\bin\Debug\FolderWindow.exe
) else (
    echo   build\bin\Release\FolderWindow.exe
)
echo.

exit /b 0

:show_help
echo Usage: build.bat [options]
echo.
echo Options:
echo   --debug     Build in Debug mode (default: Release)
echo   --clean     Clean build directory before building
echo   --mingw     Use MinGW Makefiles generator
echo   --msvc      Use Visual Studio 2019 generator
echo   --help      Show this help message
echo.
echo Examples:
echo   build.bat                    Build in Release mode with default generator
echo   build.bat --debug            Build in Debug mode
echo   build.bat --clean --msvc     Clean build with MSVC
echo   build.bat --mingw            Build with MinGW
echo.
exit /b 0
