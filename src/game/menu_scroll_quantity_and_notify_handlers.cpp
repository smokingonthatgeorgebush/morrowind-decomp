// Closing a scroll, the quantity menu's OK button, the save list's new entry,
// the notification positions, the drag menu's click and a stat row. Function
// names are working names.
#include <stdio.h>
#include <vector>
#include <game/game.h>
#include <game/audio_controller.h>
#include <game/data_handler.h>
#include <game/global_variable.h>
#include <game/mobile.h>
#include <game/reference.h>
#include <game/sound.h>
#include <game/string_buffer.h>
#include <game/ui.h>
#include <game/world_controller.h>

extern UI_ID g_idMenuScroll;                    // 0x007d5e38
extern class Reference* g_pScrollReference;           // 0x007d5ef4: the scroll being read
extern bool g_bUnknown7D5EF0;                   // 0x007d5ef0
void __cdecl UI_ClearMagicLists();              // 0x005ad630
bool CancelDeferredCall(int iA, int iB, int iC, int iD, int iE);   // 0x005d25b0

bool UI_TakeScroll() {                          // 0x00613c90
    if (UI_FindMenu(g_idMenuScroll)) {
        if (g_pScrollReference) {
            MobilePlayer* pPlayer = g_pWorldController->GetMobilePlayer();
            g_pScrollReference->Activate(pPlayer->m_pReference, 0);
        }
        UI_FindMenu(g_idMenuInventory);
        CancelDeferredCall(0, 0, 0, 0, 0);
        if (g_pScrollReference || g_bUnknown7D5EF0) {
            UI_RequestMenuModeOff(g_idMenuScroll);
        }
        g_pScrollReference = 0;
        g_bUnknown7D5EF0 = false;
        Element* pMenu = UI_FindMenu(g_idMenuScroll);
        if (pMenu) delete pMenu;
        g_pScrollReference = 0;
        UI_ClearMagicLists();
        AudioController* pAudio = g_pWorldController->m_pAudioController;
        g_pDataHandler->AddSoundById("Scroll", 0, 0,
            pAudio->m_ucVolumeEffects * pAudio->m_ucVolumeMaster / 250, 1.0f, 0);
    }
    return true;
}

extern UI_ID g_idMenuQuantity;                  // 0x007d5280
extern UI_ID g_idMenuQuantity_scrollbar;        // 0x007d52ee
extern UI_ID g_idMenuQuantity_iamount;          // 0x007d52ec
extern UI_ID g_idMenuQuantity_func;             // 0x007d524c
extern UI_ID g_idPartScrollBar_current;         // 0x007d8078
typedef void (__cdecl* QuantityCallback)(Element* pSource, int iKey, int iA, int iB, Element* pElement);

bool UI_ConfirmQuantity() {                     // 0x006039b0
    Element* pMenu = UI_FindMenu(g_idMenuQuantity);
    Element* pSlider = pMenu->Get58(g_idMenuQuantity_scrollbar);
    PropertyKey kCurrent;
    kCurrent.m_id = g_idPartScrollBar_current;
    int iAmount = pSlider->GetProperty(kCurrent, 1, 0, 0).m_iInteger + 1;
    if (pSlider->GetPropertyType((unsigned short)g_idPartScrollBar_current) == 2) {
        PropertyKey kFloat;
        kFloat.m_id = g_idPartScrollBar_current;
        iAmount = (int)(pSlider->GetProperty(kFloat, 2, 0, 0).m_fFloat + 1.0f);
    }
    pMenu->SetProperty((Property)(unsigned short)g_idMenuQuantity_iamount, iAmount, 1);
    QuantityCallback pCallback = (QuantityCallback)pMenu->GetProperty((unsigned short)g_idMenuQuantity_func, 0x20, 0, 0).m_pPointer;
    if (pCallback) pCallback(pMenu, UI_PROPERTY_NULL, 0, 0, pMenu);
    Element* pOpen = UI_FindMenu(g_idMenuQuantity);
    if (pOpen) delete pOpen;
    return true;
}

extern bool g_bUnknown7BA3EC;                   // 0x007ba3ec
extern UI_ID g_idMenuSave;                      // 0x007d5c20
extern UI_ID g_idMenuSave_SaveScroll;           // 0x007d5c0c
extern UI_ID g_idMenuSave_savegame;             // 0x007d5d94
extern UI_ID g_idPartScrollPane_pane;           // 0x007d821c
extern "C" void UI_CreatePartTextSelect();                 // 0x0064c180
bool UI_PickSaveGame(int, int, int, int, Element*);// 0x00611890

bool UI_AddNewSaveEntry() {                     // 0x00611950
    if (g_bUnknown7BA3EC && g_pWorldController->m_pGvarCharGenState) {
        Element* pMenu = UI_FindMenu(g_idMenuSave);
        if (pMenu) {
            Element* pScroll = pMenu->Get58(g_idMenuSave_SaveScroll);
            Element* pPane = pScroll->Get58(g_idPartScrollPane_pane);
            Element* pEntry = pPane->CreateWidget(g_idMenuSave_savegame, (int)UI_CreatePartTextSelect, 0);
            pEntry->SetText((const char*)g_pWorldController->GetGameSettingValue(GMST_sSaveMenu1));
            pMenu->SetProperty((Property)(unsigned short)g_idMenuSave_savegame, (int)pEntry, 8);
            PropertyValue kOne;
            kOne.m_iInteger = 1;
            pEntry->SetProperty((Property)(unsigned short)g_idMenuSave_savegame, kOne, 1);
            pEntry->SetProperty(UI_PROPERTY_CLICK, (int)UI_PickSaveGame, 0x20);
            if (pPane) {
                for (int i = pPane->m_vChildren.size() - 1; i > 0; i--) {
                    pEntry->MoveTowardsFront(1);
                }
            }
            pMenu->PerformLayout(1);
        }
    }
    return true;
}

