// The game menu's buttons (load, new, exit), the save menu close, item list
// sliders and related handlers. Function names are working names unless a
// header already has them.
#include <math.h>
#include <game/game.h>
#include <game/global_variable.h>
#include <game/mobile.h>
#include <game/sound.h>
#include <game/audio_controller.h>
#include <game/ui.h>
#include <game/world_controller.h>

Element* __cdecl UI_FindMenu(UI_ID id);         // 0x00595370

extern UI_ID g_idMenuSave;                      // 0x007d5c20
extern UI_ID g_idMenuSave_SaveScroll;           // 0x007d5c0c
extern UI_ID g_idMenuSave_file;                 // 0x007d5bd2
struct SaveFileEntry {
    ~SaveFileEntry();                           // 0x004b4140
};
struct ElementRange {
    char m_pad00[0x1C];
    Element** m_ppFirst;                        // +0x1C
    Element** m_ppLast;                         // +0x20
};
ElementRange* __cdecl UI_GetScrollEntries(Element* pScroll);   // 0x00649ca0
void __cdecl UI_OpenGameMenu(int iUnknown);     // 0x005fc540

bool UI_CancelSaveMenu() {                      // 0x00611c70
    if (g_pWorldController->m_pGvarCharGenState->m_fValue != 0.0f) {
        Element* pMenu = UI_FindMenu(g_idMenuSave);
        if (pMenu) {
            ElementRange* pRange = UI_GetScrollEntries(pMenu->Get58(g_idMenuSave_SaveScroll));
            for (Element** pp = pRange->m_ppFirst; pp != pRange->m_ppLast; pp++) {
                Element* pEntry = *pp;
                PropertyKey kKey;
                kKey.m_id = g_idMenuSave_file;
                SaveFileEntry* pFile = (SaveFileEntry*)pEntry->GetProperty(kKey, 8, 0, 0).m_pPointer;
                if (pFile) delete pFile;
            }
            pMenu->RemoveProperty((Property)0xFFFF8047);
            delete pMenu;
        }
        UI_OpenGameMenu(0);
    }
    return true;
}

extern bool g_bUnknown7D4194;                   // 0x007d4194
extern UI_ID g_idMenuOptions;                   // 0x007d4f10
extern UI_ID g_idMenuDialog;                      // 0x007d3442
void __cdecl UI_ShowQuestionBox(const char* pcText, const char* pcFirst, ...);   // 0x005f1aa0
void __cdecl UI_ShowLoadGameMenu();             // 0x00611540
void __cdecl UI_DetachOptionsBackground(Element* pMenu);      // 0x005fcb30

bool UI_OptionsLoadButton() {                   // 0x005fcf90
    g_pWorldController->m_pMenuController->PlayMenuClick();
    if (g_bUnknown7D4194) {
        UI_ShowQuestionBox((const char*)g_pWorldController->GetGameSettingValue(0x33E),
            (const char*)g_pWorldController->GetGameSettingValue(0x1A), 0);
    } else if (g_pWorldController->m_pGvarCharGenState->m_fValue == -1.0f && !UI_FindMenu(g_idMenuDialog)
        && !(g_pWorldController->GetMobilePlayer() && g_pWorldController->GetMobilePlayer()->IsDyingOrDeadAnim())) {
        Element* pMenu = UI_FindMenu(g_idMenuOptions);
        if (pMenu) pMenu->HideWithEvent(true);
        UI_ShowLoadGameMenu();
    } else {
        UI_ShowMessageBox((const char*)g_pWorldController->GetGameSettingValue(0x59), 0, true);
    }
    return true;
}

void __cdecl UI_DetachOptionsBackground(Element* pMenu);      // 0x005fcb30
struct MenuModes {
    void LeaveMenuMode(UI_ID id);               // 0x00596680
};

