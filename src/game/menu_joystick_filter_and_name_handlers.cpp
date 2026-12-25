// The joystick option button, the barter menu's setup and the save name menu.
// Function names are working names.
#include <string.h>
#include <windows.h>
#include <game/game.h>
#include <game/input_controller.h>
#include <game/ui.h>
#include <game/world_controller.h>

void DebugTrace(const char* pcFormat, ...);     // 0x006e9a00
void __cdecl UI_ShowRestartNotice();            // 0x005bcc00

bool UI_ToggleJoystick(Element* pButton) {      // 0x005bce70
    if (pButton) {
        Element* pMenu = pButton->GetTopLevelParent();
        pMenu->TimingUpdate();
        if (g_pWorldController->m_pInputController->m_iUnknown18F0 > 0) {
            pButton->SetText((const char*)g_pWorldController->GetGameSettingValue(GMST_sOff));
            WritePrivateProfileStringA("General", "Use Joystick", "0", ".\\Morrowind.ini");
            g_pWorldController->m_pInputController->SetUseJoystick(0);
        } else {
            pButton->SetText((const char*)g_pWorldController->GetGameSettingValue(GMST_sOn));
            WritePrivateProfileStringA("General", "Use Joystick", "1", ".\\Morrowind.ini");
            g_pWorldController->m_pInputController->SetUseJoystick(1);
            if (g_pWorldController->m_pInputController->m_iUnknown18F0 == 0) {
                pButton->SetText((const char*)g_pWorldController->GetGameSettingValue(GMST_sOff));
                WritePrivateProfileStringA("General", "Use Joystick", "0", ".\\Morrowind.ini");
                UI_ShowMessageBox((const char*)g_pWorldController->GetGameSettingValue(GMST_sJoystickNotFound), 0, true);
            }
        }
        UI_ShowRestartNotice();
        pMenu->PerformLayout(1);
    }
    return true;
}

extern UI_ID g_idMenuBarter_Wornfilter;         // 0x007d2780
extern UI_ID g_idMenuBarter_FilterOnOff;        // 0x007d274c
extern UI_ID g_idMenuBarter_Filter2;            // 0x007d26c0
extern UI_ID g_idMenuBarter_Filter3;            // 0x007d2852
extern UI_ID g_idMenuBarter_Filter4;            // 0x007d26ac
extern UI_ID g_idMenuBarter_Filter5;            // 0x007d2850
void __cdecl UI_BuildBarterMenu(Element* pMenu);      // 0x005a2f00
void __cdecl UI_BarterMoveHome();                    // 0x005a7780
void __cdecl UI_SetButtonState4(Element* pElement);   // 0x00639e40
bool __cdecl UI_WidgetButton_UpdateStateColor(Element* pElement, int iProperty, int iA, int iB, Element* pSource);   // 0x00639e60

void UI_SetupBarterMenu(Element* pMenu) {       // 0x005a2de0
    UI_BuildBarterMenu(pMenu);
    pMenu->SetProperty(UI_PROPERTY_SCROLL_UP, (int)UI_ScrollStepEvent, 0x20);
    pMenu->SetProperty(UI_PROPERTY_SCROLL_DOWN, (int)UI_ScrollStepEvent, 0x20);
    pMenu->SetProperty(UI_PROPERTY_MOVE_HOME, (int)UI_BarterMoveHome, 0x20);
    Element* pFilter = pMenu->Get58(g_idMenuBarter_Wornfilter);
    PropertyValue kOn;
    kOn.m_iInteger = 1;
    pFilter->SetProperty((Property)(unsigned short)g_idMenuBarter_FilterOnOff, kOn, 1);
    UI_SetButtonState4(pFilter);
    UI_WidgetButton_UpdateStateColor(pFilter, UI_PROPERTY_IDLE, 0, 0, pFilter);
    Element* pOther = pMenu->Get58(g_idMenuBarter_Filter2);
    UI_WidgetButton_UpdateStateColor(pOther, UI_PROPERTY_IDLE, 0, 0, pOther);
    pOther = pMenu->Get58(g_idMenuBarter_Filter3);
    UI_WidgetButton_UpdateStateColor(pOther, UI_PROPERTY_IDLE, 0, 0, pOther);
    pOther = pMenu->Get58(g_idMenuBarter_Filter4);
    UI_WidgetButton_UpdateStateColor(pOther, UI_PROPERTY_IDLE, 0, 0, pOther);
    pOther = pMenu->Get58(g_idMenuBarter_Filter5);
    UI_WidgetButton_UpdateStateColor(pOther, UI_PROPERTY_IDLE, 0, 0, pOther);
}

extern UI_ID g_idMenuInputSave;                 // 0x007d381c
extern UI_ID g_idMenuInputSave_NameSpace;       // 0x007d386c
extern UI_ID g_idMenuInputSave_SaveGame;        // 0x007d38a4
Element* __cdecl CreateSkillsMenu(UI_ID id);    // 0x00595400
void __cdecl UI_BuildSaveNameMenu(Element*);   // 0x005c89b0

void UI_OpenInputSaveMenu(Element* pEntry) {    // 0x005c8c60
    Element* pMenu = UI_FindMenu(g_idMenuInputSave);
    if (!pMenu) {
        pMenu = CreateSkillsMenu(g_idMenuInputSave);
        UI_BuildSaveNameMenu(pMenu);
        g_pWorldController->m_pMenuController->m_pMenuInputController->FlushBufferedTextEvents();
    }
    PropertyKey kName = *(PropertyKey*)&g_idMenuInputSave_NameSpace;
    Element* pName = (Element*)pMenu->GetProperty(kName, 8, 0, 0).m_pPointer;
    const char* pcNewEntry = (const char*)g_pWorldController->GetGameSettingValue(GMST_sSaveMenu1);
    if (!_stricmp(pEntry->GetText(), pcNewEntry)) {
        pName->SetText("|");
    } else {
        pName->SetText(pEntry->GetText());
    }
    pMenu->SetProperty((Property)(unsigned short)g_idMenuInputSave_SaveGame, (int)pEntry, 8);
    if (pName) {
        g_pWorldController->m_pMenuController->m_pMenuInputController->m_pTextInputFocus = pName;
        pMenu->TimingUpdate();
        pMenu->PerformLayout(1);
    } else {
        DebugTrace("@#$ ERROR GETTING NAME POINTER!");
        pMenu->TimingUpdate();
        pMenu->PerformLayout(1);
    }
}
