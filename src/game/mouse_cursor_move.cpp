// Moving the mouse cursor within its limits. Function names are working names.
#include <game/mouse_controller.h>

void MouseController::SetDepth(float fDepth) {   // 0x00408760
    m_fUnknown1C = fDepth;
    ((CursorNode*)(NiNode*)m_spCursorRoot)->m_kTranslate = *(NiPoint3*)&m_fCursorX;
    m_spCursorRoot->Update(0.0f, false, true);
}

void MouseController::SetPosition(int iX, int iY) {   // 0x00408790
    m_fCursorX = (float)iX;
    m_fCursorY = (float)iY;
    if (m_fCursorX < m_fMinX) {
        m_fCursorX = m_fMinX;
    } else if (m_fCursorX > m_fMaxX) {
        m_fCursorX = m_fMaxX;
    }
    if (m_fCursorY < m_fMinY) {
        m_fCursorY = m_fMinY;
    } else if (m_fCursorY > m_fMaxY) {
        m_fCursorY = m_fMaxY;
    }
    ((CursorNode*)(NiNode*)m_spCursorRoot)->m_kTranslate = *(NiPoint3*)&m_fCursorX;
    m_spCursorRoot->Update(0.0f, false, true);
}

void MouseController::Move(int iDeltaX, int iDeltaY) {   // 0x00408820
    m_fCursorX += iDeltaX;
    m_fCursorY += iDeltaY;
    if (m_fCursorX < m_fMinX) {
        m_fCursorX = m_fMinX;
    } else if (m_fCursorX > m_fMaxX) {
        m_fCursorX = m_fMaxX;
    }
    if (m_fCursorY < m_fMinY) {
        m_fCursorY = m_fMinY;
    } else if (m_fCursorY > m_fMaxY) {
        m_fCursorY = m_fMaxY;
    }
    ((CursorNode*)(NiNode*)m_spCursorRoot)->m_kTranslate = *(NiPoint3*)&m_fCursorX;
    m_spCursorRoot->Update(0.0f, false, true);
}
