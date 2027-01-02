// Resetting the menu input controller's state.
#include <game/ui.h>

extern bool g_bPointerDragging;                          // 0x007d207d

void MenuInputController::Reset() {
    m_pPointerMoveEventSource = 0;
    m_pPointerMovePreviousEventSource = 0;
    m_iLastMouseX = 0;
    m_iLastMouseY = 0;
    m_bIsMouseButtonHeldDown = false;
    m_pButtonPressEventSource = 0;
    m_bFlagUpdateOnMouseReleased = true;
    g_bPointerDragging = false;
    m_bShiftKeyDown = false;
    m_pTextInputFocus = 0;
    m_iRepeatKeyCode = 0;
    m_fRepeatKeyTimer = 0;
    m_pTooltipReference = 0;
    m_iModifierKeys = 0;
    m_ePickType = FIND_FIRST;
    m_eSortType = SORT;
    m_eIntersectType = TRIANGLE_INTERSECT;
    m_bFrontOnly = true;
    m_bReturnTexture = false;
    m_bReturnNormal = false;
    m_bReturnColor = false;
    m_bReturnSmoothNormal = false;
    m_bObserveAppCullFlag = true;
    m_akEvents[0].m_iType = MENU_INPUT_NONE;
    m_akEvents[0].m_iData0 = 0;
    m_akEvents[0].m_iData1 = 0;
    m_akEvents[0].m_pSource = 0;
    m_akEvents[1].m_iType = MENU_INPUT_NONE;
    m_akEvents[1].m_iData0 = 0;
    m_akEvents[1].m_iData1 = 0;
    m_akEvents[1].m_pSource = 0;
    m_bChargenNameDone = false;
    m_bUnknownA1 = false;
    m_bChargenClassDone = false;
    m_bChargenRaceSexDone = false;
    m_bChargenBirthsignDone = false;
}
