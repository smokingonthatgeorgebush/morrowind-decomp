// Barter price spinners, the journal bookmarks, book and enchantment menu
// clicks and the weight bar. Function names are working names unless a header
// already has them.
#include <stdlib.h>
#include <game/ui.h>

#pragma intrinsic(abs)

extern "C" __declspec(dllimport) int __cdecl sprintf(char* pcBuffer, const char* pcFormat, ...);

Element* __cdecl UI_FindMenu(UI_ID id);         // 0x00595370

struct ScratchBuffers {
    char* Get();                                // 0x004d51b0
    char* GetSecond();                          // 0x004d51e0
};
extern ScratchBuffers g_kScratchBuffers;        // 0x007cb478
struct PriceGame {
    const char* GetSettingText(int iID);        // 0x0040f930
    char m_pad00[0x2C];
    float m_fFrameTime;                         // +0x2C
};
extern PriceGame* g_pPriceGame;                 // 0x007c67dc
struct PriceElement {
    void ClearText();                           // 0x00578820
    void SetText(short sProperty, const char* pcText, int iFirst, int iSecond);   // 0x00588be0
};
extern UI_ID g_idMenuBarter;                    // 0x007d2704
extern UI_ID g_idMenuBarter_Price;              // 0x007d2724
extern UI_ID g_idMenuBarter_pressed;            // 0x007d26aa
extern int g_iBarterPrice;                      // 0x007d287c
extern int g_dwUnknown7D2874;                   // 0x007d2874: repeat count

bool UI_BarterPriceDown(int iA, int iB, int iC, int iD, int iE) {   // 0x005a73d0
    Element* pMenu = UI_FindMenu(g_idMenuBarter);
    if (pMenu) {
        pMenu->TimingUpdate();
        if (g_iBarterPrice < 0) g_iBarterPrice--;
        else g_iBarterPrice++;
        char* pcCaption = g_kScratchBuffers.Get();
        char* pcValue = g_kScratchBuffers.GetSecond();
        int iAmount = abs(g_iBarterPrice);
        if (g_iBarterPrice < 0) sprintf(pcCaption, "%s", g_pPriceGame->GetSettingText(0x317));
        else sprintf(pcCaption, "%s", g_pPriceGame->GetSettingText(0x318));
        sprintf(pcValue, "%d", iAmount);
        PriceElement* pPrice = (PriceElement*)pMenu->Get58(g_idMenuBarter_Price);
        pPrice->ClearText();
        pPrice->SetText(0x80B4, pcCaption, 0, 0);
        pPrice->SetText(0x80B4, pcValue, 0, 0);
        pMenu->PerformLayout(1);
    }
    return true;
}

bool UI_BarterPriceUp(int iA, int iB, int iC, int iD, int iE) {   // 0x005a74c0
    Element* pMenu = UI_FindMenu(g_idMenuBarter);
    if (pMenu) {
        pMenu->TimingUpdate();
        if (g_iBarterPrice < 0) g_iBarterPrice++;
        else g_iBarterPrice--;
        int iAmount = abs(g_iBarterPrice);
        char* pcCaption = g_kScratchBuffers.Get();
        char* pcValue = g_kScratchBuffers.GetSecond();
        if (g_iBarterPrice < 0) sprintf(pcCaption, "%s", g_pPriceGame->GetSettingText(0x317));
        else sprintf(pcCaption, "%s", g_pPriceGame->GetSettingText(0x318));
        sprintf(pcValue, "%d", iAmount);
        PriceElement* pPrice = (PriceElement*)pMenu->Get58(g_idMenuBarter_Price);
        pPrice->ClearText();
        pPrice->SetText(0x80B4, pcCaption, 0, 0);
        pPrice->SetText(0x80B4, pcValue, 0, 0);
        pMenu->PerformLayout(1);
    }
    return true;
}

bool UI_BarterPriceDownHeld(int iA, int iB, int iC, int iD, int iE) {   // 0x005a7b70
    Element* pMenu = UI_FindMenu(g_idMenuBarter);
    if (pMenu) {
        PropertyKey kKey;
        kKey.m_id = g_idMenuBarter_pressed;
        int iHeld = pMenu->GetProperty(kKey, 1, 0, 0).m_iInteger;
        g_dwUnknown7D2874++;
        iHeld += (int)(g_pPriceGame->m_fFrameTime * 100.0f);
        if (iHeld > 10) {
            UI_BarterPriceDown(iA, iB, iC, iD, iE);
            pMenu->SetProperty((Property)(unsigned short)g_idMenuBarter_pressed, g_dwUnknown7D2874, 1);
        } else {
            pMenu->SetProperty((Property)(unsigned short)g_idMenuBarter_pressed, iHeld, 1);
        }
    }
    return true;
}