bool UI_OptionsNewButton() {                    // 0x005fdcd0
    if ((g_pWorldController && g_pWorldController->GetMobilePlayer()
            && g_pWorldController->GetMobilePlayer()->IsDyingOrDeadAnim())
        || g_pWorldController->m_pGvarCharGenState->m_fValue == 0.0f) {
        return true;
    }
    g_pWorldController->m_pMenuController->PlayMenuClick();
    if (g_bUnknown7D4194) {
        UI_ShowQuestionBox((const char*)g_pWorldController->GetGameSettingValue(0x33E),
            (const char*)g_pWorldController->GetGameSettingValue(0x1A), 0);
        return true;
    }
    {
        Element* pMenu = UI_FindMenu(g_idMenuOptions);
        if (pMenu) {
            pMenu->RemoveProperty((Property)0xFFFF8047);
            UI_DetachOptionsBackground(pMenu);
            delete pMenu;
        }
        ((MenuModes*)g_pWorldController->m_pMenuController)->LeaveMenuMode(g_idMenuOptions);
    }
    return true;
}

extern UI_ID g_idMenuMulti;                     // 0x007d4ab0
extern UI_ID g_idMenuMulti_npc_health_bar;         // 0x007d4b20
extern UI_ID g_idPartFillbar_max;               // 0x007d7ad6
extern UI_ID g_idPartFillbar_current;           // 0x007d7ad8
extern UI_ID g_idPartFillbar_alpha;             // 0x007d7b30
extern float g_fFillShowSeconds;                // 0x007b8a34
struct HealthStatistic {
    virtual float GetCurrent();                 // 0x00
    float GetRatio();                           // 0x00401030
};

static inline void SetFloatProperty(Element* pElement, const UI_ID& idProperty, float fValue) {
    PropertyValue kValue;
    kValue.m_fFloat = fValue;
    pElement->SetProperty((Property)idProperty, kValue, 2);
}

void UI_ShowNPCHealth(HealthStatistic* pHealth) {   // 0x005f73d0
    Element* pMenu = UI_FindMenu(g_idMenuMulti);
    if (pMenu) {
        Element* pBar = pMenu->Get58(g_idMenuMulti_npc_health_bar);
        if (pBar) {
            pMenu->TimingUpdate();
            PropertyValue kMax;
            kMax.m_fFloat = pHealth->GetRatio();
            pBar->SetProperty((Property)(unsigned short)g_idPartFillbar_max, kMax, 2);
            SetFloatProperty(pBar, g_idPartFillbar_current, pHealth->GetCurrent());
            SetFloatProperty(pBar, g_idPartFillbar_alpha, 1.0f);
            pBar->m_fAlpha = 1.0f;
            pBar->m_bFlagColourChanged = true;
            pBar->SetFlag57F2(1);
            g_fFillShowSeconds = g_pWorldController->GetFloatGameSetting(0x4D2);
            pMenu->PerformLayout(1);
        }
    }
}

extern UI_ID g_idPartHyperText_pressed_red;                // 0x007d7d64
extern UI_ID g_idPartHyperText_pressed_green;              // 0x007d7d4c
extern UI_ID g_idPartHyperText_pressed_blue;               // 0x007d7cc8
extern UI_ID g_idPartHyperText_pressed_alpha;              // 0x007d7d54
extern UI_ID g_idPartHyperText_last_link;             // 0x007d7ce8

static inline void SetRed(Element* pElement, float fValue) {
    pElement->m_fRed = fValue;
    pElement->m_bFlagColourChanged = true;
}
static inline void SetGreen(Element* pElement, float fValue) {
    pElement->m_fGreen = fValue;
    pElement->m_bFlagColourChanged = true;
}
static inline void SetBlue(Element* pElement, float fValue) {
    pElement->m_fBlue = fValue;
    pElement->m_bFlagColourChanged = true;
}
static inline void SetAlpha(Element* pElement, float fValue) {
    pElement->m_fAlpha = fValue;
    pElement->m_bFlagColourChanged = true;
}

