// The attribute list and birth sign menus, and the inventory menu's armour
// rating text. Function names are working names.
#include <string.h>
#include <game/game.h>
#include <game/mobile.h>
#include <game/string_buffer.h>
#include <game/ui.h>
#include <game/world_controller.h>

extern "C" __declspec(dllimport) int __cdecl sprintf(char* pcBuffer, const char* pcFormat, ...);

extern UI_ID g_idMenuInventory_ArmorRating;     // 0x007d3b1c

void UI_UpdateArmorRating() {                   // 0x005cdc30
    if (g_pWorldController && g_pWorldController->GetMobilePlayer()) {
        Element* pMenu = UI_FindMenu(g_idMenuInventory);
        if (pMenu) {
            Element* pText = pMenu->Get58(g_idMenuInventory_ArmorRating);
            float fRating = g_pWorldController->GetMobilePlayer()->CalculateArmorRating(0);
            char* pcBuffer = g_kThreadSafeStringBuffer.Get();
            bool bPending = pMenu->m_iUpdateReqTimestamp != 0;
            const char* pcLabel = (const char*)g_pWorldController->GetGameSettingValue(GMST_sArmor);
            if (*pText->GetText() == *pcLabel) {
                sprintf(pcBuffer, "%s: %d", (const char*)g_pWorldController->GetGameSettingValue(GMST_sArmor), (int)fRating);
            } else {
                sprintf(pcBuffer, "%d", (int)fRating);
            }
            if (strcmp(pText->GetText(), pcBuffer)) {
                pMenu->TimingUpdate();
                pText->SetText(pcBuffer);
                if (!bPending) pMenu->PerformLayout(1);
            }
        }
    }
}

extern UI_ID g_idMenuAttributesList;            // 0x007d2478
extern UI_ID g_idMenuAttributesList_Brick;      // 0x007d2510
extern UI_ID g_idMenuAttributesList_ServiceList;   // 0x007d2544
extern UI_ID g_idMenuAttributesList_ListNumber;    // 0x007d2504
extern "C" void UI_CreatePartNonDragMenu();                 // 0x00642550
extern "C" void UI_CreatePartVerticalScrollPane();                 // 0x006486a0
extern "C" void UI_CreatePartTextSelect();                 // 0x0064c180
void __cdecl UI_IsConsoleEvent();                    // 0x0058f790
Element* UI_ScrollGetHorLayout(Element* pScroll);   // 0x00649d40
bool UI_PickListedAttribute(Element* pSource);  // 0x005a0610
Element* __cdecl CreateSkillsMenu(UI_ID id);    // 0x00595400
struct TooltipElement {
    Element* SetText(short sProperty, const char* pcText, int iFirst, int iSecond);   // 0x00588be0
};

static inline void SetIntProperty(Element* pElement, int iProperty, int iValue, int iType) {
    PropertyValue kValue;
    kValue.m_iInteger = iValue;
    pElement->SetProperty((Property)iProperty, kValue, iType);
}

static inline void SetFloatProperty(Element* pElement, int iProperty, float fValue) {
    PropertyValue kValue;
    kValue.m_fFloat = fValue;
    pElement->SetProperty((Property)iProperty, kValue, 2);
}

void UI_SetupAttributesList(Element* pMenu) {   // 0x005a0350
    Element* pParent = pMenu->m_pParent;
    pMenu->ReleaseContents(1);
    pMenu->Reinitialize();
    pMenu->ReattachToParent(pParent);
    pMenu->TimingUpdate();
    pMenu->CreateWidget(g_idMenuAttributesList, (int)UI_CreatePartNonDragMenu, 1);
    pMenu->SetAutoWidth(false);
    pMenu->SetAutoHeight(false);
    SetIntProperty(pMenu, UI_PROPERTY_WIDTH, 200, 1);
    SetIntProperty(pMenu, UI_PROPERTY_HEIGHT, 250, 1);
    pMenu->SetProperty(UI_PROPERTY_UNFOCUS, (int)UI_IsConsoleEvent, 0x20);
    SetFloatProperty(pMenu, UI_PROPERTY_ALPHA, 1.0f);
    Element* pTitle = ((TooltipElement*)pMenu)->SetText((short)UI_PROPERTY_NULL,
        (const char*)g_pWorldController->GetGameSettingValue(GMST_sAttributeListTitle), 0, 0);
    SetFloatProperty(pTitle, UI_PROPERTY_ALIGN_X, 0.5f);
    Element* pList = pMenu->CreateWidget(g_idMenuAttributesList_ServiceList, (int)UI_CreatePartVerticalScrollPane, 0);
    SetIntProperty(pList, UI_PROPERTY_WIDTH, 200, 1);
    SetIntProperty(pList, UI_PROPERTY_HEIGHT, 100, 1);
    Element* pContent = WidgetScrollPane_GetContentPane(pList);
    SetIntProperty(pContent, UI_PROPERTY_FLOW, UI_PROPERTY_TOP_TO_BOTTOM, 0x10);
    pContent->SetAutoWidth(true);
    pContent->SetAutoHeight(true);
    SetIntProperty(UI_ScrollGetHorLayout(pList), UI_PROPERTY_Y_VISIBLE, UI_PROPERTY_FALSE, 0x10);
}

