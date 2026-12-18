// UI handlers that save menu geometry, react to menu events and refresh
// state. Function names are working names unless a
// header already has them.
#include <stdlib.h>
#include <string.h>
#include <game/iterated_list.h>
#include <game/ui.h>

#pragma intrinsic(abs, memset)

Element* __cdecl UI_FindMenu(UI_ID id);         // 0x00595370
void __cdecl UI_SaveMenuPosition(Element* pMenu, int iFlag);   // 0x00596fa0

static inline int WidthOf(Element* p) {
    if (p->m_pParent && p->m_iWidth == -0x7F33) return p->m_pParent->GetInheritedWidth();
    return abs(p->m_iWidth);
}
static inline int HeightOf(Element* p) {
    if (p->m_pParent && p->m_iHeight == -0x7F33) return p->m_pParent->GetInheritedHeight();
    return abs(p->m_iHeight);
}

#pragma auto_inline(off)
bool UI_SaveMenuGeometry(Element* pSource, int iFirst, int iSecond, int iThird, Element* pLast) {   // 0x0063d760
    Element* pMenu = pSource->GetTopLevelParent();
    pMenu->SetProperty((Property)0xFFFF807A, WidthOf(pMenu), 1);
    pMenu->SetProperty((Property)0xFFFF807B, HeightOf(pMenu), 1);
    pMenu->SetProperty((Property)0xFFFF8078, pMenu->m_iPositionX, 1);
    PropertyValue kY;
    kY.m_iInteger = pMenu->m_iPositionY;
    pMenu->SetProperty((Property)0xFFFF8079, kY, 1);
    PropertyValue kValue;
    kValue.m_iInteger = (short)0x80BE;
    pMenu->SetProperty((Property)0xFFFF8074, kValue, 0x10);
    UI_SaveMenuPosition(pMenu, 0);
    return true;
}
#pragma auto_inline(on)

struct EffectSource {
    virtual void V00(); virtual void V01(); virtual void V02(); virtual void V03(); virtual void V04();
    virtual void V05(); virtual void V06(); virtual void V07(); virtual void V08(); virtual void V09();
    virtual void V10(); virtual void V11(); virtual void V12(); virtual void V13(); virtual void V14();
    virtual void V15(); virtual void V16(); virtual void V17(); virtual void V18(); virtual void V19();
    virtual void V20(); virtual void V21(); virtual void V22(); virtual void V23(); virtual void V24();
    virtual int* GetPairs();                    // 0x64
};
struct SkillOwner {
    EffectSource* GetSource() { return m_pSource; }
    char m_pad00[0x560];
    EffectSource* m_pSource;                    // +0x560
};
struct SkillGame {
    SkillOwner* GetPlayer();                    // 0x0040ff20
};
extern SkillGame* g_pSkillGame;                 // 0x007c67dc
extern int g_aiUnusedSkills[];                  // 0x007d7098

struct SkillPairs {
    char m_pad00[0x5C];
    int m_aiPairs[5][2];                        // +0x5C
};

void UI_ListUnusedSkills() {                    // 0x0062cdf0
    SkillPairs* pClass = (SkillPairs*)g_pSkillGame->GetPlayer()->GetSource()->GetPairs();
    int (*paiPairs)[2] = pClass->m_aiPairs;
    char acUsed[0x1B];
    memset(acUsed, 1, sizeof(acUsed));
    for (int i = 0; i < 5; i++) {
        acUsed[paiPairs[i][0]] = 0;
        acUsed[paiPairs[i][1]] = 0;
    }
    int iCount = 0;
    for (int j = 0; j < 0x1B; j++) {
        if (acUsed[j]) g_aiUnusedSkills[iCount++] = j;
    }
}

extern UI_ID g_idMenuMulti;                     // 0x007d4ab0
extern UI_ID g_idPartParagraphInput_scroll_pane;               // 0x007d7f98
extern UI_ID g_idPartParagraphInput_text_input;            // 0x007d7f60
bool __cdecl FUN_00649360(Element* pElement, int iProperty, int iFirst, int iSecond, Element* pSource);   // 0x00649360
struct FocusMenu {
    char m_pad00[0x88];
    Element* m_pFocus;                          // +0x88
};
struct FocusOwner {
    char m_pad00[0x10];
    FocusMenu* m_pMenu;                         // +0x10
};
struct FocusGame {
    char m_pad00[0x2E4];
    FocusOwner* m_pOwner;                       // +0x2E4
};
extern FocusGame* g_pFocusGame;                 // 0x007c67dc

