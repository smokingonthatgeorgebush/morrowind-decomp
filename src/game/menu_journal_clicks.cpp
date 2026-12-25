// The journal's topic link. Function names are working names.
#include <game/audio_controller.h>
#include <game/data_handler.h>
#include <game/iterated_list.h>
#include <game/mouse_controller.h>
#include <game/ui.h>
#include <game/world_controller.h>

extern UI_ID g_idMenuJournal;                       // 0x007d3dc0
extern UI_ID g_idMenuJournal_bookmark;              // 0x007d3dd4
extern UI_ID g_idMenuJournal_topicscroll;           // 0x007d3ddc
extern UI_ID g_idMenuBook_buttons_left;             // 0x007d2a00
extern UI_ID g_idMenuBook_buttons_right;            // 0x007d2acc
extern UI_ID g_idPartScrollPane_vert_scrollbar;     // 0x007d81cc
extern UI_ID g_idPartScrollBar_current;             // 0x007d8078
extern UI_ID g_idMenuJournal_page;                  // 0x007d7ce0: working name
extern int g_iUnknown7D3E18;                        // 0x007d3e18
extern UI_ID g_idMenuJournal_selecttopics;          // 0x007d3dc8
extern UI_ID g_idMenuJournal_button_bookmark_quests_idle;   // 0x007d3d50
extern bool g_bUnknown7D3E14;                       // 0x007d3e14
extern UI_ID g_idMenuJournal_button_bookmark_quests_all_idle;   // 0x007d3ce2
extern UI_ID g_idMenuJournal_button_bookmark_quests_all_over;   // 0x007d3cde
extern UI_ID g_idMenuJournal_button_bookmark_quests_all_pressed;   // 0x007d3de0
extern UI_ID g_idMenuJournal_button_bookmark_quests_active_idle;   // 0x007d3dfc
extern UI_ID g_idMenuJournal_button_bookmark_quests_active_over;   // 0x007d3d7c
extern UI_ID g_idMenuJournal_button_bookmark_quests_active_pressed;   // 0x007d3d48
extern UI_ID g_idMenuJournal_button_bookmark_topics_idle;   // 0x007d3cee
extern UI_ID g_idMenuJournal_button_bookmark_topics_over;   // 0x007d3cb4
extern UI_ID g_idMenuJournal_button_bookmark_topics_pressed;   // 0x007d3dfa
extern UI_ID g_idMenuJournal_button_bookmark_quests_over;   // 0x007d3d98
extern UI_ID g_idMenuJournal_button_bookmark_quests_pressed;   // 0x007d3d14
extern bool g_bUnknown7D3E15;                       // 0x007d3e15
extern int g_iBookPage;                             // 0x007d2b20
extern IteratedList* g_pMagicEntries;               // 0x007d2b14: the book menus' page list
extern UI_ID g_idMenuBook_journal_idle;              // 0x007d2aac: working name
extern UI_ID g_idMenuBook_journal_over;             // 0x007d29d4: working name
extern UI_ID g_idMenuBook_journal_pressed;             // 0x007d2a84: working name
extern int g_iJournalSavedPage;                     // 0x007b72cc: working name
extern int g_iJournalTopicPage;                     // 0x007d3e1c: working name
extern bool g_bJournalShowingTopic;                 // 0x007d3e24: working name

bool __cdecl UI_ScrollStepEvent(Element* pSource, int iA, int iB, int iC, Element* pLast);   // 0x00649bb0
void __cdecl ShowBookPage(Element* pMenu, int iPage, int iUnknown);   // 0x005ad6f0
int __cdecl GetGameLanguage();                      // 0x004678f0: working name
void __cdecl UI_BuildJournalTopicText(const char* pcTopic);     // 0x005d67e0
void __cdecl UI_BuildJournalQuestText(const char* pcQuest);     // 0x005d84d0
void __cdecl UI_LayOutBookText(int iA, int iB);          // 0x005aca60
void __cdecl UI_SplitBookPages(int iA);                  // 0x005ad340
void UI_ShowJournalTopicLetters();                                // 0x005d76e0
void UI_ShowJournalTopics(int iA, int iB, int iC, int iD, int iE);   // 0x005d7cd0
void __cdecl UI_JournalOpenQuest(const char* pcTopic);   // 0x005d8360: working name

inline void UI_PlayPageSound() {
    g_pDataHandler->AddSoundById("Book page", 0, 0,
        g_pWorldController->m_pAudioController->m_ucVolumeMaster * g_pWorldController->m_pAudioController->m_ucVolumeEffects / 250,
        1.0f, 0);
}

