#include "DisplayWin32.h"
#include "d3dApp.h"

bool DisplayWin32::InitWindow(HINSTANCE hInstance, D3DApp* gamePtr)
{
    WNDCLASSEX wc = {};
    wc.cbSize = sizeof(WNDCLASSEX);
    wc.style = CS_HREDRAW | CS_VREDRAW;
    wc.lpfnWndProc = WndProc;
    wc.hInstance = hInstance;
    wc.hIcon = LoadIcon(nullptr, IDI_WINLOGO);
    wc.hCursor = LoadCursor(nullptr, IDC_ARROW);
    wc.hbrBackground = (HBRUSH)GetStockObject(BLACK_BRUSH);
    wc.lpszClassName = L"MyWindowClass";
    wc.hIconSm = wc.hIcon;

    if (!RegisterClassEx(&wc))
        return false;

    RECT windowRect = { 0, 0, ClientWidth, ClientHeight };
    AdjustWindowRect(&windowRect, WS_OVERLAPPEDWINDOW, FALSE);

    hWnd = CreateWindowEx(
        WS_EX_APPWINDOW,
        wc.lpszClassName,
        L"d3d App",
        WS_OVERLAPPEDWINDOW,
        CW_USEDEFAULT, CW_USEDEFAULT,
        windowRect.right - windowRect.left,
        windowRect.bottom - windowRect.top,
        nullptr, nullptr, hInstance, gamePtr);

    if (!hWnd)
        return false;

    ShowWindow(hWnd, SW_SHOW);
    UpdateWindow(hWnd);
    return true;
}

LRESULT CALLBACK DisplayWin32::WndProc(HWND hwnd, UINT umessage, WPARAM wparam, LPARAM lparam)
{
    if (umessage == WM_CREATE)
    {
        const auto* const createStruct = reinterpret_cast<CREATESTRUCT*>(lparam);
        SetWindowLongPtr(hwnd, GWLP_USERDATA, reinterpret_cast<LONG_PTR>(createStruct->lpCreateParams));
    }

    const LONG_PTR ptr = GetWindowLongPtr(hwnd, GWLP_USERDATA);
    D3DApp* app = reinterpret_cast<D3DApp*>(ptr);
    if (app)
        return app->MsgProc(hwnd, umessage, wparam, lparam);

    return DefWindowProc(hwnd, umessage, wparam, lparam);
}
