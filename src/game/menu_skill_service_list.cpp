// Building the skill service list. Function names are working names.
#include <game/game.h>
#include <game/ui.h>
#include <game/world_controller.h>

extern UI_ID g_idMenuSkillsList;                // 0x007d6688
extern UI_ID g_idMenuSkillsList_ServiceList;    // 0x007d6704
void __cdecl UI_CreatePartNonDragMenu();                    // 0x00642550
extern "C" void UI_CreatePartVerticalScrollPane();                 // 0x006486a0
void __cdecl UI_IsConsoleEvent();                    // 0x0058f790
Element* __cdecl UI_ScrollGetHorLayout(Element*);   // 0x00649d40

struct OwnedElement {
    void SetOwner(Element* pOwner);             // 0x0057b850: working name
};

void UI_BuildSkillServiceList(Element* pMenu) {   // 0x0061e890
    Element* pParent = pMenu->m_pParent;
    pMenu->ReleaseContents(1);
    pMenu->Reinitialize();
    ((OwnedElement*)pMenu)->SetOwner(pParent);
    pMenu->TimingUpdate();
    pMenu->CreateWidget(g_idMenuSkillsList, (int)UI_CreatePartNonDragMenu, 1);
    pMenu->SetAutoWidth(false);
    pMenu->SetAutoHeight(false);
    PropertyValue kWidth;
    kWidth.m_iInteger = 0xC8;
    pMenu->SetProperty(UI_PROPERTY_WIDTH, kWidth, 1);
    PropertyValue kHeight;
    kHeight.m_iInteger = 0xFA;
    pMenu->SetProperty(UI_PROPERTY_HEIGHT, kHeight, 1);
    pMenu->SetProperty(UI_PROPERTY_UNFOCUS, (int)UI_IsConsoleEvent, 0x20);
    pMenu->m_fAlpha = 1.0f;
    pMenu->m_bFlagColourChanged = true;
    Element* pList = pMenu->CreateWidget(g_idMenuSkillsList_ServiceList, (int)UI_CreatePartVerticalScrollPane, 0);
    PropertyValue kListWidth;
    kListWidth.m_iInteger = 0xC8;
    pList->SetProperty(UI_PROPERTY_WIDTH, kListWidth, 1);
    PropertyValue kListHeight;
    kListHeight.m_iInteger = 0x64;
    pList->SetProperty(UI_PROPERTY_HEIGHT, kListHeight, 1);
    Element* pContent = WidgetScrollPane_GetContentPane(pList);
    PropertyValue kFlow;
    kFlow.m_iInteger = UI_PROPERTY_TOP_TO_BOTTOM;
    pContent->SetProperty(UI_PROPERTY_FLOW, kFlow, 0x10);
    pContent->SetAutoWidth(true);
    pContent->SetAutoHeight(true);
    Element* pBar = UI_ScrollGetHorLayout(pList);
    PropertyValue kOff;
    kOff.m_iInteger = UI_PROPERTY_FALSE;
    pBar->SetProperty(UI_PROPERTY_Y_VISIBLE, kOff, 0x10);
}
