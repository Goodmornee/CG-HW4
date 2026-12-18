#pragma once
#include <Windows.h>

class D3DApp;

class DisplayWin32
{
public:
    bool InitWindow(HINSTANCE hInstance, D3DApp* gamePtr);

    HWND hWnd = nullptr;
    int ClientWidth = 800;
    int ClientHeight = 600;

private:
    static LRESULT CALLBACK WndProc(HWND hwnd, UINT umessage, WPARAM wparam, LPARAM lparam);
};
