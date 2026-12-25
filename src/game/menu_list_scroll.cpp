// Re-wrapping the dialogue and topic lists when their scroll pane changes
// width. Function names are working names.
#include <stdlib.h>
#include <game/ui.h>

extern UI_ID g_idPartScrollPane_pane;               // 0x007d821c
extern UI_ID g_idMenuDialog_answer_block;           // 0x007d3430
extern UI_ID g_idMenuDialog_hyper;                  // 0x007d3468
extern UI_ID g_idMenuDialog_last_width;             // 0x007d34a8
extern UI_ID g_idMenuDialog_scroll_pane;            // 0x007d34d0
extern UI_ID g_idMenuTopic_scroll_pane;             // 0x007d75d0
extern UI_ID g_idMenuTopic_last_width;              // 0x007d7640

bool __cdecl UI_SaveMenuGeometry(Element* pElement, int iA, int iB, int iC, Element* pSource);   // 0x0063d760
void __cdecl UI_HyperTextReflow(Element* pElement, int iA, int iB, int iC, Element* pSource);   // 0x00641730

static inline int GetPaneWidth(Element* pPane) {
    if (pPane->m_pParent && pPane->m_iWidth == UI_PROPERTY_INHERIT) return pPane->m_pParent->GetInheritedWidth();
    return abs(pPane->m_iWidth);
}

bool __cdecl UI_DialogReflow(Element* pSource, int iA, int iB, int iC, Element* pLast) {   // 0x005bfcc0
    Element* pMenu = pSource->GetTopLevelParent();
    PropertyValue kOff;
    kOff.m_iInteger = UI_PROPERTY_TRUE;
    pMenu->SetProperty(UI_PROPERTY_UPDATE_DISABLE, kOff, 0x10);
    Element* pScroll = pMenu->Get58(g_idMenuDialog_scroll_pane);
    Element* pPane = pScroll->Get58(g_idPartScrollPane_pane);
    bool bChanged = false;
    pMenu->TimingUpdate();
    PropertyKey kKey = *(PropertyKey*)&g_idMenuDialog_last_width;
    int iWidth = pMenu->GetProperty(kKey, 1, 0, 0).m_iInteger;
    for (Element** pp = pPane->m_vChildren.begin(); pp != pPane->m_vChildren.end(); pp++) {
        if ((*pp)->m_id == g_idMenuDialog_answer_block) continue;
        kKey = *(PropertyKey*)&g_idMenuDialog_last_width;
        if (iWidth != (*pp)->GetProperty(kKey, 1, 0, 0).m_iInteger &&
            (*pp)->m_id == g_idMenuDialog_hyper) {
            UI_HyperTextReflow(*pp, iA, iB, iC, *pp);
            (*pp)->SetProperty((Property)(unsigned short)g_idMenuDialog_last_width, iWidth, 1);
            bChanged = true;
        }
    }
    UI_UpdateDialogDisposition();
    if (bChanged) {
        pMenu->PerformLayout(1);
        UI_ScrollPane_UpdateScrollBars(pMenu);
    } else {
        pMenu->m_iUpdateReqTimestamp = 0;
    }
    PropertyValue kOn;
    kOn.m_iInteger = UI_PROPERTY_FALSE;
    pMenu->SetProperty(UI_PROPERTY_UPDATE_DISABLE, kOn, 0x10);
    return true;
}

bool __cdecl UI_DialogResize(Element* pSource, int iA, int iB, int iC, Element* pLast) {   // 0x005bfdf0
    Element* pMenu = pSource->GetTopLevelParent();
    int iWidth = GetPaneWidth(pMenu->Get58(g_idPartScrollPane_pane));
    pMenu->SetProperty((Property)(unsigned short)g_idMenuDialog_last_width, iWidth, 1);
    if (!pMenu->m_iUpdateReqTimestamp) {
        pMenu->TimingUpdate();
        UI_DialogReflow(pMenu, UI_PROPERTY_NULL, iB, iC, pMenu);
        pMenu->PerformLayout(1);
    }
    UI_SaveMenuGeometry(pSource, iA, iB, iC, pLast);
    return true;
}

bool __cdecl UI_TopicListReflow(Element* pSource, int iEvent, int iB, int iC, Element* pLast) {   // 0x00636540
    Element* pMenu = pSource->GetTopLevelParent();
    PropertyValue kOff;
    kOff.m_iInteger = UI_PROPERTY_TRUE;
    pMenu->SetProperty(UI_PROPERTY_UPDATE_DISABLE, kOff, 0x10);
    Element* pScroll = pMenu->Get58(g_idMenuTopic_scroll_pane);
    Element* pPane = pScroll->Get58(g_idPartScrollPane_pane);
    int iWidth = GetPaneWidth(pPane);
    PropertyKey kWidth = *(PropertyKey*)&g_idMenuTopic_last_width;
    if (iWidth != pPane->GetProperty(kWidth, 1, 0, 0).m_iInteger) {
        for (Element** pp = pPane->m_vChildren.begin(); pp != pPane->m_vChildren.end(); pp++)
            UI_HyperTextReflow(*pp, iEvent, iB, iC, *pp);
        pPane->SetProperty((Property)(unsigned short)g_idMenuTopic_last_width, iWidth, 1);
    }
    if ((short)iEvent == (short)UI_PROPERTY_UPDATE) {
        pMenu->TimingUpdate();
        pMenu->PerformLayout(1);
        UI_ScrollPane_UpdateScrollBars(pMenu);
    }
    PropertyValue kOn;
    kOn.m_iInteger = UI_PROPERTY_FALSE;
    pMenu->SetProperty(UI_PROPERTY_UPDATE_DISABLE, kOn, 0x10);
    return true;
}