bool __cdecl UI_JournalTopicClick(int iA, int iB, int iC, int iD, Element* pSource) {   // 0x005d7fd0
    PropertyKey kTopic;
    kTopic.m_id = g_idPartHyperText_dialog;
    void* pTopic = pSource->GetProperty(kTopic, 8, 0, 0).m_pPointer;
    if (!pTopic) return false;
    Element* pMenu = UI_FindMenu(g_idMenuJournal);
    Element* pBookmark = pMenu->Get58(g_idMenuJournal_bookmark);
    Element* pScroll = pMenu->Get58(g_idMenuJournal_topicscroll);
    Element* pBar = pScroll->Get58(g_idPartScrollPane_vert_scrollbar);
    PropertyKey kCurrent;
    kCurrent.m_id = g_idPartScrollBar_current;
    g_iUnknown7D3E18 = pBar->GetProperty(kCurrent, 1, 0, 0).m_iInteger;
    UI_JournalOpenQuest((const char*)pTopic);
    pMenu->TimingUpdate();
    if (pBookmark->m_bVisibleAtLastUpdate) {
        pBookmark->SetVisible(false);
        Element* pLeft = pMenu->Get58(g_idMenuBook_buttons_left);
        Element* pRight = pMenu->Get58(g_idMenuBook_buttons_right);
        pLeft->SetVisible(true);
        pRight->SetVisible(true);
    }
    pMenu->PerformLayout(1);
    UI_PlayPageSound();
    return true;
}

bool UI_JournalBookmarkClick() {   // 0x005d6cc0
    Element* pMenu = UI_FindMenu(g_idMenuJournal);
    if (!pMenu) return true;
    pMenu->TimingUpdate();
    Element* pBookmark = pMenu->Get58(g_idMenuJournal_bookmark);
    Element* pLeft = pMenu->Get58(g_idMenuBook_buttons_left);
    Element* pRight = pMenu->Get58(g_idMenuBook_buttons_right);
    Element* pPressed = 0;
    if (!g_bUnknown7D3E14) pPressed = pMenu->Get58(g_idMenuJournal_selecttopics);
    if (pBookmark->m_bVisibleAtLastUpdate && !pPressed) {
        pBookmark->SetVisible(false);
        pLeft->SetVisible(true);
        pRight->SetVisible(true);
    } else {
        pBookmark->SetVisible(true);
        if (g_bUnknown7D3E14) UI_ShowJournalTopics(0, 0, 0, 0, 0);
        else UI_ShowJournalTopicLetters();
        pBookmark->MoveToParent(pBookmark->m_pParent, 0);
        pLeft->SetVisible(false);
        pRight->SetVisible(false);
    }
    pMenu->PerformLayout(1);
    pMenu->Get58(g_idMenuJournal_button_bookmark_quests_idle);
    if (!g_bUnknown7D3E14 || !pBookmark->m_bVisibleAtLastUpdate) UI_PlayPageSound();
    return true;
}

bool __cdecl UI_JournalPageBack(int iA, int iB, int iC, int iD) {   // 0x005d6e20
    Element* pMenu = UI_FindMenu(g_idMenuJournal);
    if (pMenu) {
        Element* pBookmark = pMenu->Get58(g_idMenuJournal_bookmark);
        MouseController* pMouse = g_pWorldController->m_pMouseController;
        int iX = (int)pMouse->m_fCursorX;
        int iY = (int)pMouse->m_fCursorY;
        if (pBookmark && pBookmark->m_bVisible && pBookmark->CheckMouseEventInElement(iX, iY)) {
            UI_ScrollStepEvent(pBookmark, iB, iC, iD, pBookmark);
            return true;
        }
        if (!pMenu->Get58(g_idMenuJournal_bookmark)->m_bVisibleAtLastUpdate) {
            if (g_iBookPage) {
                g_iBookPage -= 2;
                pMenu->TimingUpdate();
                ShowBookPage(pMenu, g_iBookPage, 1);
                ShowBookPage(pMenu, g_iBookPage + 1, 1);
                pMenu->PerformLayout(1);
                UI_PlayPageSound();
            }
        }
    }
    return true;
}