bool UI_ActivateOption(Element* pSource, int iKey, int iFirst, int iSecond, Element* pLast) {   // 0x00645090
    Element* pMenu = pSource->GetTopLevelParent();
    Element* pTarget = pSource->Get58(g_idPartParagraphInput_scroll_pane);
    bool bHandled = FUN_00649360(pTarget, 0xFFFF80B4, iFirst, iSecond, pTarget);
    if (bHandled && (short)iKey == (short)0x8044) {
        Element* pButton = pSource->Get58(g_idPartParagraphInput_text_input);
        PropertyValue kBusy;
        kBusy.m_iInteger = (short)0x80BD;
        pMenu->SetProperty((Property)0xFFFF8046, kBusy, 0x10);
        pMenu->TimingUpdate();
        pButton->m_bFlagContentChanged = true;
        pMenu->PerformLayout(1);
        PropertyValue kDone;
        kDone.m_iInteger = (short)0x80BE;
        pMenu->SetProperty((Property)0xFFFF8046, kDone, 0x10);
        if (UI_IsElementOnTop(pMenu)) g_pFocusGame->m_pOwner->m_pMenu->m_pFocus = pButton;
    }
    return bHandled;
}

extern bool g_bKeepServiceActor;                   // 0x007d32d4
extern UI_ID g_idMenuServiceWindow;             // 0x007d6f1e
extern UI_ID g_idMenuClassMessage;                  // 0x007d2dcc
void __cdecl LeaveServiceMode(int id);            // 0x00595270
void __cdecl FUN_005a9150(int iA, int iB, int iC, int iD, int iE);   // 0x005a9150
void __cdecl UI_OpenBirthSignMenu();                    // 0x005aaa20
void __cdecl UI_CloseStatReview();                    // 0x0062cda0
void __cdecl UI_OpenStatReviewMenu();                    // 0x0062cd30
struct ServiceState {
    char m_pad00[0xA2];
    bool m_bUnknownA2;                          // +0xA2
};
struct ServiceOwner {
    char m_pad00[0x10];
    ServiceState* m_pState;                    // +0x10
};
struct ServiceGame {
    char m_pad00[0x2E4];
    ServiceOwner* m_pOwner;                    // +0x2E4
};
extern ServiceGame* g_pServiceGame;           // 0x007c67dc

static inline void DestroyClassMessage() {
    Element* pMenu = UI_FindMenu(g_idMenuClassMessage);
    if (pMenu) delete pMenu;
}

bool UI_CloseClassMessage(int iA, int iB, int iC, int iD, int iE) {   // 0x005b1600
    g_bKeepServiceActor = false;
    if (g_pServiceGame->m_pOwner->m_pState->m_bUnknownA2) {
        if (UI_FindMenu(g_idMenuServiceWindow)) {
            FUN_005a9150(iA, iB, iC, iD, iE);
            UI_CloseStatReview();
            UI_OpenStatReviewMenu();
        } else {
            UI_OpenBirthSignMenu();
        }
    } else {
        LeaveServiceMode((unsigned short)g_idMenuClassMessage);
    }
    DestroyClassMessage();
    if (!g_pServiceGame->m_pOwner->m_pState->m_bUnknownA2) g_pServiceGame->m_pOwner->m_pState->m_bUnknownA2 = true;
    return true;
}

extern IteratedList* g_pMagicEntries;           // 0x007d2b14
extern int g_iBookPage;                         // 0x007d2b20
extern UI_ID g_idMenuBook;                      // 0x007d2a18
void __cdecl ShowBookPage(Element* pMenu, int iPage, int iFlag);   // 0x005ad6f0
struct MenuSoundPlayer {
    void Play(const char* pcName, int iFirst, int iSecond, int iThird, float fVolume, int iFlag);   // 0x0048bcb0
};
extern MenuSoundPlayer* g_pMenuSounds;          // 0x007c67e0
struct VolumeSettings {
    char m_pad000[0x290];
    unsigned char m_ucMasterVolume;             // +0x290
    char m_pad291[7];
    unsigned char m_ucEffectVolume;             // +0x298
};
struct VolumeGame {
    char m_pad00[0x34];
    VolumeSettings* m_pSettings;                // +0x34
};
extern VolumeGame* g_pVolumeGame;               // 0x007c67dc

static inline void PlayPageSound(const char* pcName) {
    g_pMenuSounds->Play(pcName, 0, 0,
        g_pVolumeGame->m_pSettings->m_ucEffectVolume * g_pVolumeGame->m_pSettings->m_ucMasterVolume / 250, 1.0f, 0);
}