extern UI_ID g_idMenuNotify1;                   // 0x007d4d2c
extern UI_ID g_idMenuNotify2;                   // 0x007d4cc8

void UI_StackNotifications() {                  // 0x005f97d0
    Element* pFirst = UI_FindHelpLayerMenu(g_idMenuNotify1);
    Element* pSecond = UI_FindHelpLayerMenu(g_idMenuNotify2);
    Element* pThird = UI_FindHelpLayerMenu(g_idMenuNotify3);
    int iY = 0x30 - g_pWorldController->m_iViewHeight / 2;
    if (pThird) {
        pThird->TimingUpdate();
        iY += pThird->GetProperty((int)UI_PROPERTY_HEIGHT, 1, 0, 0).m_iInteger;
        pThird->SetProperty(UI_PROPERTY_Y_LOC, iY, 1);
        iY += 4;
        pThird->PerformLayout(1);
    }
    if (pSecond) {
        pSecond->TimingUpdate();
        iY += pSecond->GetProperty((int)UI_PROPERTY_HEIGHT, 1, 0, 0).m_iInteger;
        pSecond->SetProperty(UI_PROPERTY_Y_LOC, iY, 1);
        iY += 4;
        pSecond->PerformLayout(1);
    }
    if (pFirst) {
        pFirst->TimingUpdate();
        int iHeight = pFirst->GetProperty((int)UI_PROPERTY_HEIGHT, 1, 0, 0).m_iInteger;
        pFirst->SetProperty(UI_PROPERTY_Y_LOC, iY + iHeight, 1);
        pFirst->PerformLayout(1);
    }
}

bool UI_DragMenuDoubleClick(Element* pElement, int iProperty, int iA, int iB, int iC) {   // 0x0063d640
    Element* pMenu = pElement->GetTopLevelParent();
    QuantityCallback pCallback = (QuantityCallback)pMenu->GetProperty((int)UI_PROPERTY_DOUBLE_CLICK, 0x20, 0, 0).m_pPointer;
    if (pCallback) {
        pCallback(pMenu, UI_PROPERTY_DOUBLE_CLICK, iA, iB, pMenu);
        return true;
    }
    if (g_pWorldController->m_pMenuController->m_pMenuInputController->m_iUnknown9C & 4) {
        if ((unsigned short)pMenu->GetProperty((int)UI_PROPERTY_MENU_IS_HOME, 0x10, 0, 0).m_iInteger == 0x80BD) {
            PropertyValue kNo;
            kNo.m_iInteger = UI_PROPERTY_FALSE;
            pMenu->SetProperty(UI_PROPERTY_MENU_IS_HOME, kNo, 0x10);
            QuantityCallback pOff = (QuantityCallback)pMenu->GetProperty((int)UI_PROPERTY_MOVE_ABROAD, 0x20, 0, 0).m_pPointer;
            if (pOff) pOff(pMenu, UI_PROPERTY_MOVE_ABROAD, 0, 0, pMenu);
        } else {
            PropertyValue kYes;
            kYes.m_iInteger = UI_PROPERTY_TRUE;
            pMenu->SetProperty(UI_PROPERTY_MENU_IS_HOME, kYes, 0x10);
            QuantityCallback pOn = (QuantityCallback)pMenu->GetProperty((int)UI_PROPERTY_MOVE_HOME, 0x20, 0, 0).m_pPointer;
            if (pOn) pOn(pMenu, UI_PROPERTY_MOVE_HOME, 0, 0, pMenu);
        }
        UI_SaveMenuPosition(pMenu, 0);
        pMenu->SetFlag57F2(1);
    }
    return true;
}

extern UI_ID g_idMenuStat_attribute_strength;   // 0x007d6d60

static inline bool IsRaised(MobilePlayer* pPlayer, const Statistic& kShown, int iAttribute) {
    return kShown.GetCurrent() > pPlayer->m_akAttributes[iAttribute].GetBase();
}
static inline bool IsLowered(MobilePlayer* pPlayer, const Statistic& kShown, int iAttribute) {
    return kShown.GetCurrent() < pPlayer->m_akAttributes[iAttribute].GetBase();
}

void UI_UpdateStatAttribute(float fValue, int iAttribute) {   // 0x00626410
    Element* pMenu = UI_FindMenu(g_idMenuStat);
    if (pMenu) {
        Element* pRow = pMenu->Get58((UI_ID)(*(int*)&g_idMenuStat_attribute_strength - iAttribute));
        if (pRow) {
            pMenu->TimingUpdate();
            char* pcBuffer = g_kThreadSafeStringBuffer.Get();
            sprintf(pcBuffer, "%d", (int)fValue);
            pRow->SetText(pcBuffer);
            if (IsRaised(g_pWorldController->GetMobilePlayer(),
                    g_pWorldController->GetMobilePlayer()->m_akAttributes[iAttribute], iAttribute)) {
                pRow->SetPaletteColour((UI_ID)UI_PROPERTY_POSITIVE_COLOR);
            } else if (IsLowered(g_pWorldController->GetMobilePlayer(),
                    g_pWorldController->GetMobilePlayer()->m_akAttributes[iAttribute], iAttribute)) {
                pRow->SetPaletteColour((UI_ID)UI_PROPERTY_NEGATIVE_COLOR);
            } else {
                pRow->SetPaletteColour((UI_ID)UI_PROPERTY_NORMAL_COLOR);
            }
            pMenu->PerformLayout(1);
        }
    }
}
