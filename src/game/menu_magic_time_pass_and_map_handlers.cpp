// Stopping the time pass menu, clearing the map's last door, the enchantment
// cost, the control rebinding prompt and the magic menu's columns. Function
// names are working names.
#include <math.h>
#include <stdio.h>
#include <vector>
#include <game/game.h>
#include <game/fader.h>
#include <game/input_controller.h>
#include <game/magic.h>
#include <game/mobile.h>
#include <game/mouse_controller.h>
#include <game/shadow_manager.h>
#include <game/string_buffer.h>
#include <game/ui.h>
#include <game/util.h>
#include <game/world_controller.h>

struct DeferredCall {
    Element* m_pElement;
    void (*m_pfnHandler)();
    int m_iUnused;                              // left unset
};
struct CallSink {
    void Push(DeferredCall kCall);              // 0x0058e560
    void Remove(DeferredCall kCall);            // 0x0058e7d0
};
struct ShadowState {
    void Unmark();                              // 0x004350a0
};

extern UI_ID g_idMenuTimePass;                  // 0x007d7448
extern UI_ID g_idMenuTimePass_scrollbar;        // 0x007d74a4
extern UI_ID g_idPartFillbar_current;           // 0x007d7ad8
extern int g_iUnknown7D7534;                    // 0x007d7534: the hours left
extern bool g_bMessageKeepMenuMode;             // 0x007d49e8
extern int g_iUnknown7BC068;                    // 0x007bc068
void __cdecl FUN_00634d40();                    // 0x00634d40
bool UI_RequestMenuModeOff(UI_ID id);           // 0x00595270

void UI_EndTimePass() {                         // 0x00634fa0
    Element* pMenu = UI_FindMenu(g_idMenuTimePass);
    if (pMenu) {
        Element* pSlider = pMenu->Get58(g_idMenuTimePass_scrollbar);
        PropertyKey kCurrent;
        kCurrent.m_id = g_idPartFillbar_current;
        g_iUnknown7D7534 = (int)pSlider->GetProperty(kCurrent, 2, 0, 0).m_fFloat;
        DeferredCall kCall;
        kCall.m_pElement = pMenu;
        kCall.m_pfnHandler = FUN_00634d40;
        if (g_pWorldController->m_bShadows) {
            ((ShadowState*)g_pWorldController->m_pShadowManager)->Unmark();
            ((ShadowManager*)g_pWorldController->m_pShadowManager)->SetUseRealtimeShadows(true);
        }
        ((CallSink*)g_pWorldController->m_pMenuController->m_pMenuInputController)->Remove(kCall);
        delete pMenu;
        g_pWorldController->m_pTransitionFader->FadeIn(0.5f, 0);
        UI_RequestMenuModeOff(g_idMenuTimePass);
        g_bMessageKeepMenuMode = false;
        g_iUnknown7BC068 = -1;
    }
}

extern UI_ID g_idMenuMap;                       // 0x007d45f2
extern UI_ID g_idMenuMap_last_door;             // 0x007d472c
void __cdecl FUN_005eefe0();                    // 0x005eefe0

bool UI_ClearMapDoor(Element* pElement, int iA, int iB, int iC, Element* pSource) {   // 0x005ef550
    DeferredCall kCall;
    kCall.m_pElement = pSource;
    kCall.m_pfnHandler = FUN_005eefe0;
    ((CallSink*)g_pWorldController->m_pMenuController->m_pMenuInputController)->Remove(kCall);
    Element* pMenu = UI_FindMenu(g_idMenuMap);
    PropertyKey kDoor = *(PropertyKey*)&g_idMenuMap_last_door;
    Element* pDoor = (Element*)pMenu->GetProperty(kDoor, 8, 0, 0).m_pPointer;
    if (pDoor) {
        pDoor->SetPaletteColour((UI_ID)0xFFFF80D1);
        pDoor->FUN_00583950();
        pDoor->UpdateSceneNodeIfShown(false);
        PropertyValue kOff;
        kOff.m_iInteger = 0xFFFF80B4;
        pMenu->SetProperty((Property)(unsigned short)g_idMenuMap_last_door, kOff, 0x10);
    }
    return true;
}

extern UI_ID g_idMenuEnchantment;               // 0x007d36bc
extern UI_ID g_idMenuEnchantment_EnchantmentCost;   // 0x007d3628
extern UI_ID g_idMenuEnchantment_Effect;        // 0x007d36ba

void UI_UpdateEnchantmentCost(int iCost) {      // 0x005c6510
    if (iCost) {
        Element* pMenu = UI_FindMenu(g_idMenuEnchantment);
        if (pMenu) {
            pMenu->TimingUpdate();
            Element* pText = pMenu->Get58(g_idMenuEnchantment_EnchantmentCost);
            float fScale = (110.0f - g_pWorldController->GetMobilePlayer()->GetSkillStatistic(9)->GetCurrent()) * 0.01f;
            int iShown = (int)(fScale * iCost);
            if (iShown < 1) iShown = 1;
            char* pcBuffer = g_kThreadSafeStringBuffer.Get();
            sprintf(pcBuffer, "%d", iShown);
            pText->SetProperty((Property)(unsigned short)g_idMenuEnchantment_Effect, iShown, 1);
            pText->SetText(pcBuffer);
            pMenu->PerformLayout(1);
        }
    }
}

extern UI_ID g_idMenuCtrls_key;                 // 0x007d3378
extern UI_ID g_idMenuCtrls_action_number;       // 0x007d33e0
void __cdecl FUN_005f96b0();                    // 0x005f96b0
void __cdecl FUN_005bc900();                    // 0x005bc900

