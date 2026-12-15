// InputController: editing the key bindings.
#include <game/input_controller.h>

void InputController::PromoteSecondBinding(int iDevice, int iCode) {
    for (int i = 0; i < 34; i++) {
        if (m_akBindings[i].m_kFirst.m_iCode == iCode && m_akBindings[i].m_kFirst.m_iDevice == iDevice) {
            m_akBindings[i].m_kFirst.m_iCode = m_akBindings[i].m_kSecond.m_iCode;
            m_akBindings[i].m_kFirst.m_iDevice = m_akBindings[i].m_kSecond.m_iDevice;
            m_akBindings[i].m_kSecond.m_iDevice = -1;
            m_akBindings[i].m_kSecond.m_iCode = -1;
        }
    }
}

void InputController::SetBinding(int iAction, int iDevice, int iCode) {
    if (iDevice == 0 && (iCode == 0xB7 || iCode == 1 || iCode == 0x29)) return;
    PromoteSecondBinding(iDevice, iCode);
    if (iDevice <= 1) {
        m_akBindings[iAction].m_kFirst.m_iDevice = iDevice;
        m_akBindings[iAction].m_kFirst.m_iCode = iCode;
    } else {
        m_akBindings[iAction].m_kSecond.m_iDevice = iDevice;
        m_akBindings[iAction].m_kSecond.m_iCode = iCode;
    }
}

int InputController::GetUnknown1AF4(int iIndex) {
    switch (iIndex) {
    case 1: return m_aiUnknown1AF4[0];
    case 2: return m_aiUnknown1AF4[1];
    case 3: return m_aiUnknown1AF4[2];
    }
    return 0;
}
