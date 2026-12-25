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
        pMenu->SetProperty(UI_PROPERTY_SCROLL_UP, (int)UI_ScrollStepEvent, 0x20);
        pMenu->SetProperty(UI_PROPERTY_SCROLL_DOWN, (int)UI_ScrollStepEvent, 0x20);
        pMenu->SetProperty(UI_PROPERTY_BECOME_FRONT, (int)ReturnTrueHandler, 0x20);
        PropertyValue kAlpha;
        kAlpha.m_fFloat = 1.0f;
        pMenu->SetProperty(UI_PROPERTY_ALPHA, kAlpha, 2);
    }
    pMenu->TimingUpdate();
    pMenu->SetProperty((Property)(unsigned short)g_idMenuSkillsList_Brick, (int)pActorElement, 8);
    PropertyKey kList = *(PropertyKey*)&g_idMenuSkillsList_ServiceList;
    Element* pContent = WidgetScrollPane_GetContentPane((Element*)pMenu->GetProperty(kList, 8, 0, 0).m_pPointer);
    for (int i = 0; i < 0x1B; i++) {
        Element* pRow = pContent->CreateBlock((UI_ID)UI_PROPERTY_NULL, 0);
        pRow->SetAutoWidth(true);
        pRow->SetAutoHeight(true);
        pRow = pRow->CreateWidget((UI_ID)UI_PROPERTY_NULL, (int)UI_CreatePartTextSelect, 0);
        pRow->SetText((const char*)g_pWorldController->GetGameSettingValue(GMST_sSkillBlock + i));
        pRow->SetProperty((Property)(unsigned short)g_idMenuSkillsList_ListNumber, i, 1);
        pRow->SetProperty(UI_PROPERTY_CLICK, (int)UI_SpellmakingPickSkill, 0x20);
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
            kPass.m_iInteger = UI_PROPERTY_INHERIT;
            for (int i = 0; i < 0x22; i++) {
                Element* pLine = pContent->CreateBlock(UI_RegisterID("control line"), 0);
                PropertyValue kWidth;
                kWidth.m_iInteger = 0xC8;
                pLine->SetProperty(UI_PROPERTY_WIDTH, kWidth, 1);
                pLine->m_fUnknown118 = 1.0f;
                pLine->SetAutoHeight(true);
                pLine->SetProperty(UI_PROPERTY_ALIGN_X, kLeft, 2);
                pLine->SetProperty(UI_PROPERTY_CLICK, (int)UI_BeginRebind, 0x20);
                Element* pLabel = pLine->CreateLabel(UI_RegisterID("label"),
                    (const char*)g_pWorldController->GetGameSettingValue(GMST_sForward + i), 0, 0);
                pLabel->SetProperty(UI_PROPERTY_CLICK, kPass, 0x10);
                pLabel->SetProperty((Property)(unsigned short)g_idMenuCtrls_action_number, i, 1);
                Element* pHilite = pLine->CreateRect(UI_RegisterID("hilite"), 0, 0);
                pHilite->SetAutoWidth(true);
                pHilite->SetAutoHeight(true);
                pHilite->SetColourFields(1.0f, 0.0f, 0.0f, 0.0f);
                Element* pKey = pHilite->CreateLabel(g_idMenuCtrls_key,
                    g_pWorldController->m_pInputController->GetBindingName(i, 0), 0, 0);
                pKey->SetProperty(UI_PROPERTY_CLICK, kPass, 0x10);
                pKey->SetProperty((Property)(unsigned short)g_idMenuCtrls_action_number, i, 1);
                pKey->m_iBorderRight = 6;
            }
            pMenu->PerformLayout(1);
        }
    }
}
