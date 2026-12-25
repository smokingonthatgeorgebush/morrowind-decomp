// Opening the controls menu, the fading NPC health bar and opening a reference
// from the contents menu. Function names are working names.
#include <game/actor_animation_controller.h>
#include <game/game.h>
#include <game/input_controller.h>
#include <game/reference.h>
#include <game/shadow_manager.h>
#include <game/ui.h>
#include <game/world_controller.h>

extern UI_ID g_idMenuMulti_npc_health_bar;      // 0x007d4b20
extern UI_ID g_idPartFillbar_alpha;             // 0x007d7b30
extern float g_fFillShowSeconds;                // 0x007b8a34

static inline void SetAlpha(Element* pElement, float fAlpha) {
    pElement->m_fAlpha = fAlpha;
    pElement->m_bFlagColourChanged = true;
}

void UI_FadeHealthBar() {                       // 0x005f74c0
    if (g_fFillShowSeconds < 0.0f) return;
    Element* pMenu = UI_FindMenu(g_idMenuMulti);
    if (pMenu) {
        Element* pBar = pMenu->Get58(g_idMenuMulti_npc_health_bar);
        if (pBar) {
            float fDelta = g_pWorldController->m_fDeltaTime;
            g_fFillShowSeconds -= fDelta;
            if (g_fFillShowSeconds < 0.0f) {
                pMenu->TimingUpdate();
                PropertyValue kOne;
                kOne.m_fFloat = 1.0f;
                pBar->SetProperty((Property)(unsigned short)g_idPartFillbar_alpha, kOne, 2);
                SetAlpha(pBar, 1.0f);
                pBar->SetFlag57F2(0);
                pMenu->PerformLayout(1);
            } else {
                float fAlpha = (g_fFillShowSeconds / g_pWorldController->GetFloatGameSetting(GMST_fNPCHealthBarFade) + 1.0f) * 0.5f;
                if (fAlpha < 1.0f) {
                    pMenu->TimingUpdate();
                    PropertyValue kAlpha;
                    kAlpha.m_fFloat = fAlpha;
                    pBar->SetProperty((Property)(unsigned short)g_idPartFillbar_alpha, kAlpha, 2);
                    SetAlpha(pBar, fAlpha);
                    pMenu->PerformLayout(1);
                }
            }
        }
    }
}

extern UI_ID g_idMenuCtrls;                     // 0x007d33e8
int __cdecl UI_GetMessageBoxButton();                     // 0x005f2160
Element* __cdecl CreateSkillsMenu(short sID);   // 0x00595400: creates a menu; working name
struct JoystickInput {
    void SelectDevice(int iDevice);             // 0x004073b0
};

bool UI_ShowControlsMenu() {                    // 0x005bc620
    if (UI_GetMessageBoxButton() == 0) {
        InputController* pInput = g_pWorldController->m_pInputController;
        if (pInput->m_iUnknown18F0) {
            ((JoystickInput*)pInput)->SelectDevice(2);
        } else {
            ((JoystickInput*)pInput)->SelectDevice(1);
        }
        if (g_pGame) g_pGame->SaveOptions();
        Element* pMenu = UI_FindMenu(g_idMenuCtrls);
        if (pMenu) delete pMenu;
        pMenu = UI_FindMenu(g_idMenuCtrls);
        if (!pMenu) {
            pMenu = CreateSkillsMenu(g_idMenuCtrls);
            UI_BuildControlsMenu(pMenu);
            pMenu->SetProperty(UI_PROPERTY_SCROLL_UP, (int)UI_ScrollStepEvent, 0x20);
            pMenu->SetProperty(UI_PROPERTY_SCROLL_DOWN, (int)UI_ScrollStepEvent, 0x20);
            pMenu->SetProperty(UI_PROPERTY_BECOME_FRONT, (int)ReturnTrueHandler, 0x20);
        }
        pMenu->TimingUpdate();
        pMenu->PerformLayout(1);
        UI_SetOptionsPage(2);
        pMenu->TimingUpdate();
        pMenu->PerformLayout(1);
    }
    return true;
}

extern UI_ID g_idMenuContents_ObjectRefr;       // 0x007d3048
void __cdecl UI_TakeAllContents(int iA, int iB, int iC, int iD, int iE);   // 0x005b7040
struct ShadowState {
    void Unmark();                              // 0x004350a0
};
struct ReferenceOpener {
    bool Open(bool bA, bool bB, bool bC);       // 0x004ebcf0
};

bool UI_OpenContentsReference(int iA, int iB, int iC, int iD, int iE) {   // 0x005b7b60
    Element* pMenu = UI_FindMenu(g_idMenuContents);
    bool bShadows = false;
    if (pMenu) {
        if (((ShadowManager*)g_pWorldController->m_pShadowManager)->m_bUseRealtimeShadows) bShadows = true;
        PropertyKey kReference = *(PropertyKey*)&g_idMenuContents_ObjectRefr;
        ReferenceOpener* pReference = (ReferenceOpener*)pMenu->GetProperty(kReference, 8, 0, 0).m_pPointer;
        UI_TakeAllContents(iA, iB, iC, iD, iE);
        if (pReference) {
            if (bShadows) ((ShadowManager*)g_pWorldController->m_pShadowManager)->SetUseRealtimeShadows(false);
            if (!pReference->Open(true, true, true)) {
                UI_ShowMessageBox((const char*)g_pWorldController->GetGameSettingValue(GMST_sDisposeCorpseFail), 0, true);
            }
            if (bShadows) {
                ((ShadowState*)g_pWorldController->m_pShadowManager)->Unmark();
                ((ShadowManager*)g_pWorldController->m_pShadowManager)->SetUseRealtimeShadows(true);
            }
        }
    }
    return true;
}
