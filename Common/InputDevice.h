#pragma once
#include <Windows.h>

class InputDevice
{
public:
    bool Initialize(HWND hwnd);
    void ProcessInput(HRAWINPUT input);
    bool IsKeyDown(UINT key) const;
    void Reset();

    POINT MousePosition = {};
    POINT MouseOffset = {};
    int MouseWheelDelta = 0;

private:
    void OnKeyDown(const RAWKEYBOARD& keyboard);
    void OnMouseMove(const RAWMOUSE& mouse);
    void AddPressedKey(UINT key);
    void RemovePressedKey(UINT key);

    HWND hWnd = nullptr;
    bool keys[256] = {};
};
