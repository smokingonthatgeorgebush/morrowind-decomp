// The spellmaking skill pick, the magic menu's delete click and the rest menu.
// Function names are working names.
#include <stdio.h>
#include <game/global_variable.h>
#include <game/string_buffer.h>
#include <game/ui.h>
#include <game/world_controller.h>

extern UI_ID g_idMenuSkillsList;                    // 0x007d6688
extern UI_ID g_idMenuSkillsList_Brick;              // 0x007d6706
extern UI_ID g_idMenuSkillsList_ListNumber;         // 0x007d66a8
extern UI_ID g_idMenuSpellmaking_Value;             // 0x007d694c
extern UI_ID g_idMenuSpellmaking_Start;             // 0x007d6894
extern UI_ID g_idMenuSpellmaking_Effect;            // 0x007d698e
extern UI_ID g_idMenuEnchantment_Effect;            // 0x007d36ba
extern UI_ID g_idMenuRestWait;                      // 0x007d5b90
extern UI_ID g_idMenuRestWait_cancel_button;        // 0x007d5b08
extern UI_ID g_idMenuRestWait_wait_button;          // 0x007d5b20
extern UI_ID g_idMenuRestWait_scrollbar;            // 0x007d5a40
extern UI_ID g_idMenuRestWait_rest_button;          // 0x007d5a54
extern UI_ID g_idMenuRestWait_hour_text;            // 0x007d5a64
extern UI_ID g_idMenuRestWait_hours;                // 0x007d5a5c
extern UI_ID g_idMenuMagic;                         // 0x007d431e
extern UI_ID g_idMenuMagic_DeleteIndex;             // 0x007d433e
extern UI_ID g_idMenuMagic_Spell;                   // 0x007d431c
extern UI_ID g_idMagicSelectedProperty;             // 0x007d4448
extern UI_ID g_idMenuMessage;                       // 0x007d492c
extern UI_ID g_idMenuMessage_on_result;             // 0x007d4964
extern int g_iUnknown7D5BB8;                        // 0x007d5bb8

void __cdecl FUN_0061a9c0(void* pObject, Element* pSource, int iSkill, int iAttribute, int iFlag);   // 0x0061a9c0
Element* __cdecl CreateSkillsMenu(UI_ID id);        // 0x00595400
bool FUN_00587970(Element* pMenu, UI_ID idMenu, UI_ID idHourText, int iScrollbar, int iRestButton,
    int iWaitButton, int iCancelButton, int iProperty);   // 0x00587970
void __cdecl FUN_0060fc40(Element* pMenu);          // 0x0060fc40
void __cdecl FUN_00610290(int iMode);               // 0x00610290
bool __cdecl ReturnTrueHandler(Element* pElement, int iA, int iB, int iC, Element* pSource);   // 0x00727b50
void __cdecl UI_ShowQuestionBox(const char* pcText, const char* pcFirst, ...);   // 0x005f1aa0
void UI_OnDeleteSpellAnswer();                      // 0x005e6170: working name

bool __cdecl UI_SpellmakingPickSkill(Element* pSource) {   // 0x0061eb20
    Element* pList = UI_FindMenu(g_idMenuSkillsList);
    if (pList) {
        PropertyKey kBrick;
        kBrick.m_id = g_idMenuSkillsList_Brick;
        Element* pBrick = (Element*)pList->GetProperty(kBrick, 8, 0, 0).m_pPointer;
        if (pBrick) {
            PropertyKey kNumber = *(PropertyKey*)&g_idMenuSkillsList_ListNumber;
            int iSkill = pSource->GetProperty(kNumber, 1, 0, 0).m_iInteger;
            pBrick->SetProperty((Property)(unsigned short)g_idMenuSpellmaking_Value, iSkill, 1);
            PropertyValue kOne;
            kOne.m_iInteger = 1;
            pBrick->SetProperty((Property)(unsigned short)g_idMenuSpellmaking_Start, kOne, 1);
            PropertyKey kEffect;
            kEffect.m_id = g_idMenuSpellmaking_Effect;
            void* pEffect = pBrick->GetProperty(kEffect, 8, 0, 0).m_pPointer;
            if (!pEffect) {
                PropertyKey kEnchant;
                kEnchant.m_id = g_idMenuEnchantment_Effect;
                pEffect = pBrick->GetProperty(kEnchant, 8, 0, 0).m_pPointer;
            }
            kNumber = *(PropertyKey*)&g_idMenuSkillsList_ListNumber;
            int iChosen = pSource->GetProperty(kNumber, 1, 0, 0).m_iInteger;
            FUN_0061a9c0(pEffect, pBrick, iChosen, -1, 0);
        }
        Element* pMenu = UI_FindMenu(g_idMenuSkillsList);
        if (pMenu) delete pMenu;
    }
    return true;
}