bool UI_BookNextPage() {                        // 0x005ac970
    if (g_pMagicEntries && (unsigned int)(g_iBookPage + 2) < g_pMagicEntries->m_uiCount) {
        g_iBookPage += 2;
        Element* pMenu = UI_FindMenu(g_idMenuBook);
        pMenu->TimingUpdate();
        ShowBookPage(pMenu, g_iBookPage, 0);
        ShowBookPage(pMenu, g_iBookPage + 1, 0);
        PlayPageSound("Book page2");
        pMenu->PerformLayout(1);
    }
    return true;
}

extern UI_ID g_idMenuMessage;                   // 0x007d492c
extern UI_ID g_idMenuMessage_on_result;         // 0x007d4964
void __cdecl UI_ShowQuestionBox(const char* pcText, const char* pcFirst, ...);   // 0x005f1aa0
void QuestionAnswered();                        // 0x005fe6a0
struct AskingGame {
    char m_pad00[0xE6];
    bool m_bUnknownE6;                          // +0xE6
};
extern AskingGame* g_pAskingGame;               // 0x007c67dc

bool UI_AskBeforeLeaving() {                    // 0x005fe070
    g_pAskingGame->m_bUnknownE6 = true;
    UI_ShowQuestionBox("What type of QuickStart?", "Menu Quick Start", "Random Quick Start", "Cancel", 0);
    Element* pMenu = UI_FindMenu(g_idMenuMessage);
    pMenu->SetProperty((Property)(unsigned short)g_idMenuMessage_on_result, (int)QuestionAnswered, 0x20);
    return true;
}

extern UI_ID g_idMenuInventory;          // 0x007d3988
extern UI_ID g_idMenuScroll;                // 0x007d5e38
extern int g_iUnknown7D5EF4;                       // 0x007d5ef4
extern bool g_bUnknown7D5EF0;                    // 0x007d5ef0
bool __cdecl CancelDeferredCall(int iA, int iB, int iC, int iD, int iE);   // 0x005d25b0
void UI_ClearMagicLists();                      // 0x005ad630

bool UI_CloseScroll() {                     // 0x00613a60
    UI_FindMenu(g_idMenuInventory);
    CancelDeferredCall(0, 0, 0, 0, 0);
    if (g_iUnknown7D5EF4 || g_bUnknown7D5EF0) {
        LeaveServiceMode((unsigned short)g_idMenuScroll);
    }
    g_iUnknown7D5EF4 = 0;
    g_bUnknown7D5EF0 = false;
    Element* pMenu = UI_FindMenu(g_idMenuScroll);
    if (pMenu) delete pMenu;
    g_iUnknown7D5EF4 = 0;
    UI_ClearMagicLists();
    PlayPageSound("Scroll");
    return true;
}

extern UI_ID g_idMenuSetValues;                   // 0x007d6474
extern UI_ID g_idMenuSpellmaking;           // 0x007d698c
extern UI_ID g_idMenuEnchantment;                 // 0x007d36bc
extern UI_ID g_idMenuSetValues_effectBrick;              // 0x007d64ec
void __cdecl TES3_UI_UpdateSpellmakingMenu();                    // 0x00622020
void __cdecl TES3_UI_UpdateEnchantingMenu();                    // 0x005c3840

bool UI_CloseSetValues() {                      // 0x0061c830
    Element* pOwner = UI_FindMenu(g_idMenuSetValues);
    Element* pSelect = UI_FindMenu(g_idMenuSpellmaking);
    Element* pOther = UI_FindMenu(g_idMenuEnchantment);
    if (pOwner) {
        (pSelect ? pSelect : pOther)->TimingUpdate();
        PropertyKey kKey = *(PropertyKey*)&g_idMenuSetValues_effectBrick;
        Element* pPopup = (Element*)pOwner->GetProperty(kKey, 8, 0, 0).m_pPointer;
        if (pPopup) delete pPopup;
        TES3_UI_UpdateSpellmakingMenu();
        TES3_UI_UpdateEnchantingMenu();
        if (pSelect) pSelect->PerformLayout(1);
        else pOther->PerformLayout(1);
        Element* pMenu = UI_FindMenu(g_idMenuSetValues);
        if (pMenu) {
            UI_SaveMenuPosition(pMenu, 0);
            delete pMenu;
        }
    }
    return true;
}

