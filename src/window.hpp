#pragma once
#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <windows.h>
#include <algorithm>
#include <cwchar>

constexpr int CanvasWidth = 900;
constexpr int CanvasHeight = 540;

inline void Box(HDC dc, int left, int top, int right, int bottom, COLORREF color)
{
    RECT rect{left, top, right, bottom};
    SetDCBrushColor(dc, color);
    FillRect(dc, &rect, static_cast<HBRUSH>(GetStockObject(DC_BRUSH)));
}

inline void Line(HDC dc, int x1, int y1, int x2, int y2)
{
    MoveToEx(dc, x1, y1, nullptr);
    LineTo(dc, x2, y2);
}

inline void Text(HDC dc, int x, int y, const wchar_t* value)
{
    TextOutW(dc, x, y, value, static_cast<int>(std::wcslen(value)));
}

template <typename Draw>
void PaintWindow(HWND window, Draw draw)
{
    PAINTSTRUCT paint{};
    HDC dc = BeginPaint(window, &paint);
    RECT client{};
    GetClientRect(window, &client);
    const int width = client.right;
    const int height = client.bottom;

    if (dc && width > 0 && height > 0) {
        HDC buffer = CreateCompatibleDC(dc);
        HBITMAP bitmap = buffer ? CreateCompatibleBitmap(dc, width, height) : nullptr;
        HGDIOBJ previous = bitmap ? SelectObject(buffer, bitmap) : nullptr;
        HDC target = previous ? buffer : dc;
        const int saved = SaveDC(target);

        Box(target, 0, 0, width, height, RGB(233, 238, 242));
        const int scaledWidth = std::min(width, MulDiv(height, CanvasWidth, CanvasHeight));
        const int scaledHeight = std::min(height, MulDiv(width, CanvasHeight, CanvasWidth));
        if (scaledWidth > 0 && scaledHeight > 0 && saved != 0) {
            SetMapMode(target, MM_ANISOTROPIC);
            SetWindowExtEx(target, CanvasWidth, CanvasHeight, nullptr);
            SetViewportExtEx(target, scaledWidth, scaledHeight, nullptr);
            SetViewportOrgEx(target, (width - scaledWidth) / 2, (height - scaledHeight) / 2,
                             nullptr);
            SetBkMode(target, TRANSPARENT);
            draw(target);
        }
        if (saved != 0) {
            RestoreDC(target, saved);
        }

        if (previous) {
            BitBlt(dc, 0, 0, width, height, buffer, 0, 0, SRCCOPY);
            SelectObject(buffer, previous);
        }
        if (bitmap) {
            DeleteObject(bitmap);
        }
        if (buffer) {
            DeleteDC(buffer);
        }
    }
    EndPaint(window, &paint);
}

inline int RunWindow(HINSTANCE instance, int show, WNDPROC procedure,
                     const wchar_t* className, const wchar_t* title)
{
    WNDCLASSW windowClass{};
    windowClass.lpfnWndProc = procedure;
    windowClass.hInstance = instance;
    windowClass.hCursor = LoadCursor(nullptr, IDC_ARROW);
    windowClass.lpszClassName = className;
    if (!RegisterClassW(&windowClass)) {
        return 1;
    }

    constexpr DWORD style = WS_OVERLAPPEDWINDOW;
    RECT size{0, 0, CanvasWidth, CanvasHeight};
    AdjustWindowRect(&size, style, FALSE);
    HWND window = CreateWindowExW(0, className, title, style,
        CW_USEDEFAULT, CW_USEDEFAULT, size.right - size.left, size.bottom - size.top,
        nullptr, nullptr, instance, nullptr);
    if (!window) {
        return 1;
    }

    ShowWindow(window, show);
    UpdateWindow(window);

    MSG message{};
    BOOL result;
    while ((result = GetMessageW(&message, nullptr, 0, 0)) > 0) {
        TranslateMessage(&message);
        DispatchMessageW(&message);
    }
    return result == -1 ? 1 : static_cast<int>(message.wParam);
}