bool UI_BarterPriceUpHeld(int iA, int iB, int iC, int iD, int iE) {   // 0x005a7c40
    Element* pMenu = UI_FindMenu(g_idMenuBarter);
    g_dwUnknown7D2874++;
    if (pMenu) {
        PropertyKey kKey;
        kKey.m_id = g_idMenuBarter_pressed;
        int iHeld = pMenu->GetProperty(kKey, 1, 0, 0).m_iInteger;
        iHeld += (int)(g_pPriceGame->m_fFrameTime * 100.0f);
        if (iHeld > 10) {
            UI_BarterPriceUp(iA, iB, iC, iD, iE);
            pMenu->SetProperty((Property)(unsigned short)g_idMenuBarter_pressed, g_dwUnknown7D2874, 1);
        } else {
            pMenu->SetProperty((Property)(unsigned short)g_idMenuBarter_pressed, iHeld, 1);
        }
    }
    return true;
}

extern bool g_bUnknown7D3E14;                   // 0x007d3e14: the journal is open
extern bool g_bUnknown7D3E15;                   // 0x007d3e15: quest list shown
extern UI_ID g_idMenuJournal;                   // 0x007d3dc0
extern UI_ID g_idMenuJournal_button_bookmark_quests_all_idle;      // 0x007d3ce2
extern UI_ID g_idMenuJournal_button_bookmark_quests_all_over;      // 0x007d3cde
extern UI_ID g_idMenuJournal_button_bookmark_quests_all_pressed;   // 0x007d3de0
extern UI_ID g_idMenuJournal_button_bookmark_quests_active_idle;   // 0x007d3dfc
extern UI_ID g_idMenuJournal_button_bookmark_quests_active_over;   // 0x007d3d7c
extern UI_ID g_idMenuJournal_button_bookmark_quests_active_pressed;// 0x007d3d48

bool UI_JournalBookmarkState(int iFirst, unsigned short usEvent) {      // 0x005d7b40
    if (!g_bUnknown7D3E14) return true;
    Element* pMenu = UI_FindMenu(g_idMenuJournal);
    bool bWaiting = pMenu->m_iUpdateReqTimestamp != 0;
    pMenu->TimingUpdate();
    Element* pIdle = g_bUnknown7D3E15 ? pMenu->Get58(g_idMenuJournal_button_bookmark_quests_all_idle)
        : pMenu->Get58(g_idMenuJournal_button_bookmark_quests_active_idle);
    if (usEvent == 0x8032) pIdle->SetFlag57F2(1);
    else pIdle->SetFlag57F2(0);
    Element* pOver = g_bUnknown7D3E15 ? pMenu->Get58(g_idMenuJournal_button_bookmark_quests_all_over)
        : pMenu->Get58(g_idMenuJournal_button_bookmark_quests_active_over);
    if (usEvent == 0x8033) pOver->SetFlag57F2(1);
    else pOver->SetFlag57F2(0);
    Element* pPressed = g_bUnknown7D3E15 ? pMenu->Get58(g_idMenuJournal_button_bookmark_quests_all_pressed)
        : pMenu->Get58(g_idMenuJournal_button_bookmark_quests_active_pressed);
    if (usEvent == 0x8034) pPressed->SetFlag57F2(1);
    else pPressed->SetFlag57F2(0);
    if (!bWaiting && pMenu->m_iUpdateReqTimestamp) pMenu->PerformLayout(1);
    return true;
}

