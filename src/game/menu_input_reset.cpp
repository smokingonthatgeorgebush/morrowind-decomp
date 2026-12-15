// Resetting the menu input controller's state.
#include <game/ui.h>

extern bool g_b7D207D;                          // 0x007d207d

void MenuInputController::Reset() {
    m_pPointerMoveEventSource = 0;
    m_pPointerMovePreviousEventSource = 0;
    m_iLastMouseX = 0;
    m_iLastMouseY = 0;
    m_bIsMouseButtonHeldDown = false;
    m_pButtonPressEventSource = 0;
    m_bFlagUpdateOnMouseReleased = true;
    g_b7D207D = false;
    m_bShiftKeyDown = false;
    m_pTextInputFocus = 0;
    m_iRepeatKeyCode = 0;
    m_fRepeatKeyTimer = 0;
    m_iUnknownA8 = 0;
    m_iUnknown9C = 0;
    m_iUnknown00 = 1;
    m_iUnknown04 = 0;
    m_iUnknown08 = 1;
    m_bUnknown10 = true;
    m_bUnknown34 = false;
    m_bUnknown35 = false;
    m_bUnknown37 = false;
    m_bUnknown36 = false;
    m_bUnknown11 = true;
    m_aiEvent[0] = 0;
    m_aiEvent[1] = 0;
    m_aiEvent[2] = 0;
    m_aiEvent[3] = 0;
    m_aiEvent[4] = 0;
    m_aiEvent[5] = 0;
    m_aiEvent[6] = 0;
    m_aiEvent[7] = 0;
    m_abUnknownA0[0] = false;
    m_abUnknownA0[1] = false;
    m_abUnknownA0[2] = false;
    m_abUnknownA0[3] = false;
    m_abUnknownA0[4] = false;
}
