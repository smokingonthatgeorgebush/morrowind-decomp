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

class InputController {
public:
    void FUN_00406920();                         // flushes buffered keyboard input
    int ReadButtonPressed(DWORD* pdwButton);     // 0x00406950: 1 pressed, 2 released, 0 nothing

    int m_iUnknown00;                            // +0x00
    void* m_pDirectInput;                        // +0x04: IDirectInput8A
    DirectInputDevice8** m_appGamepads[8];       // +0x08
    DirectInputDevice8* m_pKeyboard;             // +0x28
    DirectInputDevice8* m_pMouse;                // +0x2C
};
MW_ASSERT_OFFSET(InputController, m_pKeyboard, 0x28);

#endif // GAME_INPUT_CONTROLLER_H
