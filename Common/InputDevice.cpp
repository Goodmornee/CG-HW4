#include "InputDevice.h"
#include <cstdlib>

bool InputDevice::Initialize(HWND hwnd)
{
    hWnd = hwnd;
    RAWINPUTDEVICE devices[] =
    {
        { 0x01, 0x06, 0, hWnd },
        { 0x01, 0x02, 0, hWnd }
    };
    return RegisterRawInputDevices(devices, _countof(devices), sizeof(RAWINPUTDEVICE)) != FALSE;
}

void InputDevice::ProcessInput(HRAWINPUT input)
{
    UINT dwSize = 0;
    if (GetRawInputData(input, RID_INPUT, nullptr, &dwSize, sizeof(RAWINPUTHEADER)) != 0)
        return;

    LPBYTE lpb = new BYTE[dwSize];
    if (GetRawInputData(input, RID_INPUT, lpb, &dwSize, sizeof(RAWINPUTHEADER)) == dwSize)
    {
        RAWINPUT* raw = reinterpret_cast<RAWINPUT*>(lpb);
        if (raw->header.dwType == RIM_TYPEKEYBOARD)
            OnKeyDown(raw->data.keyboard);
        else if (raw->header.dwType == RIM_TYPEMOUSE)
            OnMouseMove(raw->data.mouse);
    }
    delete[] lpb;
}

void InputDevice::OnKeyDown(const RAWKEYBOARD& keyboard)
{
    if (keyboard.VKey >= 255)
        return;

    if (keyboard.Flags & RI_KEY_BREAK)
        RemovePressedKey(keyboard.VKey);
    else
        AddPressedKey(keyboard.VKey);
}

void InputDevice::OnMouseMove(const RAWMOUSE& mouse)
{
    GetCursorPos(&MousePosition);
    ScreenToClient(hWnd, &MousePosition);
    MouseOffset = { mouse.lLastX, mouse.lLastY };
    if (mouse.usButtonFlags & RI_MOUSE_WHEEL)
        MouseWheelDelta += (SHORT)mouse.usButtonData;

    if (mouse.usButtonFlags & RI_MOUSE_LEFT_BUTTON_DOWN) AddPressedKey(VK_LBUTTON);
    if (mouse.usButtonFlags & RI_MOUSE_LEFT_BUTTON_UP) RemovePressedKey(VK_LBUTTON);
    if (mouse.usButtonFlags & RI_MOUSE_RIGHT_BUTTON_DOWN) AddPressedKey(VK_RBUTTON);
    if (mouse.usButtonFlags & RI_MOUSE_RIGHT_BUTTON_UP) RemovePressedKey(VK_RBUTTON);
    if (mouse.usButtonFlags & RI_MOUSE_MIDDLE_BUTTON_DOWN) AddPressedKey(VK_MBUTTON);
    if (mouse.usButtonFlags & RI_MOUSE_MIDDLE_BUTTON_UP) RemovePressedKey(VK_MBUTTON);
}

void InputDevice::AddPressedKey(UINT key)
{
    keys[key] = true;
}

void InputDevice::RemovePressedKey(UINT key)
{
    keys[key] = false;
}

bool InputDevice::IsKeyDown(UINT key) const
{
    return key < _countof(keys) && keys[key];
}

void InputDevice::Reset()
{
    ZeroMemory(keys, sizeof(keys));
    MouseOffset = {};
    MouseWheelDelta = 0;
}