void UI_OpenAttributesList(Element* pBrick) {   // 0x005a04d0
    Element* pMenu = UI_FindMenu(g_idMenuAttributesList);
    if (!pMenu) {
        pMenu = CreateSkillsMenu(g_idMenuAttributesList);
        UI_SetupAttributesList(pMenu);
        pMenu->SetProperty(UI_PROPERTY_SCROLL_UP, (int)UI_ScrollStepEvent, 0x20);
        pMenu->SetProperty(UI_PROPERTY_SCROLL_DOWN, (int)UI_ScrollStepEvent, 0x20);
    }
    pMenu->TimingUpdate();
    pMenu->SetProperty((Property)(unsigned short)g_idMenuAttributesList_Brick, (int)pBrick, 8);
    PropertyKey kList = *(PropertyKey*)&g_idMenuAttributesList_ServiceList;
    Element* pList = (Element*)pMenu->GetProperty(kList, 8, 0, 0).m_pPointer;
    Element* pContent = WidgetScrollPane_GetContentPane(pList);
    for (int i = 0; i < 8; i++) {
        Element* pRow = pContent->CreateBlock((UI_ID)UI_PROPERTY_NULL, 0);
        pRow->SetAutoWidth(true);
        pRow->SetAutoHeight(true);
        Element* pText = pRow->CreateWidget((UI_ID)UI_PROPERTY_NULL, (int)UI_CreatePartTextSelect, 0);
        pText->SetText((const char*)g_pWorldController->GetGameSettingValue(GMST_sAttributeStrength + i));
        pText->SetProperty((Property)(unsigned short)g_idMenuAttributesList_ListNumber, i, 1);
        pText->SetProperty(UI_PROPERTY_CLICK, (int)UI_PickListedAttribute, 0x20);
    }
    pMenu->SetProperty(UI_PROPERTY_BECOME_FRONT, (int)ReturnTrueHandler, 0x20);
    pMenu->PerformLayout(1);
}

extern UI_ID g_idMenuBirthSign;                 // 0x007d2908
extern UI_ID g_idMenuBirthSign_BirthSignScroll; // 0x007d28a4
extern UI_ID g_idMenuBirthSign_Okbutton;        // 0x007d2940
void __cdecl UI_BuildBirthSignMenu(Element* pMenu);      // 0x005a8b10
void UI_ScrollSetCurrent(Element* pScroll, int iCurrent);   // 0x00649da0
void __cdecl UI_ScrollPaneReflow(Element* pElement, int iA, int iB, int iC, Element* pSource);   // 0x00649360

void UI_OpenBirthSignMenu() {                   // 0x005aaa20
    Element* pMenu = UI_FindMenu(g_idMenuBirthSign);
    if (!pMenu) {
        pMenu = CreateSkillsMenu(g_idMenuBirthSign);
        UI_BuildBirthSignMenu(pMenu);
        pMenu->SetProperty(UI_PROPERTY_BECOME_FRONT, (int)ReturnTrueHandler, 0x20);
    }
    pMenu->SetProperty(UI_PROPERTY_SCROLL_UP, (int)UI_ScrollStepEvent, 0x20);
    pMenu->SetProperty(UI_PROPERTY_SCROLL_DOWN, (int)UI_ScrollStepEvent, 0x20);
    Element* pScroll = pMenu->Get58(g_idMenuBirthSign_BirthSignScroll);
    UI_ScrollSetCurrent(pScroll, 0);
    UI_ScrollPane_UpdateScrollBars(pMenu);
    pMenu->TimingUpdate();
    pMenu->PerformLayout(1);
    pMenu = UI_FindMenu(g_idMenuBirthSign);
    if (pMenu && g_pWorldController->m_pMenuController->m_pMenuInputController->m_abUnknownA0[4]) {
        pMenu->TimingUpdate();
        PropertyKey kOk = *(PropertyKey*)&g_idMenuBirthSign_Okbutton;
        Element* pOk = (Element*)pMenu->GetProperty(kOk, 8, 0, 0).m_pPointer;
        if (pOk) {
            pOk->SetText((const char*)g_pWorldController->GetGameSettingValue(GMST_sNext));
            pOk->SetProperty(UI_PROPERTY_CLICK, (int)UI_WrappedPickerEvent, 0x20);
        }
        pMenu->PerformLayout(1);
    }
    UI_RequestMenuModeOn(g_idMenuBirthSign);
    pMenu->TimingUpdate();
    pMenu->PerformLayout(1);
    pMenu->TimingUpdate();
    Element* pContent = WidgetScrollPane_GetContentPane(pMenu->Get58(g_idMenuBirthSign_BirthSignScroll));
    UI_ScrollPaneReflow(pContent, 0, 0, 0, pContent);
    pScroll = pMenu->Get58(g_idMenuBirthSign_BirthSignScroll);
    UI_ScrollSetCurrent(pScroll, 0);
    UI_ScrollPane_UpdateScrollBars(pMenu);
    pMenu->PerformLayout(1);
}
