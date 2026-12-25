// The menu input controller: keyboard input and repeat.
#include <game/input_controller.h>
#include <game/ui.h>
#include <game/world_controller.h>

void MenuInputController::FlushBufferedTextEvents() {
    g_pWorldController->m_pInputController->FlushKeyboardInput();
    m_iRepeatKeyCode = 0;
}

// SetPendingEvent as this file inlines it.
static inline void QueueEvent(int* piEvent, int iA, int iB, int iC, int iD) {
    piEvent[0] = iA;
    piEvent[1] = iB;
    piEvent[2] = iC;
    piEvent[3] = iD;
    piEvent[4] = 0;
    piEvent[5] = 0;
    piEvent[6] = 0;
    piEvent[7] = 0;
}

// NOT MATCHING YET (0x0058e8a0): the right size (283 bytes), registers only.
// The original keeps zero in ebx (xor ebx,ebx before ReadButtonPressed, and
// returns false with mov al,bl) and the key state in edi; ours swaps them,
// and the repeat block's stores follow. Tried: a bool result (constant
// folded, or spilled when set in the branches), declaration order and
// types for the key state, != 0 tests, and the helper's store order.
// The focus test inside each key condition and the inline QueueEvent
// fixed the size and the load order.
bool MenuInputController::KeyboardInput() {
    m_fRepeatKeyTimer += g_pWorldController->m_fDeltaTime;
    DWORD dwKey;
    int iPressed = g_pWorldController->m_pInputController->ReadButtonPressed(&dwKey);
    if (m_pTextInputFocus) {
        if (!iPressed && m_iRepeatKeyCode) {
            Element* pMenu = m_pTextInputFocus->GetTopLevelParent();
            if ((unsigned short)pMenu->GetProperty(UI_PROPERTY_REPEAT_KEYS, 0x10, 0, 0).m_iInteger == 0x80BD
                && m_fRepeatKeyTimer > 0.85f) {
            QueueEvent(m_aiEvent, 0x10, m_iRepeatKeyCode, 0, (int)m_pTextInputFocus);
            m_fRepeatKeyTimer = 0.8f;
            return true;
            }
        }
        if (!m_iRepeatKeyCode) m_fRepeatKeyTimer = 0.0f;
    }
    if (iPressed) {
        int iKey = TranslateKey(iPressed, dwKey);
        {
            if (m_pTextInputFocus && iKey == 0x80000008) {
                m_aiEvent[0] = 0x11;
                m_aiEvent[1] = iKey;
            } else if (m_pTextInputFocus && iKey) {
                m_aiEvent[0] = 0x10;
                m_aiEvent[1] = iKey;
            } else {
                return false;
            }
            m_aiEvent[2] = 0;
            m_aiEvent[4] = 0;
            m_aiEvent[5] = 0;
            m_aiEvent[6] = 0;
            m_aiEvent[7] = 0;
            m_fRepeatKeyTimer = 0.0f;
            m_aiEvent[3] = (int)m_pTextInputFocus;
            return true;
        }
    }
    return false;
}
