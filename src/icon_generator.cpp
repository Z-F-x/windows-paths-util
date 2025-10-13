#include "icon_generator.h"
#include <wingdi.h>

namespace windows_paths_util {

HICON icon_generator::create_from_character(
    const wchar_t* character,
    int size
) noexcept {
    if (character == nullptr || size <= 0) {
        return nullptr;
    }

    // Create device context
    HDC screen_dc = GetDC(nullptr);
    if (screen_dc == nullptr) {
        return nullptr;
    }

    // Create memory DC for drawing
    HDC mem_dc = CreateCompatibleDC(screen_dc);
    if (mem_dc == nullptr) {
        ReleaseDC(nullptr, screen_dc);
        return nullptr;
    }

    // Create bitmap for icon
    HBITMAP bitmap = CreateCompatibleBitmap(screen_dc, size, size);
    if (bitmap == nullptr) {
        DeleteDC(mem_dc);
        ReleaseDC(nullptr, screen_dc);
        return nullptr;
    }

    // Select bitmap into DC
    HBITMAP old_bitmap = static_cast<HBITMAP>(SelectObject(mem_dc, bitmap));

    // Fill background with dark color (#2d2d2d)
    RECT rect = { 0, 0, size, size };
    HBRUSH brush = CreateSolidBrush(RGB(45, 45, 45));
    FillRect(mem_dc, &rect, brush);
    DeleteObject(brush);

    // Set up font for rendering the character
    int font_size = static_cast<int>(size * 0.7);
    HFONT font = CreateFontW(
        font_size,                      // Height
        0,                              // Width (auto)
        0,                              // Escapement
        0,                              // Orientation
        FW_NORMAL,                      // Weight
        FALSE,                          // Italic
        FALSE,                          // Underline
        FALSE,                          // StrikeOut
        DEFAULT_CHARSET,                // CharSet
        OUT_DEFAULT_PRECIS,             // OutputPrecision
        CLIP_DEFAULT_PRECIS,            // ClipPrecision
        DEFAULT_QUALITY,                // Quality
        DEFAULT_PITCH | FF_DONTCARE,    // PitchAndFamily
        L"Segoe UI Emoji"               // FaceName - supports emojis
    );

    if (font != nullptr) {
        HFONT old_font = static_cast<HFONT>(SelectObject(mem_dc, font));

        // Set text rendering properties
        SetTextColor(mem_dc, RGB(255, 255, 255)); // White text
        SetBkMode(mem_dc, TRANSPARENT);

        // Calculate text position for centering
        SIZE text_size{};
        GetTextExtentPoint32W(mem_dc, character, static_cast<int>(wcslen(character)), &text_size);

        int x = (size - text_size.cx) / 2;
        int y = (size - text_size.cy) / 2;

        // Draw the character
        TextOutW(mem_dc, x, y, character, static_cast<int>(wcslen(character)));

        SelectObject(mem_dc, old_font);
        DeleteObject(font);
    }

    // Create mask bitmap (monochrome)
    HBITMAP mask = CreateBitmap(size, size, 1, 1, nullptr);
    if (mask == nullptr) {
        SelectObject(mem_dc, old_bitmap);
        DeleteObject(bitmap);
        DeleteDC(mem_dc);
        ReleaseDC(nullptr, screen_dc);
        return nullptr;
    }

    // Create icon from bitmaps
    ICONINFO icon_info{};
    icon_info.fIcon = TRUE;
    icon_info.xHotspot = 0;
    icon_info.yHotspot = 0;
    icon_info.hbmMask = mask;
    icon_info.hbmColor = bitmap;

    HICON icon = CreateIconIndirect(&icon_info);

    // Cleanup
    SelectObject(mem_dc, old_bitmap);
    DeleteObject(bitmap);
    DeleteObject(mask);
    DeleteDC(mem_dc);
    ReleaseDC(nullptr, screen_dc);

    return icon;
}

} // namespace windows_paths_util
