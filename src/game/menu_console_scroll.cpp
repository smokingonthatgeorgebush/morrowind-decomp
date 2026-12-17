// Console menu: flag the scroll pane's rows as changed.
#include <game/ui.h>

extern UI_ID g_idMenuConsole_scroll_pane;       // 0x007d2eb4
extern UI_ID g_idPartScrollPane_pane;           // 0x007d821c

bool UI_SaveMenuGeometry(Element* pElement, int iA, int iB, int iC, Element* pSource);   // 0x0063d760

bool UI_ConsoleFlagRows(Element* pElement, int iA, int iB, int iC, int iD) {
    Element* pMenu = pElement->GetTopLevelParent();
    Element* pScroll = pMenu->FindChild(g_idMenuConsole_scroll_pane);
    Element* pPane = pScroll->FindChild(g_idPartScrollPane_pane);
    for (Element** pp = pPane->m_vChildren.begin(); pp != pPane->m_vChildren.end(); pp++) (*pp)->m_bFlagContentChanged = true;
    if (!pMenu->m_iUpdateReqTimestamp) {
        pMenu->TimingUpdate();
        pMenu->PerformLayout(1);
    }
    UI_SaveMenuGeometry(pElement, iA, iB, iC, (Element*)iD);
    return true;
}
