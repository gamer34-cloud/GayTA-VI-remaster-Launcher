#include <windows.h>
#include <cmath>
#include <ctime>

#pragma comment(lib, "gdi32.lib")
#pragma comment(lib, "user32.lib")

int main() {
    srand(static_cast<unsigned int>(time(nullptr)));

    int width = GetSystemMetrics(SM_CXSCREEN);
    int height = GetSystemMetrics(SM_CYSCREEN);
    HDC hdcScreen = GetDC(nullptr);
    HDC hdcMem = CreateCompatibleDC(hdcScreen);
    HBITMAP hbmMem = CreateCompatibleBitmap(hdcScreen, width, height);
    SelectObject(hdcMem, hbmMem);
    BitBlt(hdcMem, 0, 0, width, height, hdcScreen, 0, 0, SRCCOPY);

    DWORD startTime = GetTickCount();
    int tick = 0;

    while (GetTickCount() - startTime < 15000) {
        if (GetAsyncKeyState(VK_ESCAPE) & 0x8000) {
            break;
        }

        int shrinkX = static_cast<int>(sin(tick * 0.1) * 15) + 12;
        int shrinkY = static_cast<int>(cos(tick * 0.1) * 15) + 12;

        StretchBlt(
            hdcMem,
            shrinkX, shrinkY,
            width - shrinkX * 2, height - shrinkY * 2,
            hdcMem,
            0, 0, width, height,
            SRCCOPY
        );
        int sliceY = rand() % height;
        int sliceHeight = 10 + (rand() % 40);
        int offsetX = (rand() % 41) - 20;
        DWORD rop = (tick % 8 == 0) ? NOTSRCCOPY : SRCINVERT;
        BitBlt(hdcMem, offsetX, sliceY, width, sliceHeight, hdcMem, 0, sliceY, rop);

        if (tick % 10 == 0) {
            HBRUSH neonBrush = CreateSolidBrush(RGB(255, 20, 147));
            SelectObject(hdcMem, neonBrush);
            PatBlt(hdcMem, 0, 0, width, 15, PATINVERT);
            PatBlt(hdcMem, 0, height - 15, width, 15, PATINVERT);
            DeleteObject(neonBrush);
        }
        BitBlt(hdcScreen, 0, 0, width, height, hdcMem, 0, 0, SRCCOPY);

        tick++;
        Sleep(25);
    }

    InvalidateRect(nullptr, nullptr, TRUE);
    UpdateWindow(GetDesktopWindow());

    DeleteObject(hbmMem);
    DeleteDC(hdcMem);
    ReleaseDC(nullptr, hdcScreen);

    return 0;
}
