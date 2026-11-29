#include "window.hpp"
#include <array>
#include <cmath>

namespace {
constexpr int Left = 88;
constexpr int Right = 824;
constexpr int Top = 110;
constexpr int Bottom = 424;
constexpr COLORREF Ink = RGB(29, 48, 66);
constexpr COLORREF Grid = RGB(207, 221, 231);
constexpr COLORREF Gap = RGB(232, 239, 245);
constexpr COLORREF Curve = RGB(0, 112, 132);

int ScreenX(double x)
{
    return Left + static_cast<int>(std::lround(x * (Right - Left) / 3.0));
}

int ScreenY(double y)
{
    return Bottom - static_cast<int>(std::lround(y * (Bottom - Top) / 1.5));
}

double Radicand(double x)
{
    return std::sin(2.0 * x) + std::cos(x * x);
}

double FindRoot(double left, double right)
{
    double leftValue = Radicand(left);
    for (int iteration = 0; iteration < 60; ++iteration) {
        const double middle = (left + right) / 2.0;
        const double middleValue = Radicand(middle);
        if ((leftValue <= 0.0 && middleValue <= 0.0) ||
            (leftValue >= 0.0 && middleValue >= 0.0)) {
            left = middle;
            leftValue = middleValue;
        } else {
            right = middle;
        }
    }
    return (left + right) / 2.0;
}

void DrawBranch(HDC dc, double start, double end)
{
    constexpr int Samples = 400;
    std::array<POINT, Samples + 1> points{};
    for (int i = 0; i <= Samples; ++i) {
        const double x = start + (end - start) * i / Samples;
        const double radicand = Radicand(x);
        const double y = std::sqrt(std::max(0.0, radicand));
        points[i] = {ScreenX(x), ScreenY(y)};
    }
    Polyline(dc, points.data(), static_cast<int>(points.size()));
}

void DrawGraph(HDC dc)
{
    const double firstZero = FindRoot(1.3, 1.5);
    const double secondZero = FindRoot(2.3, 2.5);
    const double thirdZero = FindRoot(2.5, 2.7);

    Box(dc, 0, 0, CanvasWidth, CanvasHeight, RGB(255, 255, 255));
    Box(dc, ScreenX(firstZero), Top, ScreenX(secondZero), Bottom, Gap);
    Box(dc, ScreenX(thirdZero), Top, Right, Bottom, Gap);
    SelectObject(dc, GetStockObject(DC_PEN));
    SetDCPenColor(dc, Grid);
    for (int i = 0; i <= 6; ++i) {
        const int x = ScreenX(i * 0.5);
        const int y = ScreenY(i * 0.25);
        Line(dc, x, Top, x, Bottom);
        Line(dc, Left, y, Right, y);
    }

    SetDCPenColor(dc, Ink);
    Line(dc, Left, Bottom, Right + 21, Bottom);
    Line(dc, Right + 21, Bottom, Right + 13, Bottom - 4);
    Line(dc, Right + 21, Bottom, Right + 13, Bottom + 4);
    Line(dc, Left, Bottom, Left, Top - 12);
    Line(dc, Left, Top - 12, Left - 4, Top - 4);
    Line(dc, Left, Top - 12, Left + 4, Top - 4);

    HFONT font = CreateFontW(-18, 0, 0, 0, FW_NORMAL, FALSE, FALSE, FALSE,
        DEFAULT_CHARSET, 0, 0, CLEARTYPE_QUALITY, 0, L"Segoe UI");
    HGDIOBJ oldFont = font ? SelectObject(dc, font) : nullptr;
    SetTextColor(dc, Ink);
    Text(dc, Left, 23, L"Графік функції  y = √(sin(2x) + cos(x²))");
    Text(dc, Left, 52, L"Заданий проміжок  0 ≤ x ≤ 3");
    Text(dc, Right + 29, Bottom - 12, L"x");
    Text(dc, Left - 5, Top - 39, L"y");

    const wchar_t* xLabels[] = {L"0", L"0,5", L"1", L"1,5", L"2", L"2,5", L"3"};
    const wchar_t* yLabels[] = {L"0,25", L"0,5", L"0,75", L"1", L"1,25", L"1,5"};
    for (int i = 0; i <= 6; ++i) {
        const int x = ScreenX(i * 0.5);
        Line(dc, x, Bottom - 4, x, Bottom + 5);
        SetTextAlign(dc, TA_CENTER | TA_TOP);
        Text(dc, x, Bottom + 10, xLabels[i]);
        if (i > 0) {
            const int y = ScreenY(i * 0.25);
            Line(dc, Left - 5, y, Left + 4, y);
            SetTextAlign(dc, TA_RIGHT | TA_TOP);
            Text(dc, Left - 11, y - 11, yLabels[i - 1]);
        }
    }

    HPEN curvePen = CreatePen(PS_SOLID, 3, Curve);
    HGDIOBJ oldPen = curvePen ? SelectObject(dc, curvePen) : nullptr;
    SetDCPenColor(dc, Curve);
    DrawBranch(dc, 0.0, firstZero);
    DrawBranch(dc, secondZero, thirdZero);
    Line(dc, Left, 489, Left + 30, 489);
    if (oldPen) {
        SelectObject(dc, oldPen);
    }
    if (curvePen) {
        DeleteObject(curvePen);
    }

    SetTextAlign(dc, TA_LEFT | TA_TOP);
    Text(dc, Left + 41, 477, L"Графік функції");
    Box(dc, 309, 480, 338, 497, Gap);
    Text(dc, 349, 477, L"Ділянки без дійсних значень");
    if (oldFont) {
        SelectObject(dc, oldFont);
    }
    if (font) {
        DeleteObject(font);
    }
}

LRESULT CALLBACK WndProc(HWND window, UINT message, WPARAM wParam, LPARAM lParam)
{
    switch (message) {
    case WM_PAINT:
        PaintWindow(window, DrawGraph);
        return 0;
    case WM_SIZE:
        InvalidateRect(window, nullptr, FALSE);
        return 0;
    case WM_DESTROY:
        PostQuitMessage(0);
        return 0;
    }
    return DefWindowProcW(window, message, wParam, lParam);
}
}

int WINAPI WinMain(HINSTANCE instance, HINSTANCE, LPSTR, int show)
{
    return RunWindow(instance, show, WndProc, L"Lab2Graph", L"Завдання 1. Графік функції");
}
