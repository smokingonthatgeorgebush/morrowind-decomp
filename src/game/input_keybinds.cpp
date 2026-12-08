// InputController::KeybindTest.
#include <game/input_controller.h>

static inline int TestBoth(InputController* pInput, int iAction, int iTransition) {
    if (pInput->TestBinding(pInput->m_akBindings[iAction].m_kFirst, iTransition) || pInput->TestBinding(pInput->m_akBindings[iAction].m_kSecond, iTransition)) return 1;
    return 0;
}

int InputController::KeybindTest(int iAction, int iTransition) {
    if (iAction < 34) {
        if (m_iUnknown18F0) {
            return TestBoth(this, iAction, iTransition);
        }
        return TestBinding(m_akBindings[iAction].m_kFirst, iTransition);
    }
    switch (iAction) {
    default: return 0;
    case 36: return TestKey(0xB7, 2);
    case 35: return TestKey(0x29, 2);
    case 34: return TestKey(1, 2);
    }
}