bool __cdecl UI_DeleteSpellClick(Element* pSource) {   // 0x005e6020
    Element* pMenu = UI_FindMenu(g_idMenuMagic);
    if (pMenu) {
        PropertyKey kIndex;
        kIndex.m_id = g_idMenuMagic_DeleteIndex;
        if (pSource->GetProperty(kIndex, 1, 0, 0).m_iInteger) {
            PropertyKey kSpell = *(PropertyKey*)&g_idMenuMagic_Spell;
            BaseObject* pSpell = (BaseObject*)pSource->GetProperty(kSpell, 8, 0, 0).m_pPointer;
            if (pSpell) {
                const char* pcName = pSpell->GetName();
                char* pcText = g_kThreadSafeStringBuffer.Get();
                sprintf(pcText, (const char*)g_pWorldController->GetGameSettingValue(0x33B), pcName);
                UI_ShowQuestionBox(pcText, (const char*)g_pWorldController->GetGameSettingValue(0x44),
                    (const char*)g_pWorldController->GetGameSettingValue(0x45), 0);
                Element* pMessage = UI_FindMenu(g_idMenuMessage);
                pMenu->SetProperty((Property)(unsigned short)g_idMagicSelectedProperty, (int)pSource, 8);
                pMessage->TimingUpdate();
                pMessage->SetProperty((Property)(unsigned short)g_idMenuMessage_on_result,
                    (int)UI_OnDeleteSpellAnswer, 0x20);
                pMessage->PerformLayout(1);
            }
        } else {
            UI_ShowMessageBox((const char*)g_pWorldController->GetGameSettingValue(0x33C), 0, true);
        }
    }
    return true;
}

// NOT MATCHING YET (0x00610170): 273 bytes against 276; the original pops the
// menu creation's argument on its own and ours merges it into the next call's.
void __cdecl UI_OpenRestMenu(int iMode) {   // 0x00610170
    if (g_pWorldController->m_pGvarCharGenState->m_fValue == 0.0f) g_iUnknown7D5BB8 = 1;
    if (g_iUnknown7D5BB8) {
        Element* pMenu = UI_FindMenu(g_idMenuRestWait);
        if (!pMenu) {
            pMenu = CreateSkillsMenu(g_idMenuRestWait);
            if (!FUN_00587970(pMenu, g_idMenuRestWait, g_idMenuRestWait_hour_text, g_idMenuRestWait_scrollbar,
                    g_idMenuRestWait_rest_button, g_idMenuRestWait_wait_button, g_idMenuRestWait_cancel_button,
                    0xFFFF80B4))
                FUN_0060fc40(pMenu);
        }
        UI_RequestMenuModeOn(g_idMenuRestWait);
        FUN_00610290(iMode);
        pMenu->TimingUpdate();
        PropertyValue kOne;
        kOne.m_iInteger = 1;
        pMenu->SetProperty((Property)(unsigned short)g_idMenuRestWait_hours, kOne, 1);
        pMenu->SetProperty((Property)0xFFFF80AE, (int)ReturnTrueHandler, 0x20);
        pMenu->PerformLayout(1);
        pMenu->TimingUpdate();
        pMenu->PerformLayout(1);
    }
}