bool UI_ApplyElementColour(Element* pSource, int iA, int iB, int iC, Element* pTarget) {   // 0x00640eb0
    pSource->GetTopLevelParent();
    PropertyKey kRed = *(PropertyKey*)&g_idPartHyperText_pressed_red;
    SetRed(pTarget, pSource->GetProperty(kRed, 2, 0, 0).m_fFloat);
    PropertyKey kGreen = *(PropertyKey*)&g_idPartHyperText_pressed_green;
    SetGreen(pTarget, pSource->GetProperty(kGreen, 2, 0, 0).m_fFloat);
    PropertyKey kBlue = *(PropertyKey*)&g_idPartHyperText_pressed_blue;
    SetBlue(pTarget, pSource->GetProperty(kBlue, 2, 0, 0).m_fFloat);
    PropertyKey kAlpha = *(PropertyKey*)&g_idPartHyperText_pressed_alpha;
    SetAlpha(pTarget, pSource->GetProperty(kAlpha, 2, 0, 0).m_fFloat);
    pSource->SetProperty((Property)(unsigned short)g_idPartHyperText_last_link, (int)pTarget, 8);
    g_pWorldController->m_pSoundMenuClick->Play(0, g_pWorldController->m_pAudioController->m_ucVolumeMaster, 1.0f, true);
    pTarget->UpdateSceneColour();
    pTarget->UpdateSceneNodeIfShown(false);
    return true;
}

extern UI_ID g_idMenuSwimFillBar;              // 0x007d71d0
extern UI_ID g_idMenuSwimFillBar_fillbar;             // 0x007d718c
Element* __cdecl UI_FindHelpLayerMenu(UI_ID id);        // 0x00595a10
void __cdecl UI_UpdateSwimFillBar();   // 0x00630190

void UI_UpdateSwimFill(float fCurrent) {                   // 0x006300e0
    Element* pMenu = UI_FindHelpLayerMenu(g_idMenuSwimFillBar);
    if (pMenu) {
        PropertyKey kFill = *(PropertyKey*)&g_idMenuSwimFillBar_fillbar;
        Element* pBar = (Element*)pMenu->GetProperty(kFill, 8, 0, 0).m_pPointer;
        PropertyKey kKey;
        kKey.m_id = g_idPartFillbar_current;
        if (fabs(pBar->GetProperty(kKey, 2, 0, 0).m_fFloat - fCurrent) > 0.0001f) {
            PropertyValue kValue;
            kValue.m_fFloat = fCurrent;
            pBar->SetProperty((Property)(unsigned short)g_idPartFillbar_current, kValue, 2);
            UI_UpdateSwimFillBar();
            if (pMenu->m_iUpdateReqTimestamp == 0) {
                pMenu->TimingUpdate();
                pMenu->PerformLayout(1);
            }
        }
    }
}

extern UI_ID g_idMenuQuick;                  // 0x007d55cc
extern UI_ID g_idMenuQuick_selectedquickkey;            // 0x007d55fa
extern UI_ID g_idMenuMessage;                   // 0x007d492c
extern UI_ID g_idMenuMessage_on_result;         // 0x007d4964
void QuickKeyQuestionAnswered();                // 0x00607540

bool UI_AskAssignQuickKey(int iA, int iB, int iC, int iD, int iValue) {   // 0x006076c0
    Element* pMenu = UI_FindMenu(g_idMenuQuick);
    if (!pMenu) return true;
    pMenu->SetProperty((Property)(unsigned short)g_idMenuQuick_selectedquickkey, iValue, 8);
    g_pWorldController->m_pSoundMenuClick->Play(0, g_pWorldController->m_pAudioController->m_ucVolumeMaster, 1.0f, true);
    UI_ShowQuestionBox((const char*)g_pWorldController->GetGameSettingValue(0x358),
        (const char*)g_pWorldController->GetGameSettingValue(0x359),
        (const char*)g_pWorldController->GetGameSettingValue(0x35A),
        (const char*)g_pWorldController->GetGameSettingValue(0x35B),
        (const char*)g_pWorldController->GetGameSettingValue(0x34), 0);
    Element* pMessage = UI_FindMenu(g_idMenuMessage);
    pMessage->TimingUpdate();
    pMessage->SetProperty((Property)(unsigned short)g_idMenuMessage_on_result, (int)QuickKeyQuestionAnswered, 0x20);
    pMessage->PerformLayout(1);
    return true;
}
