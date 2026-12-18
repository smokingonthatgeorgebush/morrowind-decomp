// Filling the skill service list and the key binding list. Function names are
// working names.
#include <game/game.h>
#include <game/input_controller.h>
#include <game/ui.h>
#include <game/world_controller.h>

extern UI_ID g_idMenuSkillsList;                    // 0x007d6688
extern UI_ID g_idMenuSkillsList_Brick;              // 0x007d6706
extern UI_ID g_idMenuSkillsList_ServiceList;        // 0x007d6704
extern UI_ID g_idMenuSkillsList_ListNumber;         // 0x007d66a8
extern UI_ID g_idMenuCtrls;                         // 0x007d33e8
extern UI_ID g_idMenuCtrls_controls_list;           // 0x007d3360
extern UI_ID g_idMenuCtrls_action_number;           // 0x007d33e0
extern UI_ID g_idMenuCtrls_key;                     // 0x007d3378

Element* __cdecl CreateSkillsMenu(UI_ID id);        // 0x00595400
void UI_BuildSkillServiceList(Element* pMenu);      // 0x0061e890
Element* __cdecl WidgetScrollPane_GetContentPane(Element* pScrollPane);   // 0x00649ca0
bool UI_ScrollStepEvent(Element* pSource, int iA, int iB, int iC);   // 0x00649bb0
bool __cdecl ReturnTrueHandler(Element* pElement, int iA, int iB, int iC, Element* pSource);   // 0x00727b50
extern "C" void UI_CreatePartTextSelect();                     // 0x0064c180
bool UI_SpellmakingPickSkill(Element*);         // 0x0061eb20
bool UI_BeginRebind(Element*, int, int, int, Element*);// 0x005bc800

// NOT MATCHING YET (0x0061e9c0): 19 bytes differ; the original loads the world
// controller and saves the new row before computing 0x380 + i. Tried: reusing the
// row variable and the other operand order.
// Retried with named PropertyKey locals: still differs.
void UI_ShowSkillServiceList(Element* pActorElement) {
    Element* pMenu = UI_FindMenu(g_idMenuSkillsList);
    if (!pMenu) {
        pMenu = CreateSkillsMenu(g_idMenuSkillsList);
        UI_BuildSkillServiceList(pMenu);
        pMenu->SetProperty((Property)0xFFFF8036, (int)UI_ScrollStepEvent, 0x20);
        pMenu->SetProperty((Property)0xFFFF8037, (int)UI_ScrollStepEvent, 0x20);
        pMenu->SetProperty((Property)0xFFFF80AE, (int)ReturnTrueHandler, 0x20);
        PropertyValue kAlpha;
        kAlpha.m_fFloat = 1.0f;
        pMenu->SetProperty((Property)0xFFFF8050, kAlpha, 2);
    }
    pMenu->TimingUpdate();
    pMenu->SetProperty((Property)(unsigned short)g_idMenuSkillsList_Brick, (int)pActorElement, 8);
    PropertyKey kList = *(PropertyKey*)&g_idMenuSkillsList_ServiceList;
    Element* pContent = WidgetScrollPane_GetContentPane((Element*)pMenu->GetProperty(kList, 8, 0, 0).m_pPointer);
    for (int i = 0; i < 0x1B; i++) {
        Element* pRow = pContent->CreateBlock((UI_ID)0xFFFF80B4, 0);
        pRow->SetAutoWidth(true);
        pRow->SetAutoHeight(true);
        pRow = pRow->CreateWidget((UI_ID)0xFFFF80B4, (int)UI_CreatePartTextSelect, 0);
        pRow->SetText((const char*)g_pWorldController->GetGameSettingValue(0x380 + i));
        pRow->SetProperty((Property)(unsigned short)g_idMenuSkillsList_ListNumber, i, 1);
        pRow->SetProperty((Property)0xFFFF8035, (int)UI_SpellmakingPickSkill, 0x20);
    }
    pMenu->PerformLayout(1);
}

// NOT MATCHING YET (0x005bcc00): the original frame is 0x10 bytes and keeps zero
// in ebx; ours is 0xc. Tried: hoisting the two property values out of the loop.
void UI_FillControlsList() {
    Element* pMenu = UI_FindMenu(g_idMenuCtrls);
    if (pMenu) {
        Element* pList = pMenu->Get58(g_idMenuCtrls_controls_list);
        if (pList) {
            pMenu->TimingUpdate();
            Element* pContent = WidgetScrollPane_GetContentPane(pList);
            pContent->DestroyChildren();
            PropertyValue kLeft;
            kLeft.m_fFloat = -1.0f;
            PropertyValue kPass;
            kPass.m_iInteger = 0xFFFF80CD;
            for (int i = 0; i < 0x22; i++) {
                Element* pLine = pContent->CreateBlock(UI_RegisterID("control line"), 0);
                PropertyValue kWidth;
                kWidth.m_iInteger = 0xC8;
                pLine->SetProperty((Property)0xFFFF802B, kWidth, 1);
                pLine->m_fUnknown118 = 1.0f;
                pLine->SetAutoHeight(true);
                pLine->SetProperty((Property)0xFFFF8054, kLeft, 2);
                pLine->SetProperty((Property)0xFFFF8035, (int)UI_BeginRebind, 0x20);
                Element* pLabel = pLine->CreateLabel(UI_RegisterID("label"),
                    (const char*)g_pWorldController->GetGameSettingValue(0x78 + i), 0, 0);
                pLabel->SetProperty((Property)0xFFFF8035, kPass, 0x10);
                pLabel->SetProperty((Property)(unsigned short)g_idMenuCtrls_action_number, i, 1);
                Element* pHilite = pLine->CreateRect(UI_RegisterID("hilite"), 0, 0);
                pHilite->SetAutoWidth(true);
                pHilite->SetAutoHeight(true);
                pHilite->SetColourFields(1.0f, 0.0f, 0.0f, 0.0f);
                Element* pKey = pHilite->CreateLabel(g_idMenuCtrls_key,
                    g_pWorldController->m_pInputController->GetBindingName(i, 0), 0, 0);
                pKey->SetProperty((Property)0xFFFF8035, kPass, 0x10);
                pKey->SetProperty((Property)(unsigned short)g_idMenuCtrls_action_number, i, 1);
                pKey->m_iBorderRight = 6;
            }
            pMenu->PerformLayout(1);
        }
    }
}
