// Journal menu: show the topics or quests bookmark in the pressed, over or idle state.
#include <game/ui.h>

extern UI_ID g_idMenuJournal;                   // 0x007d3dc0
extern bool g_bUnknown7D3E14;                   // 0x007d3e14
extern UI_ID g_idMenuJournal_button_bookmark_topics_idle;      // 0x007d3cee
extern UI_ID g_idMenuJournal_button_bookmark_topics_over;      // 0x007d3cb4
extern UI_ID g_idMenuJournal_button_bookmark_topics_pressed;   // 0x007d3dfa
extern UI_ID g_idMenuJournal_button_bookmark_quests_idle;      // 0x007d3d50
extern UI_ID g_idMenuJournal_button_bookmark_quests_over;      // 0x007d3d98
extern UI_ID g_idMenuJournal_button_bookmark_quests_pressed;   // 0x007d3d14

bool UI_JournalTopicsBookmarkState(int iUnused, short sEvent) {
    if (!g_bUnknown7D3E14) return true;
    Element* pMenu = UI_FindMenu(g_idMenuJournal);
    bool bHadRequest = pMenu->m_iUpdateReqTimestamp != 0;
    pMenu->TimingUpdate();
    Element* p0x8032 = pMenu->FindChild(g_idMenuJournal_button_bookmark_topics_idle);
    if (sEvent == (short)0x8032) p0x8032->SetFlag57F2(1); else p0x8032->SetFlag57F2(0);
    Element* p0x8033 = pMenu->FindChild(g_idMenuJournal_button_bookmark_topics_over);
    if (sEvent == (short)0x8033) p0x8033->SetFlag57F2(1); else p0x8033->SetFlag57F2(0);
    Element* p0x8034 = pMenu->FindChild(g_idMenuJournal_button_bookmark_topics_pressed);
    if (sEvent == (short)0x8034) p0x8034->SetFlag57F2(1); else p0x8034->SetFlag57F2(0);
    if (!bHadRequest && pMenu->m_iUpdateReqTimestamp) pMenu->PerformLayout(1);
    return true;
}

bool UI_JournalQuestsBookmarkState(int iUnused, short sEvent) {
    if (g_bUnknown7D3E14) return true;
    Element* pMenu = UI_FindMenu(g_idMenuJournal);
    bool bHadRequest = pMenu->m_iUpdateReqTimestamp != 0;
    pMenu->TimingUpdate();
    Element* p0x8032 = pMenu->FindChild(g_idMenuJournal_button_bookmark_quests_idle);
    if (sEvent == (short)0x8032) p0x8032->SetFlag57F2(1); else p0x8032->SetFlag57F2(0);
    Element* p0x8033 = pMenu->FindChild(g_idMenuJournal_button_bookmark_quests_over);
    if (sEvent == (short)0x8033) p0x8033->SetFlag57F2(1); else p0x8033->SetFlag57F2(0);
    Element* p0x8034 = pMenu->FindChild(g_idMenuJournal_button_bookmark_quests_pressed);
    if (sEvent == (short)0x8034) p0x8034->SetFlag57F2(1); else p0x8034->SetFlag57F2(0);
    if (!bHadRequest && pMenu->m_iUpdateReqTimestamp) pMenu->PerformLayout(1);
    return true;
}
