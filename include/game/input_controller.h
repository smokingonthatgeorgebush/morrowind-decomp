// TES3::InputController: DirectInput 8 keyboard, mouse and gamepads (MWSE
// layout, as far as declared).
#ifndef GAME_INPUT_CONTROLLER_H
#define GAME_INPUT_CONTROLLER_H

#include <windows.h>
#include <mw/common.h>

// DirectInput 8's DIDEVICEOBJECTDATA; VC6's SDK predates DirectInput 8.
struct DirectInputObjectData8 {
    DWORD dwOfs;
    DWORD dwData;
    DWORD dwTimeStamp;
    DWORD dwSequence;
    UINT_PTR uAppData;
};

// IDirectInputDevice8A, up to GetDeviceData.
class DirectInputDevice8 {
public:
    virtual HRESULT __stdcall QueryInterface(REFIID riid, void** ppvObject);   // 0x00
    virtual ULONG __stdcall AddRef();                                         // 0x04
    virtual ULONG __stdcall Release();                                        // 0x08
    virtual HRESULT __stdcall GetCapabilities(void* pCaps);                   // 0x0C
    virtual HRESULT __stdcall EnumObjects(void* pCallback, void* pRef, DWORD dwFlags);   // 0x10
    virtual HRESULT __stdcall GetProperty(REFGUID rguidProp, void* pHeader);  // 0x14
    virtual HRESULT __stdcall SetProperty(REFGUID rguidProp, const void* pHeader);   // 0x18
    virtual HRESULT __stdcall Acquire();                                      // 0x1C
    virtual HRESULT __stdcall Unacquire();                                    // 0x20
    virtual HRESULT __stdcall GetDeviceState(DWORD cbData, void* pvData);     // 0x24
    virtual HRESULT __stdcall GetDeviceData(DWORD cbObjectData, DirectInputObjectData8* rgdod, DWORD* pdwInOut, DWORD dwFlags);   // 0x28
};

// The two key or button bindings of one game action. Working names.
struct InputCode {
    int m_iCode;        // +0x00
    int m_iDevice;      // +0x04
};
struct InputBinding {
    InputCode m_kFirst;     // +0x00
    InputCode m_kSecond;    // +0x08
};

// DirectInput's DIJOYSTATE, and the last two reads of one gamepad.
struct JoystickState {
    int m_aiAxes[6];                    // +0x00: X, Y, Z, then the rotations
    int m_aiSliders[2];                 // +0x18
    DWORD m_adwPov[4];                  // +0x20
    unsigned char m_aucButtons[32];     // +0x30: bit 7 set while held
};
struct JoystickStates {
    JoystickState m_kCurrent;           // +0x00
    JoystickState m_kPrevious;          // +0x50
};

// IDirectInput8A, up to EnumDevices.
class DirectInput8 {
public:
    virtual HRESULT __stdcall QueryInterface(REFIID riid, void** ppvObject);   // 0x00
    virtual ULONG __stdcall AddRef();                                         // 0x04
    virtual ULONG __stdcall Release();                                        // 0x08
    virtual HRESULT __stdcall CreateDevice(REFGUID rguid, DirectInputDevice8** ppDevice, void* pOuter);   // 0x0C
    virtual HRESULT __stdcall EnumDevices(DWORD dwType, BOOL (__stdcall* pfnCallback)(const void*, void*), void* pRef, DWORD dwFlags);   // 0x10
};

class InputController {
public:
    void SetUseJoystick(int iUse);               // 0x004078b0: working name
    const char* GetBindingName(int iAction, int iUnknown);   // 0x00407260: working name
    // Working names.
    int KeybindTest(int iAction, int iTransition);      // 0x00406f40
    // Where an action has the given key or button as its first binding, moves the second into its place. Working name.
    void PromoteSecondBinding(int iDevice, int iCode);   // 0x00407610
    // Binds a key or button to an action: a keyboard or mouse code becomes the first binding, a gamepad one the second. Working name.
    void SetBinding(int iAction, int iDevice, int iCode);   // 0x00407720
    int GetUnknown1AF4(int iIndex);               // 0x00406a50: working name
    int TestBinding(InputCode kCode, int iTransition);   // 0x00406dc0
    int TestKey(int iScanCode, int iTransition);        // 0x00406c30
    // Transition 1: held; 2: pressed this frame; 3: released; 4: changed.
    int TestJoystickButton(int iJoystick, int iButton, int iTransition);   // 0x004067f0: working name
    int GetJoystickAxis(int iJoystick, int iAxis);      // 0x00406780: working name; axes count from 1
    void FlushKeyboardInput();                         // flushes buffered keyboard input
    int ReadButtonPressed(DWORD* pdwButton);     // 0x00406950: 1 pressed, 2 released, 0 nothing

    int m_iUnknown00;                            // +0x00
    DirectInput8* m_pDirectInput;                // +0x04
    DirectInputDevice8* m_appGamepads[8];         // +0x08
    DirectInputDevice8* m_pKeyboard;             // +0x28
    DirectInputDevice8* m_pMouse;                // +0x2C
    JoystickStates m_akJoysticks[8];             // +0x30
    char m_pad530[0x18F0 - 0x530];
    int m_iUnknown18F0;                          // +0x18F0: set, both bindings count
    unsigned char m_aucKeys[256];                // +0x18F4: keyboard state, bit 7 set while held
    unsigned char m_aucPreviousKeys[256];        // +0x19F4
    int m_aiUnknown1AF4[3];                      // +0x1AF4: indexed 1 to 3 by GetUnknown1AF4 (working name)
    char m_pad1B00[0x1B3C - 0x1B00];
    InputBinding m_akBindings[34];               // +0x1B3C
};
MW_ASSERT_OFFSET(InputController, m_pKeyboard, 0x28);

#endif // GAME_INPUT_CONTROLLER_H
