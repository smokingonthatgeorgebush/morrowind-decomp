// Tests on the last keyboard and gamepad reads. Function names are working names.
#include <string.h>
#include <game/input_controller.h>

BOOL __stdcall EnumJoystickCallback(const void* pDevice, void* pRef);   // 0x00407010: working name

int InputController::GetJoystickAxis(int iJoystick, int iAxis) {   // 0x00406780
    JoystickStates* pStates = &m_akJoysticks[iJoystick];
    switch (iAxis) {
    case 1:
        return pStates->m_kCurrent.m_aiAxes[0];
    case 2:
        return pStates->m_kCurrent.m_aiAxes[1];
    case 3:
        return pStates->m_kCurrent.m_aiAxes[2];
    case 4:
        return pStates->m_kCurrent.m_aiAxes[3];
    case 5:
        return pStates->m_kCurrent.m_aiAxes[4];
    case 6:
        return pStates->m_kCurrent.m_aiAxes[5];
    }
    return 0;
}

// NOT MATCHING YET (0x004067f0): the original adds the joystick offset to this
// and keeps 0x60 and 0xb0 as displacements; a pointer to the element folds the
// 0x30 into the address, and indexing in each case reloads the offset.
int InputController::TestJoystickButton(int iJoystick, int iButton, int iTransition) {   // 0x004067f0
    JoystickStates* pStates = m_akJoysticks + iJoystick;
    int iResult = 0;
    switch (iTransition) {
    case 1:
        if (pStates->m_kCurrent.m_aucButtons[iButton] & 0x80) {
            iResult = 1;
        }
        break;
    case 2:
        if (!(pStates->m_kPrevious.m_aucButtons[iButton] & 0x80) && (pStates->m_kCurrent.m_aucButtons[iButton] & 0x80)) {
            iResult = 1;
        }
        break;
    case 3:
        if (!(pStates->m_kCurrent.m_aucButtons[iButton] & 0x80) && (pStates->m_kPrevious.m_aucButtons[iButton] & 0x80)) {
            iResult = 1;
        }
        break;
    case 4:
        if ((pStates->m_kPrevious.m_aucButtons[iButton] ^ pStates->m_kCurrent.m_aucButtons[iButton]) & 0x80) {
            iResult = 1;
        }
        break;
    }
    return iResult;
}

int InputController::TestKey(int iScanCode, int iTransition) {   // 0x00406c30
    int iResult = 0;
    switch (iTransition) {
    case 1:
        if (m_aucKeys[iScanCode] & 0x80) {
            iResult = 1;
        }
        break;
    case 2:
        if (!(m_aucPreviousKeys[iScanCode] & 0x80) && (m_aucKeys[iScanCode] & 0x80)) {
            iResult = 1;
        }
        break;
    case 3:
        if (!(m_aucKeys[iScanCode] & 0x80) && (m_aucPreviousKeys[iScanCode] & 0x80)) {
            iResult = 1;
        }
        break;
    case 4:
        if ((m_aucPreviousKeys[iScanCode] ^ m_aucKeys[iScanCode]) & 0x80) {
            iResult = 1;
        }
        break;
    }
    return iResult;
}

void InputController::SetUseJoystick(int iUse) {   // 0x004078b0
    if ((char)iUse) {
        m_iUnknown00 |= 1;
        m_pDirectInput->EnumDevices(0, EnumJoystickCallback, this, 1);
    } else {
        for (int i = 0; i < m_iUnknown18F0; ++i) {
            m_appGamepads[i]->Unacquire();
            m_appGamepads[i]->Release();
        }
        m_iUnknown00 &= ~1;
        m_iUnknown18F0 = 0;
        memset(m_akJoysticks, 0, sizeof(m_akJoysticks));
    }
}
