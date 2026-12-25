// The book close, list refresh, load menu close, barter accept, console toggle,
// class creation and lock toggle handlers. Function names are working names
// unless a header already has them.
#include <vector>
#include <game/game.h>
#include <game/actor.h>
#include <game/audio_controller.h>
#include <game/data_handler.h>
#include <game/inventory_data.h>
#include <game/mobile.h>
#include <game/sound.h>
#include <game/ui.h>
#include <game/world_controller.h>

extern UI_ID g_idMenuBook;                      // 0x007d2a18
extern Reference* g_pBookReference;             // 0x007d2b24
extern bool g_bBookKeepMenuMode;                // 0x007d2b28
void __cdecl UI_ClearMagicLists();              // 0x005ad630
bool CancelDeferredCall(int iA, int iB, int iC, int iD, int iE);   // 0x005d25b0

bool UI_CloseBook() {                           // 0x005ac7f0
    Element* pMenu = UI_FindMenu(g_idMenuBook);
    if (pMenu) delete pMenu;
    UI_ClearMagicLists();
    CancelDeferredCall(0, 0, 0, 0, 0);
    AudioController* pAudio = g_pWorldController->m_pAudioController;
    g_pDataHandler->AddSoundById("Book close", 0, 0,
        pAudio->m_ucVolumeEffects * pAudio->m_ucVolumeMaster / 250, 1.0f, 0);
    if (g_pBookReference || g_bBookKeepMenuMode) {
        UI_RequestMenuModeOff(g_idMenuBook);
    }
    g_pBookReference = 0;
    g_bBookKeepMenuMode = false;
    return true;
}

extern "C" UI_ID g_g007d3d16;                   // 0x007d3d16
extern "C" UI_ID g_g007d3dea;                   // 0x007d3dea
void __cdecl UI_HyperTextReflow(Element* pElement, int iA, int iB, int iC, Element* pSource);   // 0x00641730
bool UI_JournalLinkClick(Element*, int, int, int, Element*);// 0x005d70c0

bool UI_RefreshListPanes(Element* pSource, int iA, int iB, int iC) {   // 0x005d7260
    Element* pMenu = pSource->GetTopLevelParent();
    PropertyValue kTrue;
    kTrue.m_iInteger = UI_PROPERTY_TRUE;
    pMenu->SetProperty(UI_PROPERTY_UPDATE_DISABLE, kTrue, 0x10);
    pMenu->TimingUpdate();
    Element* pList = pMenu->Get58(g_g007d3d16);
    for (std::vector<Element*>::iterator it = pList->m_vChildren.begin(); it != pList->m_vChildren.end(); ++it) {
        UI_HyperTextReflow(*it, iA, iB, iC, *it);
        (*it)->SetProperty(UI_PROPERTY_CLICK, (int)UI_JournalLinkClick, 0x20);
    }
    pList = pMenu->Get58(g_g007d3dea);
    for (std::vector<Element*>::iterator it2 = pList->m_vChildren.begin(); it2 != pList->m_vChildren.end(); ++it2) {
        UI_HyperTextReflow(*it2, iA, iB, iC, *it2);
        (*it2)->SetProperty(UI_PROPERTY_CLICK, (int)UI_JournalLinkClick, 0x20);
    }
    pMenu->PerformLayout(1);
    PropertyValue kFalse;
    kFalse.m_iInteger = UI_PROPERTY_FALSE;
    pMenu->SetProperty(UI_PROPERTY_UPDATE_DISABLE, kFalse, 0x10);
    return true;
}

extern bool g_bUnknown7D4194;                   // 0x007d4194
extern UI_ID g_idMenuLoad;                      // 0x007d4080
extern UI_ID g_idMenuLoad_SaveScroll;           // 0x007d4070
extern UI_ID g_idMenuLoad_file;                 // 0x007d4090
struct SaveFileEntry {
    ~SaveFileEntry();                           // 0x004b4140
};

bool UI_CancelLoadMenu() {                      // 0x005dd6b0
    if (!g_bUnknown7D4194) {
        Element* pMenu = UI_FindMenu(g_idMenuLoad);
        if (pMenu) {
            Element* pPane = WidgetScrollPane_GetContentPane(pMenu->Get58(g_idMenuLoad_SaveScroll));
            for (std::vector<Element*>::iterator it = pPane->m_vChildren.begin(); it != pPane->m_vChildren.end(); ++it) {
                PropertyKey kKey = *(PropertyKey*)&g_idMenuLoad_file;
                SaveFileEntry* pFile = (SaveFileEntry*)(*it)->GetProperty(kKey, 8, 0, 0).m_pPointer;
                if (pFile) delete pFile;
            }
            pMenu->RemoveProperty(UI_PROPERTY_DESTROY);
            delete pMenu;
        }
        UI_OpenGameMenu(0);
    } else {
        UI_ShowQuestionBox((const char*)g_pWorldController->GetGameSettingValue(GMST_sLoadFailedMessage),
            (const char*)g_pWorldController->GetGameSettingValue(GMST_sOK), 0);
    }
    return true;
}

extern UI_ID g_idMenuBarter_Actor;              // 0x007d27ec
extern void* g_pUnknown7D2894;                  // 0x007d2894
void UI_UpdateWeightBar();                      // 0x005cd1b0