static inline void DimElement(Element* pElement) {
    pElement->m_fAlpha = 0.5f;
    pElement->m_bFlagColourChanged = true;
}

bool UI_BeginRebind(Element* pElement, int iA, int iB, int iC, Element* pSource) {   // 0x005bc800
    Element* pMenu = pElement->GetTopLevelParent();
    Element* pKey = pSource->Get58(g_idMenuCtrls_key);
    if (!pKey) {
        Element* pRow = pSource->m_pParent;
        pKey = pRow->Get58(g_idMenuCtrls_key);
    }
    DimElement(pKey->m_pParent);
    FUN_005f96b0();
    g_pWorldController->m_pInputController->FlushKeyboardInput();
    g_pWorldController->m_pMouseController->SetCursor(-1, 0);
    UI_ShowMessageBox((const char*)g_pWorldController->GetGameSettingValue(0x288), 0, true);
    pMenu->PerformLayout(1);
    pMenu->SetProperty((Property)(unsigned short)g_idMenuCtrls_action_number, (int)pKey, 8);
    PropertyValue kNone;
    kNone.m_iInteger = -1;
    pMenu->SetProperty((Property)(unsigned short)g_idMenuCtrls_key, kNone, 1);
    DeferredCall kCall;
    kCall.m_pElement = pMenu;
    kCall.m_pfnHandler = FUN_005bc900;
    ((CallSink*)g_pWorldController->m_pMenuController->m_pMenuInputController)->Push(kCall);
    return true;
}

extern UI_ID g_idMenuMagic;                     // 0x007d431e
extern UI_ID g_idMenuMagic_spell_names;         // 0x007d43f4
extern UI_ID g_idMenuMagic_spell_costs;         // 0x007d43d0
extern UI_ID g_idMenuMagic_spell_percents;      // 0x007d4354
extern UI_ID g_idMenuMagic_Spell;               // 0x007d431c

static inline bool IsAlwaysSucceeds(const Spell* pSpell) {
    return (pSpell->m_usSpellFlags >> 2) & 1;
}

void UI_UpdateMagicChances() {                  // 0x005e1c70
    Element* pMenu = UI_FindMenu(g_idMenuMagic);
    if (pMenu) {
        pMenu->TimingUpdate();
        char* pcBuffer = g_kThreadSafeStringBuffer.Get();
        Element* pNames = pMenu->Get58(g_idMenuMagic_spell_names);
        Element* pCosts = pMenu->Get58(g_idMenuMagic_spell_costs);
        Element* pPercents = pMenu->Get58(g_idMenuMagic_spell_percents);
        std::vector<Element*>::iterator itPercent = pPercents->m_vChildren.begin();
        std::vector<Element*>::iterator itName = pNames->m_vChildren.begin();
        for (; itName != pNames->m_vChildren.end(); ++itName, ++itPercent) {
            Element* pName = *itName;
            Element* pPercent = *itPercent;
            PropertyKey kSpell = *(PropertyKey*)&g_idMenuMagic_Spell;
            Spell* pSpell = (Spell*)pName->GetProperty(kSpell, 8, 0, 0).m_pPointer;
            if (pSpell) {
                int iChance = (int)floor(pSpell->CalculateCastChance(g_pWorldController->GetMobilePlayer(), true, 0) + 0.5f);
                iChance = iChance > 0 ? iChance : 0;
                if (iChance >= 100) iChance = 100;
                if (IsAlwaysSucceeds(pSpell)) iChance = 100;
                sprintf(pcBuffer, "/%i", iChance);
                pPercent->SetText(pcBuffer);
            }
        }
    }
}

extern UI_ID g_idMenuMagic_item_names;          // 0x007d43dc
extern UI_ID g_idMenuMagic_item_costs;          // 0x007d4300
extern UI_ID g_idMenuMagic_item_percents;       // 0x007d4394
extern UI_ID g_idMenuMagic_Item;                // 0x007d4360

static inline int GetUseCost(Enchantment* pEnchantment) {
    int iCharge = pEnchantment->m_usChargeCost;
    float fScale = (110.0f - g_pWorldController->GetMobilePlayer()->GetSkillValue(9)) * 0.01f;
    return (int)(iCharge * fScale);
}

void UI_UpdateMagicItemCosts() {                // 0x005e1f40
    Element* pMenu = UI_FindMenu(g_idMenuMagic);
    if (pMenu) {
        pMenu->TimingUpdate();
        char* pcBuffer = g_kThreadSafeStringBuffer.Get();
        Element* pNames = pMenu->Get58(g_idMenuMagic_item_names);
        Element* pCosts = pMenu->Get58(g_idMenuMagic_item_costs);
        Element* pPercents = pMenu->Get58(g_idMenuMagic_item_percents);
        std::vector<Element*>::iterator itCost = pCosts->m_vChildren.begin();
        std::vector<Element*>::iterator itName = pNames->m_vChildren.begin();
        for (; itName != pNames->m_vChildren.end(); ++itName, ++itCost) {
            Element* pName = *itName;
            Element* pCost = *itCost;
            PropertyKey kItem = *(PropertyKey*)&g_idMenuMagic_Item;
            Object* pItem = (Object*)pName->GetProperty(kItem, 8, 0, 0).m_pPointer;
            if (pItem) {
                sprintf(pcBuffer, "%d", GetUseCost(pItem->GetEnchantment()));
                pCost->SetText(pcBuffer);
            }
        }
    }
}