extern UI_ID g_idMenuBook;                      // 0x007d2a18
extern Reference* g_pBookReference;             // 0x007d2b24
extern bool g_bBookKeepMenuMode;                // 0x007d2b28
void __cdecl UI_ClearMagicLists();              // 0x005ad630
bool __cdecl CancelDeferredCall(int iA, int iB, int iC, int iD, int iE);   // 0x005d25b0
void __cdecl LeaveServiceMode(int iID);         // 0x00595270
class Reference {
public:
    void Activate(Reference* pActivator, int iFlag);   // 0x004e9610
};
struct BookPlayer {
    char m_pad00[0x14];
    Reference* m_pReference;                    // +0x14
};
struct MenuSoundPlayer {
    void Play(const char* pcName, int iFirst, int iSecond, int iThird, float fVolume, int iFlag);   // 0x0048bcb0
};
extern MenuSoundPlayer* g_pMenuSounds;          // 0x007c67e0
struct BookVolumes {
    char m_pad000[0x290];
    unsigned char m_ucMasterVolume;             // +0x290
    char m_pad291[7];
    unsigned char m_ucEffectVolume;             // +0x298
};
struct BookGame {
    BookPlayer* GetPlayer();                    // 0x0040ff20
    char m_pad00[0x34];
    BookVolumes* m_pSettings;                   // +0x34
};
extern BookGame* g_pBookGame;                   // 0x007c67dc

static inline void DestroyBookMenu() {
    Element* pMenu = UI_FindMenu(g_idMenuBook);
    if (pMenu) delete pMenu;
}

bool UI_TakeBook() {                            // 0x005adb30
    if (UI_FindMenu(g_idMenuBook) && g_pBookReference) {
        BookPlayer* pPlayer = g_pBookGame->GetPlayer();
        g_pBookReference->Activate(pPlayer->m_pReference, 0);
        DestroyBookMenu();
        UI_ClearMagicLists();
        CancelDeferredCall(0, 0, 0, 0, 0);
        g_pMenuSounds->Play("Book close", 0, 0,
            g_pBookGame->m_pSettings->m_ucEffectVolume * g_pBookGame->m_pSettings->m_ucMasterVolume / 250, 1.0f, 0);
        if (g_pBookReference || g_bBookKeepMenuMode) LeaveServiceMode((unsigned short)g_idMenuBook);
        g_pBookReference = 0;
        g_bBookKeepMenuMode = false;
    }
    return true;
}

struct MobileView {
    char m_pad000[0x360];
    int m_iBarterGold;                          // +0x360
};
MobileView* __cdecl GetBarterActor();           // 0x005bfea0
extern int g_iUnknown7D2878;                    // 0x007d2878

bool UI_ShowBarterGold() {                      // 0x005a3b00
    Element* pMenu = UI_FindMenu(g_idMenuBarter);
    int iGold = GetBarterActor()->m_iBarterGold;
    char* pcValue = g_kScratchBuffers.GetSecond();
    if (pMenu) {
        bool bWaiting = pMenu->m_iUpdateReqTimestamp != 0;
        pMenu->TimingUpdate();
        PriceElement* pPrice = (PriceElement*)pMenu->Get58(g_idMenuBarter_Price);
        char* pcCaption = g_kScratchBuffers.Get();
        if (g_iBarterPrice < 0) sprintf(pcCaption, "%s", g_pPriceGame->GetSettingText(0x317));
        else sprintf(pcCaption, "%s", g_pPriceGame->GetSettingText(0x318));
        int iAmount = abs(iGold);
        g_iBarterPrice = iGold;
        sprintf(pcValue, "%d", iAmount);
        pPrice->ClearText();
        pPrice->SetText(0x80B4, pcCaption, 0, 0);
        pPrice->SetText(0x80B4, pcValue, 0, 0);
        if (!bWaiting) pMenu->PerformLayout(1);
    }
    return true;
}

void UI_ShowBarterOffer() {                     // 0x005a5e00
    Element* pMenu = UI_FindMenu(g_idMenuBarter);
    char* pcValue = g_kScratchBuffers.GetSecond();
    if (pMenu) {
        bool bWaiting = pMenu->m_iUpdateReqTimestamp != 0;
        pMenu->TimingUpdate();
        PriceElement* pPrice = (PriceElement*)pMenu->Get58(g_idMenuBarter_Price);
        char* pcCaption = g_kScratchBuffers.Get();
        int iOffer = -g_iUnknown7D2878;
        if (g_iBarterPrice < 0) sprintf(pcCaption, "%s", g_pPriceGame->GetSettingText(0x317));
        else sprintf(pcCaption, "%s", g_pPriceGame->GetSettingText(0x318));
        sprintf(pcValue, "%d", abs(iOffer));
        pPrice->ClearText();
        pPrice->SetText(0x80B4, pcCaption, 0, 0);
        pPrice->SetText(0x80B4, pcValue, 0, 0);
        if (!bWaiting) pMenu->PerformLayout(1);
    }
}

