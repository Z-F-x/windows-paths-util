cmake_minimum_required(VERSION 3.20)

project(windows-paths-util
    VERSION 1.0.0
    DESCRIPTION "Modern C++ Windows Paths Utility"
    LANGUAGES CXX
)

# Require C++20
set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

# Output directories
set(CMAKE_RUNTIME_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/bin)
set(CMAKE_LIBRARY_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/lib)
set(CMAKE_ARCHIVE_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/lib)

# Compiler-specific options following C++ Core Guidelines
if(MSVC)
    add_compile_options(
        /W4                 # Warning level 4
        /WX                 # Treat warnings as errors
        /permissive-        # Standards conformance mode
        /Zc:__cplusplus     # Enable correct __cplusplus macro
        /Zc:inline          # Remove unreferenced code/data
        /Zc:throwingNew     # Assume operator new throws
        /analyze            # Enable static analysis
        /sdl                # Enable additional security checks
        /utf-8              # Set source and execution character sets to UTF-8
        /EHsc               # Enable C++ exception handling
        /DUNICODE           # Unicode build
        /D_UNICODE
    )

    # Additional warnings
    add_compile_options(
        /w14242 # Conversion, possible loss of data
        /w14254 # Operator shadowing
        /w14263 # Member function override
        /w14265 # Class has virtual functions but destructor is not virtual
        /w14287 # Unsigned/negative constant mismatch
        /we4289 # Loop control variable used outside loop scope
        /w14296 # Expression is always true/false
        /w14311 # Pointer truncation
        /w14545 # Expression before comma evaluates to a function missing an argument list
        /w14546 # Function call before comma missing argument list
        /w14547 # Operator before comma has no effect
        /w14549 # Operator before comma has no effect
        /w14555 # Expression has no effect
        /w14619 # Pragma warning: there is no warning number
        /w14640 # Thread-unsafe static member initialization
        /w14826 # Conversion is sign-extended
        /w14905 # Wide string literal cast
        /w14906 # String literal cast
        /w14928 # Illegal copy-initialization
    )

    # Link options
    add_link_options(
        /SUBSYSTEM:WINDOWS
        /ENTRY:wWinMainCRTStartup
    )
elseif(CMAKE_CXX_COMPILER_ID MATCHES "GNU|Clang")
    add_compile_options(
        -Wall
        -Wextra
        -Wpedantic
        -Werror
        -Wconversion
        -Wsign-conversion
        -Wshadow
        -Wnon-virtual-dtor
        -Wold-style-cast
        -Wcast-align
        -Wunused
        -Woverloaded-virtual
        -Wnull-dereference
        -Wdouble-promotion
        -Wformat=2
    )

    if(CMAKE_CXX_COMPILER_ID MATCHES "GNU")
        add_compile_options(
            -Wmisleading-indentation
            -Wduplicated-cond
            -Wduplicated-branches
            -Wlogical-op
            -Wuseless-cast
        )
    endif()

    add_link_options(
        -municode
        -mwindows
        -static-libgcc
        -static-libstdc++
    )
endif()

# Library: windows-paths-util-lib
add_library(windows-paths-util-lib STATIC
    src/windows_wrappers.cpp
    src/clipboard_manager.cpp
    src/theme_manager.cpp
    src/persistence_manager.cpp
    src/icon_generator.cpp
    src/dialog_manager.cpp
    src/dialog_manager/registration.cpp
    src/dialog_manager/dialog_proc.cpp
    src/dialog_manager/dialog_show.cpp
    src/list_view_manager.cpp
    src/main_window.cpp
    src/main_window/initialization.cpp
    src/main_window/window_class.cpp
    src/main_window/window_creation.cpp
    src/main_window/controls.cpp
    src/main_window/message_handlers.cpp
    src/main_window/button_handlers.cpp
    src/main_window/drawing.cpp
)

target_include_directories(windows-paths-util-lib
    PUBLIC
        ${CMAKE_CURRENT_SOURCE_DIR}/include
)

target_link_libraries(windows-paths-util-lib
    PUBLIC
        comctl32
        shell32
        user32
        gdi32
        advapi32
        dwmapi
        uxtheme
)

# Executable: FolderWindow
add_executable(FolderWindow WIN32
    src/main.cpp
)

target_link_libraries(FolderWindow
    PRIVATE
        windows-paths-util-lib
)

# Set output name
set_target_properties(FolderWindow PROPERTIES
    OUTPUT_NAME "FolderWindow"
)

# Add manifest for Windows Common Controls v6
if(MSVC)
    set_property(TARGET FolderWindow PROPERTY
        VS_DPI_AWARE "PerMonitor"
    )
endif()

# Enable testing
enable_testing()

# Installation rules
install(TARGETS FolderWindow
    RUNTIME DESTINATION bin
)

install(DIRECTORY include/
    DESTINATION include
    FILES_MATCHING PATTERN "*.h"
)

# CPack configuration
set(CPACK_PACKAGE_NAME "WindowsPathsUtil")
set(CPACK_PACKAGE_VERSION_MAJOR ${PROJECT_VERSION_MAJOR})
set(CPACK_PACKAGE_VERSION_MINOR ${PROJECT_VERSION_MINOR})
set(CPACK_PACKAGE_VERSION_PATCH ${PROJECT_VERSION_PATCH})
set(CPACK_PACKAGE_DESCRIPTION_SUMMARY ${PROJECT_DESCRIPTION})
set(CPACK_RESOURCE_FILE_LICENSE "${CMAKE_CURRENT_SOURCE_DIR}/docs/CppCoreGuidelines/LICENSE")

include(CPack)
