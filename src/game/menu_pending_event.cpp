// MenuInputController: the pending event record.
#include <game/ui.h>

void MenuInputController::SetPendingEvent(int iA, int iB, int iC, int iD) {
    m_aiEvent[0] = iA;
    m_aiEvent[1] = iB;
    m_aiEvent[2] = iC;
    m_aiEvent[3] = iD;
    m_aiEvent[4] = 0;
    m_aiEvent[5] = 0;
    m_aiEvent[6] = 0;
    m_aiEvent[7] = 0;
}