void __cdecl UI_JournalOpenTopic(const char* pcTopic) {   // 0x005d6650
    Element* pMenu = UI_FindMenu(g_idMenuJournal);
    if (pMenu) {
        int iWidth;
        switch (GetGameLanguage()) {
        case 2: iWidth = 0x50; break;
        default: iWidth = 0x39; break;
        }
        Element* pIdle = pMenu->Get58(g_idMenuBook_journal_idle);
        pIdle->SetIcon("Textures\\Tx_menubook_journal_idle.tga");
        pIdle->SetWidth(iWidth);
        pIdle->SetHeight(0x18);
        pIdle->SetVisible(true);
        Element* pOver = pMenu->Get58(g_idMenuBook_journal_over);
        pOver->SetIcon("Textures\\Tx_menubook_journal_over.tga");
        pOver->SetWidth(iWidth);
        pOver->SetHeight(0x18);
        pOver->SetVisible(true);
        Element* pPressed = pMenu->Get58(g_idMenuBook_journal_pressed);
        pPressed->SetIcon("Textures\\Tx_menubook_journal_pressed.tga");
        pPressed->SetWidth(iWidth);
        pPressed->SetHeight(0x18);
        pPressed->SetVisible(true);
        if (g_iJournalSavedPage == -1) g_iJournalSavedPage = g_iBookPage;
        g_iBookPage = 0;
        UI_BuildJournalTopicText(pcTopic);
        UI_LayOutBookText(g_iJournalTopicPage, 0);
        UI_SplitBookPages(1);
        pMenu->TimingUpdate();
        ShowBookPage(pMenu, g_iBookPage, 1);
        ShowBookPage(pMenu, g_iBookPage + 1, 1);
        g_bJournalShowingTopic = true;
        pIdle->SetVisible(true);
        pOver->SetVisible(false);
        pPressed->SetVisible(false);
        pMenu->PerformLayout(1);
    }
}

bool __cdecl UI_JournalLinkClick(Element* pSource, int iA, int iX, int iY, Element* pWidget) {   // 0x005d70c0
    if (!pSource) return false;
    float fScale = 1.0f;
    Element* pMenu = pWidget->GetTopLevelParent();
    if (pMenu->GetPropertyType((int)UI_PROPERTY_CURSOR_SCALE)) fScale = pMenu->GetProperty((int)UI_PROPERTY_CURSOR_SCALE, 2, 0, 0).m_fFloat;
    Element* pPage = pSource->Get58(g_idMenuJournal_page);
    Element* pLink;
    if (pPage) pLink = pPage->FindLinkAt((int)(iX * fScale), (int)(iY * fScale));
    else pLink = pSource;
    if (pLink) {
        PropertyKey kTopic;
        kTopic.m_id = g_idPartHyperText_dialog;
        const char* pcTopic = (const char*)pLink->GetProperty(kTopic, 8, 0, 0).m_pPointer;
        if (!pcTopic) return false;
        UI_JournalOpenTopic(pcTopic);
        Element* pJournal = UI_FindMenu(g_idMenuJournal);
        Element* pBookmark = pJournal->Get58(g_idMenuJournal_bookmark);
        pJournal->TimingUpdate();
        if (pBookmark->m_bVisibleAtLastUpdate) {
            pBookmark->SetVisible(false);
            Element* pLeft = pJournal->Get58(g_idMenuBook_buttons_left);
            Element* pRight = pJournal->Get58(g_idMenuBook_buttons_right);
            pLeft->SetVisible(true);
            pRight->SetVisible(true);
        }
        pJournal->PerformLayout(1);
        UI_PlayPageSound();
        return true;
    }
    return true;
}

bool __cdecl UI_JournalPageForward(int iA, int iB, int iC, int iD) {   // 0x005d6f60
    Element* pMenu = UI_FindMenu(g_idMenuJournal);
    if (pMenu) {
        Element* pBookmark = pMenu->Get58(g_idMenuJournal_bookmark);
        MouseController* pMouse = g_pWorldController->m_pMouseController;
        int iX = (int)pMouse->m_fCursorX;
        int iY = (int)pMouse->m_fCursorY;
        if (pBookmark && pBookmark->m_bVisible && pBookmark->CheckMouseEventInElement(iX, iY)) {
            UI_ScrollStepEvent(pBookmark, iB, iC, iD, pBookmark);
            return true;
        }
        if (!pMenu->Get58(g_idMenuJournal_bookmark)->m_bVisibleAtLastUpdate) {
            if (g_pMagicEntries && g_iBookPage + 2 < g_pMagicEntries->m_uiCount) {
                g_iBookPage += 2;
                Element* pJournal = UI_FindMenu(g_idMenuJournal);
                pJournal->TimingUpdate();
                ShowBookPage(pJournal, g_iBookPage, 1);
                ShowBookPage(pJournal, g_iBookPage + 1, 1);
                pJournal->PerformLayout(1);
                UI_PlayPageSound();
            }
        }
    }
    return true;
}