extern UI_ID g_idMenuEnchantment;               // 0x007d36bc
extern UI_ID g_idMenuEnchantment_Item;          // 0x007d358c
extern UI_ID g_idMenuEnchantment_SoulGem;       // 0x007d35a6
extern void (*g_pfnSelectFilter)();             // 0x007d3ca0
void EnchantItemFilter();                       // 0x005c6b40
void EnchantItemPicked();                       // 0x005c6bd0
struct SelectPlayer {
    char m_pad000[0x560];
    void* m_pInventory;                         // +0x560
};
struct SelectGame {
    SelectPlayer* GetPlayer();                  // 0x0040ff20
    const char* GetSettingText(int iID);        // 0x0040f930
};
extern SelectGame* g_pSelectGame;               // 0x007c67dc
void __cdecl TES3_UI_showInventorySelectMenu(void* pInventory, void (*pfnPicked)(), const char* pcTitle);   // 0x005d35b0
void __cdecl FUN_005c5490(int iA, int iB, int iC, int iD, Element* pElement);   // 0x005c5490

bool UI_ClickEnchantItem(int iA, int iB, int iC, int iD) {   // 0x005c3080
    Element* pMenu = UI_FindMenu(g_idMenuEnchantment);
    if (pMenu) {
        Element* pItem = pMenu->Get58(g_idMenuEnchantment_Item);
        if (pItem) {
            PropertyKey kKey;
            kKey.m_id = g_idMenuEnchantment_SoulGem;
            if (pItem->GetProperty(kKey, 8, 0, 0).m_pPointer) {
                pMenu->Get58(g_idMenuEnchantment_Item);
                FUN_005c5490(iA, iB, iC, iD, pMenu->Get58(g_idMenuEnchantment_Item));
            } else {
                g_pfnSelectFilter = EnchantItemFilter;
                void* pInventory = g_pSelectGame->GetPlayer()->m_pInventory;
                TES3_UI_showInventorySelectMenu(pInventory, EnchantItemPicked, g_pSelectGame->GetSettingText(0x323));
            }
        }
    }
    return true;
}

extern UI_ID g_idPartFillbar_current;                // 0x007d7ad8
extern UI_ID g_idPartFillbar_max;           // 0x007d7ad6
extern UI_ID g_idMenuInventory;                 // 0x007d3988
extern UI_ID g_idMenuInventory_Weightbar;         // 0x007d3a64
struct FatigueStatistic {
    virtual float GetCurrent();                 // 0x00
    float GetRatio();                           // 0x00401030
};
struct GaugePlayer {
    char m_pad000[0x2CC];
    FatigueStatistic m_kStatistic;              // +0x2CC
};
struct GaugeGame {
    GaugePlayer* GetPlayer();                   // 0x0040ff20
};
extern GaugeGame* g_pGaugeGame;                 // 0x007c67dc

void UI_UpdateWeightBar() {                // 0x005cd1b0
    if (!UI_FindMenu(g_idMenuBarter)) {
        Element* pMenu = UI_FindMenu(g_idMenuInventory);
        if (pMenu) {
            bool bWaiting = pMenu->m_iUpdateReqTimestamp != 0;
            pMenu->TimingUpdate();
            FatigueStatistic* pStatistic = &g_pGaugeGame->GetPlayer()->m_kStatistic;
            Element* pGauge = pMenu->Get58(g_idMenuInventory_Weightbar);
            if (pGauge) {
                if (pStatistic->GetCurrent() >= 0.0f) {
                    PropertyValue kCurrent;
                    kCurrent.m_fFloat = pStatistic->GetCurrent();
                    pGauge->SetProperty((Property)(unsigned short)g_idPartFillbar_current, kCurrent, 2);
                } else {
                    PropertyValue kEmpty;
                    kEmpty.m_iInteger = 0;
                    pGauge->SetProperty((Property)(unsigned short)g_idPartFillbar_current, kEmpty, 1);
                }
                PropertyValue kMax;
                kMax.m_fFloat = pStatistic->GetRatio();
                pGauge->SetProperty((Property)(unsigned short)g_idPartFillbar_max, kMax, 2);
                if (!bWaiting) pMenu->PerformLayout(1);
            }
        }
    }
}
