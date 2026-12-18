// The keyboard character tables and the device object enumeration. Function
// names are working names.
#include <string.h>
#include <windows.h>
#include <game/input_controller.h>

extern "C" const GUID GUID_XAxis;                  // 0x0074b848
extern "C" const GUID GUID_YAxis;                  // 0x0074b838
extern "C" const GUID GUID_ZAxis;                  // 0x0074b828
extern "C" const GUID GUID_RxAxis;                 // 0x0074b818
extern "C" const GUID GUID_RyAxis;                 // 0x0074b808
extern "C" const GUID GUID_RzAxis;                 // 0x0074b7f8

int GetGameLanguage();                             // 0x004678f0: working name

// For each language, the character of every scan code without and with Shift.
struct CharacterTable {
    unsigned char aucNormal[256];
    unsigned char aucShifted[256];
};
extern CharacterTable g_akCharacterTables[3];      // 0x00775148

// DirectInput's DIDEVICEOBJECTINSTANCE, as far as read.
struct DeviceObjectInstance {
    DWORD dwSize;
    GUID guidType;          // +0x04
    DWORD dwOfs;            // +0x14
    DWORD dwType;           // +0x18: bits 2 and 3 buttons, bits 8 up the number
};

// The axes (bits 0 to 5) and buttons a gamepad has.
struct JoystickObjects {
    DWORD dwAxes;
    DWORD dwButtons;
};

int __stdcall TranslateScanCode(int iScanCode, int iShift) {   // 0x004069b0
    if (iScanCode < 0 || iScanCode > 255) {
        return -1;
    }
    switch (GetGameLanguage()) {
    case 1:
        return iShift ? g_akCharacterTables[2].aucShifted[iScanCode] : g_akCharacterTables[2].aucNormal[iScanCode];
    case 2:
        return iShift ? g_akCharacterTables[1].aucShifted[iScanCode] : g_akCharacterTables[1].aucNormal[iScanCode];
    default:
        return iShift ? g_akCharacterTables[0].aucShifted[iScanCode] : g_akCharacterTables[0].aucNormal[iScanCode];
    }
}

BOOL __stdcall EnumJoystickObjectCallback(const DeviceObjectInstance* pObject, JoystickObjects* pObjects) {   // 0x004071b0
    if (!memcmp(&pObject->guidType, &GUID_XAxis, sizeof(GUID))) {
        pObjects->dwAxes |= 1;
    }
    if (!memcmp(&pObject->guidType, &GUID_YAxis, sizeof(GUID))) {
        pObjects->dwAxes |= 2;
    }
    if (!memcmp(&pObject->guidType, &GUID_ZAxis, sizeof(GUID))) {
        pObjects->dwAxes |= 4;
    }
    if (!memcmp(&pObject->guidType, &GUID_RxAxis, sizeof(GUID))) {
        pObjects->dwAxes |= 8;
    }
    if (!memcmp(&pObject->guidType, &GUID_RyAxis, sizeof(GUID))) {
        pObjects->dwAxes |= 16;
    }
    if (!memcmp(&pObject->guidType, &GUID_RzAxis, sizeof(GUID))) {
        pObjects->dwAxes |= 32;
    }
    if (((const BYTE*)&pObject->dwType)[0] & 0xC) {
        pObjects->dwButtons |= 1 << (pObject->dwType >> 8);
    }
    return TRUE;
}