void __cdecl UI_JournalOpenQuest(const char* pcQuest) {   // 0x005d8360
    Element* pMenu = UI_FindMenu(g_idMenuJournal);
    if (pMenu) {
        Element* pIdle = pMenu->Get58(g_idMenuBook_journal_idle);
        pIdle->SetIcon("Textures\\Tx_menubook_journal_idle.tga");
        pIdle->SetWidth(0x39);
        pIdle->SetHeight(0x18);
        pIdle->SetVisible(true);
        Element* pOver = pMenu->Get58(g_idMenuBook_journal_over);
        pOver->SetIcon("Textures\\Tx_menubook_journal_over.tga");
        pOver->SetWidth(0x39);
        pOver->SetHeight(0x18);
        pOver->SetVisible(true);
        Element* pPressed = pMenu->Get58(g_idMenuBook_journal_pressed);
        pPressed->SetIcon("Textures\\Tx_menubook_journal_pressed.tga");
        pPressed->SetWidth(0x39);
        pPressed->SetHeight(0x18);
        pPressed->SetVisible(true);
        if (g_iJournalSavedPage == -1) g_iJournalSavedPage = g_iBookPage;
        g_iBookPage = 0;
        UI_BuildJournalQuestText(pcQuest);
        UI_LayOutBookText(g_iJournalTopicPage, 0);
        UI_SplitBookPages(1);
        pMenu->TimingUpdate();
        ShowBookPage(pMenu, g_iBookPage, 1);
        ShowBookPage(pMenu, g_iBookPage + 1, 1);
        g_bJournalShowingTopic = true;
        pIdle->SetVisible(true);
        pOver->SetVisible(false);
        pPressed->SetVisible(false);
        pMenu->PerformLayout(1);
    }
}

static inline void UI_SetChildVisible(Element* pMenu, const UI_ID& id, bool bVisible) {
    Element* pChild = pMenu->Get58(id);
    pChild->SetVisible(bVisible);
}

void UI_JournalShowBookmarkButtons() {   // 0x005d8130
    Element* pMenu = UI_FindMenu(g_idMenuJournal);
    UI_SetChildVisible(pMenu, g_idMenuJournal_button_bookmark_quests_all_idle, false);
    UI_SetChildVisible(pMenu, g_idMenuJournal_button_bookmark_quests_all_over, false);
    UI_SetChildVisible(pMenu, g_idMenuJournal_button_bookmark_quests_all_pressed, false);
    UI_SetChildVisible(pMenu, g_idMenuJournal_button_bookmark_quests_active_idle, false);
    UI_SetChildVisible(pMenu, g_idMenuJournal_button_bookmark_quests_active_over, false);
    UI_SetChildVisible(pMenu, g_idMenuJournal_button_bookmark_quests_active_pressed, false);
    UI_SetChildVisible(pMenu, g_idMenuJournal_button_bookmark_topics_idle, false);
    UI_SetChildVisible(pMenu, g_idMenuJournal_button_bookmark_topics_over, false);
    UI_SetChildVisible(pMenu, g_idMenuJournal_button_bookmark_topics_pressed, false);
    UI_SetChildVisible(pMenu, g_idMenuJournal_button_bookmark_quests_idle, false);
    UI_SetChildVisible(pMenu, g_idMenuJournal_button_bookmark_quests_over, false);
    UI_SetChildVisible(pMenu, g_idMenuJournal_button_bookmark_quests_pressed, false);
    if (g_bUnknown7D3E14) {
        UI_SetChildVisible(pMenu, g_idMenuJournal_button_bookmark_quests_pressed, true);
        UI_SetChildVisible(pMenu, g_idMenuJournal_button_bookmark_topics_idle, true);
        if (g_bUnknown7D3E15) {
            UI_SetChildVisible(pMenu, g_idMenuJournal_button_bookmark_quests_all_idle, true);
        } else {
            UI_SetChildVisible(pMenu, g_idMenuJournal_button_bookmark_quests_active_idle, true);
        }
    } else {
        UI_SetChildVisible(pMenu, g_idMenuJournal_button_bookmark_topics_pressed, true);
        UI_SetChildVisible(pMenu, g_idMenuJournal_button_bookmark_quests_idle, true);
    }
    UI_PlayPageSound();
}
