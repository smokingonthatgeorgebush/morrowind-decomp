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
