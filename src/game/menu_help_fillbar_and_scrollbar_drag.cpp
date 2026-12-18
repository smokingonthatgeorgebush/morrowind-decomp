// The help menu's charge bar and the scroll bar's drag and held-button
// repeat. Function names are working names.
#include <game/audio_controller.h>
#include <game/item_data.h>
#include <game/magic.h>
#include <game/object.h>
#include <game/sound.h>
#include <game/ui.h>
#include <game/world_controller.h>

extern UI_ID g_idPartHelpMenu_fillbar;          // 0x007d7c52
extern UI_ID g_idPartFillbar_current;           // 0x007d7ad8
Element* __cdecl UI_FindHelpLayerMenu(UI_ID id);   // 0x00595a10

// NOT MATCHING YET (0x00592e10): 150 bytes for 165; the original pushes ebx after
// the early test and copies the charge through the FPU. Tried: a ternary, split
// branches, nested and early-return guards.
void __stdcall UI_UpdateHelpCharge(Object* pItem, ItemData* pData, int iUnused) {   // 0x00592e10
    Element* pMenu = UI_FindHelpLayerMenu((UI_ID)0xFFFF8105);
    if (pMenu) {
        if (pItem->GetEnchantment()) {
            Enchantment* pEnchantment = pItem->GetEnchantment();
            Element* pBar = pMenu->Get58(g_idPartHelpMenu_fillbar);
            pMenu->TimingUpdate();
            if (pBar) {
                float fCharge = pData ? pData->m_fCharge : (float)pEnchantment->m_usMaxCharge;
                PropertyValue kCharge;
                kCharge.m_fFloat = fCharge;
                pBar->SetProperty((Property)(unsigned short)g_idPartFillbar_current, kCharge, 2);
                pMenu->PerformLayout(1);
            }
        }
    }
}

extern UI_ID g_idPartScrollBar_flow;            // 0x007d7ff0
extern UI_ID g_idPartScrollBar_curr_x;          // 0x007d80f0
extern bool g_b7D207D;                          // 0x007d207d

// NOT MATCHING YET (0x00647230): 275 bytes for 280; the original keeps the element
// in ebx and multiplies with fld/fimul. Tried: compound assignment, both operand
// orders, a reference to the returned value and inline scaling helpers.
// Retried with named PropertyKey locals: still differs.
bool UI_DragScrollBar(Element* pElement, int iX, int iY) {   // 0x00647230
    Element* pTop = pElement->GetTopLevelParent();
    if (pTop->GetPropertyType((int)0xFFFF80B0)) {
        iX = (int)(iX * pTop->GetProperty((int)0xFFFF80B0, 2, 0, 0).m_fFloat);
        iY = (int)(iY * pTop->GetProperty((int)0xFFFF80B0, 2, 0, 0).m_fFloat);
    }
    PropertyKey kFlow = *(PropertyKey*)&g_idPartScrollBar_flow;
    if ((unsigned short)pElement->GetProperty(kFlow, 0x10, 0, 0).m_iInteger == 0x80CC) {
        pElement->SetProperty((Property)(unsigned short)g_idPartScrollBar_curr_x,
            pElement->GetProperty((int)0xFFFF801B, 1, 0, 0).m_iInteger - iY, 1);
    } else {
        pElement->SetProperty((Property)(unsigned short)g_idPartScrollBar_curr_x,
            iX - pElement->GetProperty((int)0xFFFF801A, 1, 0, 0).m_iInteger, 1);
    }
    g_b7D207D = true;
    g_pWorldController->m_pSoundMenuClick->Play(0,
        g_pWorldController->m_pAudioController->m_ucVolumeMaster, 1.0f, true);
    return true;
}

extern UI_ID g_idPartScrollBar_timer;           // 0x007d8088
extern UI_ID g_idPartScrollBar_acceltimer;      // 0x007d7fcc
void __cdecl UI_UpdateScrollBar(Element* pElement, int iA, int iB, int iC, Element* pSource);   // 0x00647a60

bool UI_HoldScrollButton(Element* pElement, int iA, int iB, int iC, Element* pSource) {   // 0x00647970
    PropertyKey kTimer = *(PropertyKey*)&g_idPartScrollBar_timer;
    float fTimer = pElement->GetProperty(kTimer, 2, 0, 0).m_fFloat;
    PropertyKey kAccel = *(PropertyKey*)&g_idPartScrollBar_acceltimer;
    float fAccel = pElement->GetProperty(kAccel, 2, 0, 0).m_fFloat;
    float fTime = g_pWorldController->m_fDeltaTime;
    fTime += fTimer;
    fTimer = fTime;
    if (fTimer > 0.05f) {
        UI_UpdateScrollBar(pElement, iA, iB, iC, pSource);
        fTimer = 0.0f;
        fAccel += 0.5f;
        if (fAccel > 3.0f) fAccel = 3.0f;
    }
    PropertyValue kNewTimer;
    kNewTimer.m_fFloat = fTimer;
    pElement->SetProperty((Property)(unsigned short)g_idPartScrollBar_timer, kNewTimer, 2);
    PropertyValue kNewAccel;
    kNewAccel.m_fFloat = fAccel;
    pElement->SetProperty((Property)(unsigned short)g_idPartScrollBar_acceltimer, kNewAccel, 2);
    return true;
}