struct RecordTag {
    int GetTag();                               // 0x004ee8b0
};
struct OpenReference {
    char m_pad00[0x28];
    char* m_pRecord;                            // +0x28
};
extern UI_ID g_idMenuContents;                  // 0x007d3098
extern UI_ID g_idMenuContents_ObjectRefr;       // 0x007d3048
extern void* g_pContentsUnknown;                // 0x007d317c
const char* __cdecl UI_GetIDName(UI_ID id);     // 0x0057b220
void __cdecl DebugTrace(...);                   // 0x006e9a00: compiled to a bare ret
void __cdecl FUN_005b7c50();                    // 0x005b7c50
struct ContainerRecordView {
    virtual void V00(); virtual void V01(); virtual void V02(); virtual void V03(); virtual void V04();
    virtual void V05(); virtual void V06(); virtual void V07(); virtual void V08(); virtual void V09();
    virtual void V10(); virtual void V11(); virtual void V12(); virtual void V13(); virtual void V14();
    virtual void V15(); virtual void V16(); virtual void V17(); virtual void V18(); virtual void V19();
    virtual void V20(); virtual void V21(); virtual void V22(); virtual void V23(); virtual void V24();
    virtual void V25(); virtual void V26(); virtual void V27(); virtual void V28(); virtual void V29();
    virtual void V30(); virtual void V31(); virtual void V32(); virtual void V33(); virtual void V34();
    virtual void V35(); virtual void V36(); virtual void V37(); virtual void V38(); virtual void V39();
    virtual void V40(); virtual void V41(); virtual void V42(); virtual void V43(); virtual void V44();
    virtual void V45(); virtual void V46(); virtual void V47(); virtual void V48(); virtual void V49();
    virtual void V50(); virtual void V51(); virtual void V52(); virtual void V53(); virtual void V54();
    virtual void V55(); virtual void V56(); virtual void V57(); virtual void V58(); virtual void V59();
    virtual void V60(); virtual void V61(); virtual void V62(); virtual void V63(); virtual void V64();
    virtual void V65(); virtual void V66(); virtual void V67(); virtual void V68(); virtual void V69();
    virtual void V70(); virtual void V71(); virtual void V72(); virtual void V73(); virtual void V74();
    virtual void V75(); virtual void V76(); virtual void V77(); virtual void V78(); virtual void V79();
    virtual void V80(); virtual void V81(); virtual void V82(); virtual void V83(); virtual void V84();
    virtual void V85(); virtual void V86(); virtual void V87();
    virtual void OnClose(OpenReference* pReference, int iFlag);   // 0x160
    char m_pad04[4];
};
struct TaggedRecord {
    int m_iField0;
    RecordTag m_kTag;                           // +0x04
};
struct ContentsSink {
    void Play(int iKind);                       // 0x00632270
};
struct ContentsRoot {
    char m_pad00[0x2E8];
    ContentsSink* m_pSink;                      // +0x2E8
};
extern ContentsRoot* g_pContentsRoot;           // 0x007c67dc

void UI_CloseContentsMenu() {                   // 0x005b46b0
    Element* pMenu = UI_FindMenu(g_idMenuContents);
    if (pMenu) {
        if (g_pContentsUnknown) FUN_005b7c50();
        Element* pOpen = UI_FindMenu(g_idMenuContents);
        UI_SaveMenuPosition(pOpen, 0);
        PropertyKey kKey = *(PropertyKey*)&g_idMenuContents_ObjectRefr;
        OpenReference* pReference = (OpenReference*)pOpen->GetProperty(kKey, 8, 0, 0).m_pPointer;
        if (((TaggedRecord*)pReference->m_pRecord)->m_kTag.GetTag() == 0x544E4F43) {
            ((ContainerRecordView*)pReference->m_pRecord)->OnClose(pReference, 0);
        }
        g_pContentsRoot->m_pSink->Play(4);
        LeaveServiceMode((unsigned short)g_idMenuContents);
        if (pOpen) DebugTrace(pOpen, UI_GetIDName(g_idMenuContents));
        delete pMenu;
    }
}

extern UI_ID g_idPartHyperText_dialog;          // 0x007d7c80
extern int g_iTargetOwner;                      // 0x007d356c
void __cdecl UI_SelectDialogueLink(int iOwner, void* pTarget);   // 0x005c0960

bool UI_ClickDialogTopic(const char* pcOwner, int iFirst, int iSecond, int iThird, Element* pSource) {   // 0x005bfab0
    if (*pcOwner == 'X' && pSource->m_cTag == 'X') {
        PropertyKey kKey;
        kKey.m_id = g_idPartHyperText_dialog;
        void* pTarget = pSource->GetProperty(kKey, 8, 0, 0).m_pPointer;
        UI_SelectDialogueLink(g_iTargetOwner, pTarget);
    } else {
        DebugTrace("@#$ DANGER WILL ROBINSON! Bad target pointer in MenuDialog::OnClickTopic!");
    }
    return true;
}