bool UI_AcceptBarter() {                        // 0x005a6e80
    if (UI_FindHelpLayerMenu((UI_ID)UI_ID_CURSOR_ICON)) {
        UI_ShowMessageBox((const char*)g_pWorldController->GetGameSettingValue(GMST_sBarterDialog6), 0, true);
        return true;
    }
    Element* pMenu = UI_FindMenu(g_idMenuBarter);
    if (pMenu) {
        PropertyKey kActor = *(PropertyKey*)&g_idMenuBarter_Actor;
        g_pUnknown7D2894 = 0;
        void* pActor = pMenu->GetProperty(kActor, 8, 0, 0).m_pPointer;
        ((InventoryData*)g_pWorldController->m_pInventoryData)->ClearCellOwnership(pActor);
        UI_SaveMenuPosition(pMenu, 0);
        delete pMenu;
    }
    {
        UI_UpdateWeightBar();
        g_pWorldController->m_pInventoryData->ClearIcons(8);
        UI_ShowInventoryMenuQuietly(0, UI_PROPERTY_VISIBILITY_HIDE, 0, 0, 0);
        UI_ReenableMenuDialog();
        g_pWorldController->m_pInventoryData->DeleteAllTiles();
        MobilePlayer* pPlayer = g_pWorldController->GetMobilePlayer();
        g_pWorldController->m_pInventoryData->AddInventoryItems(&pPlayer->m_pNPCInstance->m_kInventory, 2);
        UI_UpdateInventoryTiles();
    }
    return true;
}

extern UI_ID g_idMenuConsole;                   // 0x007d2ecc
extern UI_ID g_idMenuConsole_was_in_menu_mode;  // 0x007d2ef0
void UI_OpenConsoleMenu();                      // 0x005b2270
void FUN_00595350(Element* pElement);           // 0x00595350

bool UI_ToggleConsole() {                       // 0x005b2d90
    Element* pMenu = UI_FindMenu(g_idMenuConsole);
    if (!pMenu) {
        UI_OpenConsoleMenu();
        return true;
    }
    bool bShow = !pMenu->m_bVisibleAtLastUpdate;
    if (bShow) {
        g_pWorldController->m_pMenuController->m_uiGameplayFlags &= ~0x4000;
        pMenu->ShowWithEvent(true);
        g_pWorldController->m_pMenuController->m_pMenuInputController->m_pTextInputFocus = pMenu;
        if (!g_pWorldController->m_bFlagMenuMode) {
            PropertyValue kFalse;
            kFalse.m_iInteger = UI_PROPERTY_FALSE;
            pMenu->SetProperty((Property)(unsigned short)g_idMenuConsole_was_in_menu_mode, kFalse, 0x10);
            UI_RequestMenuModeOn(g_idMenuConsole);
        } else {
            PropertyValue kTrue;
            kTrue.m_iInteger = UI_PROPERTY_TRUE;
            pMenu->SetProperty((Property)(unsigned short)g_idMenuConsole_was_in_menu_mode, kTrue, 0x10);
        }
        FUN_00595350(pMenu);
    } else {
        pMenu->HideWithEvent(true);
        PropertyKey kKey = *(PropertyKey*)&g_idMenuConsole_was_in_menu_mode;
        if ((unsigned short)pMenu->GetProperty(kKey, 0x10, 0, 0).m_iInteger == 0x80BE) {
            UI_RequestMenuModeOff(g_idMenuConsole);
        }
    }
    UI_SaveMenuPosition(pMenu, UI_PROPERTY_NULL);
    return bShow;
}

extern UI_ID g_idMenuCreateClass;               // 0x007d3288
extern UI_ID g_idMenuCreateClass_Okbutton;      // 0x007d327e
extern bool g_bUnknown7D32D4;                   // 0x007d32d4
Element* __cdecl CreateSkillsMenu(UI_ID id);    // 0x00595400
void __cdecl UI_BuildCreateClassMenu(Element* pMenu);      // 0x005b8d40
void __cdecl UI_CreateClassOk();                    // 0x005ba260

void UI_OpenCreateClassMenu() {                 // 0x005ba6a0
    Element* pMenu = UI_FindMenu(g_idMenuCreateClass);
    if (!pMenu) {
        pMenu = CreateSkillsMenu(g_idMenuCreateClass);
        UI_BuildCreateClassMenu(pMenu);
    }
    pMenu->TimingUpdate();
    pMenu->PerformLayout(1);
    pMenu->PerformLayout(1);
    g_bUnknown7D32D4 = false;
    pMenu = UI_FindMenu(g_idMenuCreateClass);
    if (pMenu) {
        if (g_pWorldController->m_pMenuController->m_pMenuInputController->m_abUnknownA0[2]) {
            pMenu->TimingUpdate();
            PropertyKey kOk;
            kOk.m_id = g_idMenuCreateClass_Okbutton;
            Element* pOk = (Element*)pMenu->GetProperty(kOk, 8, 0, 0).m_pPointer;
            pOk->SetText((const char*)g_pWorldController->GetGameSettingValue(GMST_sNext));
            pOk->SetProperty(UI_PROPERTY_CLICK, (int)UI_CreateClassOk, 0x20);
            pMenu->PerformLayout(1);
        }
        g_pWorldController->m_pMenuController->m_pMenuInputController->FlushBufferedTextEvents();
        UI_RequestMenuModeOn(g_idMenuCreateClass);
    }
}

extern bool g_bUnknown7D16DD;                   // 0x007d16dd

bool UI_ToggleLockButton(Element* pButton) {    // 0x005bcdf0
    Element* pMenu;
    if (pButton) {
        pMenu = pButton->GetTopLevelParent();
        pMenu->TimingUpdate();
        if (g_bUnknown7D16DD) {
            pButton->SetText((const char*)g_pWorldController->GetGameSettingValue(GMST_sOff));
            g_bUnknown7D16DD = false;
        } else {
            pButton->SetText((const char*)g_pWorldController->GetGameSettingValue(GMST_sOn));
            g_bUnknown7D16DD = true;
        }
        pMenu->PerformLayout(1);
    }
    return true;
}
