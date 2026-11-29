#include "window.hpp"
#include <initializer_list>

namespace {
void Oval(HDC dc, int left, int top, int right, int bottom, COLORREF fill)
{
    SetDCBrushColor(dc, fill);
    Ellipse(dc, left, top, right, bottom);
}

void Shape(HDC dc, COLORREF fill, std::initializer_list<POINT> points)
{
    SetDCBrushColor(dc, fill);
    Polygon(dc, points.begin(), static_cast<int>(points.size()));
}

class Sun {
public:
    void Draw(HDC dc, int x, int y, bool dusk) const
    {
        Oval(dc, x - 72, y - 72, x + 72, y + 72,
             dusk ? RGB(97, 91, 130) : RGB(209, 235, 230));
        Oval(dc, x - 57, y - 57, x + 57, y + 57,
             dusk ? RGB(153, 114, 143) : RGB(239, 241, 208));
        Oval(dc, x - 44, y - 44, x + 44, y + 44,
             dusk ? RGB(255, 177, 126) : RGB(255, 214, 120));
    }
};

class Cloud {
public:
    void Draw(HDC dc, int x, int y, int scale, bool dusk) const
    {
        const auto sx = [=](int offset) { return x + offset * scale / 100; };
        const auto sy = [=](int offset) { return y + offset * scale / 100; };
        const COLORREF shade = dusk ? RGB(130, 135, 165) : RGB(218, 236, 241);
        const COLORREF light = dusk ? RGB(166, 164, 189) : RGB(252, 253, 246);

        Oval(dc, sx(0), sy(23), sx(142), sy(61), shade);
        Oval(dc, sx(16), sy(16), sx(71), sy(52), light);
        Oval(dc, sx(41), sy(0), sx(108), sy(54), light);
        Oval(dc, sx(83), sy(17), sx(140), sy(53), light);
        Oval(dc, sx(3), sy(30), sx(141), sy(55), light);
    }
};

class Flower {
public:
    void Draw(HDC dc, int x, int y, int height, COLORREF petals, bool dusk) const
    {
        const COLORREF stem = dusk ? RGB(86, 155, 128) : RGB(36, 105, 86);
        const int top = y - height;
        Box(dc, x - 2, top, x + 2, y, stem);
        Oval(dc, x - 18, y - 19, x, y - 9, stem);
        Oval(dc, x, y - 24, x + 17, y - 13, stem);
        Oval(dc, x - 8, top - 17, x + 8, top + 2, petals);
        Oval(dc, x - 17, top - 7, x + 2, top + 9, petals);
        Oval(dc, x - 2, top - 7, x + 17, top + 9, petals);
        Oval(dc, x - 8, top, x + 8, top + 18, petals);
        Oval(dc, x - 6, top - 6, x + 6, top + 6, RGB(251, 206, 117));
    }
};

class Lighthouse {
public:
    void Draw(HDC dc, int x, int y, bool dusk) const
    {
        const COLORREF red = RGB(188, 78, 67);
        const COLORREF deepRed = RGB(145, 51, 54);
        const COLORREF dark = RGB(36, 58, 72);
        const COLORREF glass = dusk ? RGB(255, 220, 124) : RGB(178, 225, 228);

        if (dusk) {
            Shape(dc, RGB(115, 109, 135), {{x + 14, y - 223}, {CanvasWidth, 41},
                                           {CanvasWidth, 106}, {x + 14, y - 204}});
            Shape(dc, RGB(175, 147, 147), {{x + 14, y - 220}, {CanvasWidth, 62},
                                           {CanvasWidth, 84}, {x + 14, y - 208}});
        }

        Oval(dc, x - 84, y - 10, x + 102, y + 17,
             dusk ? RGB(24, 67, 66) : RGB(94, 158, 126));
        Shape(dc, RGB(247, 235, 209), {{x - 34, y - 186}, {x + 34, y - 186},
                                      {x + 51, y}, {x - 51, y}});
        Shape(dc, RGB(219, 196, 167), {{x + 13, y - 186}, {x + 34, y - 186},
                                      {x + 51, y}, {x + 32, y}});
        Shape(dc, red, {{x - 37, y - 150}, {x + 37, y - 150},
                        {x + 41, y - 112}, {x - 41, y - 112}});
        Shape(dc, red, {{x - 44, y - 77}, {x + 44, y - 77},
                        {x + 48, y - 38}, {x - 48, y - 38}});
        Shape(dc, deepRed, {{x + 17, y - 150}, {x + 37, y - 150},
                            {x + 41, y - 112}, {x + 21, y - 112}});
        Shape(dc, deepRed, {{x + 24, y - 77}, {x + 44, y - 77},
                            {x + 48, y - 38}, {x + 28, y - 38}});
        Box(dc, x - 6, y - 106, x + 6, y - 87, dark);
        Oval(dc, x - 13, y - 35, x + 13, y - 11, dark);
        Box(dc, x - 13, y - 24, x + 13, y, dark);
        Box(dc, x - 57, y - 5, x + 57, y + 5, deepRed);

        Box(dc, x - 29, y - 239, x + 29, y - 188, dark);
        Box(dc, x - 24, y - 233, x + 24, y - 193, glass);
        Box(dc, x - 2, y - 233, x + 2, y - 193, dark);
        Shape(dc, red, {{x - 42, y - 237}, {x, y - 267}, {x + 42, y - 237}});
        Box(dc, x - 43, y - 239, x + 43, y - 234, deepRed);
        Box(dc, x - 2, y - 275, x + 2, y - 263, dark);
        for (int offset = -47; offset <= 47; offset += 19) {
            Box(dc, x + offset, y - 201, x + offset + 3, y - 184, dark);
        }
        Box(dc, x - 48, y - 201, x + 50, y - 198, dark);
        Box(dc, x - 49, y - 187, x + 50, y - 178, deepRed);
    }
};

void DrawScene(HDC dc, bool dusk)
{
    SelectObject(dc, GetStockObject(DC_BRUSH));
    SelectObject(dc, GetStockObject(NULL_PEN));
    Box(dc, 0, 0, CanvasWidth, CanvasHeight, dusk ? RGB(66, 76, 119) : RGB(176, 222, 236));
    Box(dc, 0, 204, CanvasWidth, 394, dusk ? RGB(82, 91, 131) : RGB(192, 228, 235));
    Box(dc, 0, 272, CanvasWidth, 394, dusk ? RGB(103, 108, 143) : RGB(211, 237, 232));

    const Cloud cloud;
    cloud.Draw(dc, 66, 117, 100, dusk);
    cloud.Draw(dc, 434, 71, 89, dusk);
    cloud.Draw(dc, 538, 192, 65, dusk);
    Sun{}.Draw(dc, 730, dusk ? 191 : 115, dusk);

    Shape(dc, dusk ? RGB(53, 111, 108) : RGB(129, 186, 156),
          {{0, 334}, {161, 298}, {313, 314}, {454, 342}, {643, 297},
           {789, 307}, {900, 333}, {900, 481}, {0, 481}});
    Shape(dc, dusk ? RGB(39, 91, 88) : RGB(95, 165, 132),
          {{0, 367}, {178, 331}, {347, 346}, {531, 373}, {724, 339},
           {900, 363}, {900, 481}, {0, 481}});
    Shape(dc, dusk ? RGB(31, 78, 75) : RGB(76, 146, 115),
          {{0, 405}, {206, 397}, {423, 428}, {659, 402}, {900, 413}, {900, 481}, {0, 481}});

    Lighthouse{}.Draw(dc, 296, 378, dusk);
    const Flower flower;
    flower.Draw(dc, 101, 443, 42, RGB(242, 160, 169), dusk);
    flower.Draw(dc, 148, 464, 53, RGB(255, 236, 193), dusk);
    flower.Draw(dc, 607, 464, 48, RGB(250, 190, 140), dusk);
    flower.Draw(dc, 658, 446, 51, RGB(242, 160, 169), dusk);
    flower.Draw(dc, 788, 459, 39, RGB(255, 236, 193), dusk);

    Box(dc, 0, 481, CanvasWidth, CanvasHeight, dusk ? RGB(29, 44, 67) : RGB(245, 248, 240));
    HFONT font = CreateFontW(-19, 0, 0, 0, FW_NORMAL, FALSE, FALSE, FALSE,
        DEFAULT_CHARSET, 0, 0, CLEARTYPE_QUALITY, 0, L"Segoe UI");
    HGDIOBJ oldFont = font ? SelectObject(dc, font) : nullptr;
    SetTextColor(dc, dusk ? RGB(223, 233, 240) : RGB(28, 63, 74));
    Text(dc, 26, 498, dusk ? L"Вечір" : L"День");
    Text(dc, 137, 498, L"Пробіл або клацання змінюють освітлення");
    SetTextAlign(dc, TA_RIGHT | TA_TOP);
    Text(dc, 872, 498, L"Esc закриває вікно");
    if (oldFont) {
        SelectObject(dc, oldFont);
    }
    if (font) {
        DeleteObject(font);
    }
}

LRESULT CALLBACK WndProc(HWND window, UINT message, WPARAM wParam, LPARAM lParam)
{
    static bool dusk = false;
    switch (message) {
    case WM_PAINT:
        PaintWindow(window, [](HDC dc) { DrawScene(dc, dusk); });
        return 0;
    case WM_KEYDOWN:
        if (wParam == VK_ESCAPE) {
            DestroyWindow(window);
        } else if (wParam == VK_SPACE && (lParam & (1L << 30)) == 0) {
            dusk = !dusk;
            InvalidateRect(window, nullptr, FALSE);
        }
        return 0;
    case WM_LBUTTONDOWN:
        dusk = !dusk;
        InvalidateRect(window, nullptr, FALSE);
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
    return RunWindow(instance, show, WndProc, L"Lab2Lighthouse", L"Завдання 2. Маяк");
}
