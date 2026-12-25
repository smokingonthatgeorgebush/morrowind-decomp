// Asking how many of a stack to take. Function names are working names.
#include <stdio.h>
#include <string.h>
#include <game/ui.h>
#include <game/world_controller.h>

extern UI_ID g_idMenuQuantity_func;   // 0x007d524c
extern UI_ID g_idMenuQuantity_is_new_inv;   // 0x007d5268
extern UI_ID g_idMenuQuantity_buttonok;   // 0x007d5274
extern UI_ID g_idMenuQuantity;   // 0x007d5280
extern UI_ID g_idMenuQuantity_amount;   // 0x007d52c8
extern UI_ID g_idMenuQuantity_scrollbar;   // 0x007d52ee
extern UI_ID g_idMenuQuantity_buttoncancel;   // 0x007d530c
extern UI_ID g_idMenuQuantity_message;   // 0x007d535c
extern UI_ID g_idPartScrollBar_max;   // 0x007d7fe8
extern UI_ID g_idPartScrollBar_jump_x;   // 0x007d7ff8
extern UI_ID g_idPartScrollBar_current;   // 0x007d8078

class ScratchBuffers {
public:
    char* Get();                                    // 0x004d51b0
};
extern ScratchBuffers g_kScratchBuffers;            // 0x007cb478

Element* __cdecl CreateSkillsMenu(UI_ID id);        // 0x00595400
void __cdecl UI_BuildQuantityMenu(Element* pMenu);  // 0x00602d70: working name
void __cdecl UI_IsConsoleEvent();                   // 0x0058f790
void UI_QuantityMenuDestroy();                      // 0x006037c0: working name
void UI_QuantityMenuOk();                           // 0x006039b0: working name
void UI_QuantityMenuCancel();                       // 0x00603950: working name
void __cdecl UI_RequestClearHelpMenu();             // 0x00595e20

// NOT MATCHING YET (0x00603540): 1 byte short; the original loads the scroll bar maximum id
// into ecx where ours uses eax. Tried decrement and argument forms, --iMax in the
// call, a second local for the lowered value and a local for the property id.
void __cdecl UI_ShowQuantityMenu(const char* pcName, int iUnused, void* pfnDone, int iMax) {   // 0x00603540
    char acName[64];
    strcpy(acName, pcName);
    if (strcmp(acName, "Gold_001") == 0) acName[4] = 0;
    Element* pMenu = UI_FindMenu(g_idMenuQuantity);
    if (!pMenu) {
        pMenu = CreateSkillsMenu(g_idMenuQuantity);
        UI_BuildQuantityMenu(pMenu);
        pMenu->SetProperty(UI_PROPERTY_UNFOCUS, (int)UI_IsConsoleEvent, 0x20);
        pMenu->SetProperty(UI_PROPERTY_ENTER, (int)UI_QuantityMenuDestroy, 0x20);
    }
    char* pcBuffer = g_kScratchBuffers.Get();
    Element* pMessage = pMenu->Get58(g_idMenuQuantity_message);
    Element* pAmount = pMenu->Get58(g_idMenuQuantity_amount);
    Element* pScroll = pMenu->Get58(g_idMenuQuantity_scrollbar);
    UI_RequestClearHelpMenu();
    pMenu->TimingUpdate();
    PropertyValue kOn;
    kOn.m_iInteger = UI_PROPERTY_TRUE;
    pMenu->SetProperty((Property)(unsigned short)g_idMenuQuantity_is_new_inv, kOn, 0x10);
    if (iMax > 10) pScroll->SetProperty((Property)(unsigned short)g_idPartScrollBar_jump_x, iMax / (iMax / 2), 1);
    pMessage->SetText(!acName[0] ? (const char*)g_pWorldController->GetGameSettingValue(GMST_sNoName) : acName);
    sprintf(pcBuffer, "%i", iMax);
    pAmount->SetText(pcBuffer);
    iMax--;
    pScroll->SetProperty((Property)(unsigned short)g_idPartScrollBar_max, iMax, 1);
    pScroll->SetProperty((Property)(unsigned short)g_idPartScrollBar_current, iMax, 1);
    pMenu->SetProperty((Property)(unsigned short)g_idMenuQuantity_func, (int)pfnDone, 0x20);
    pMenu->Get58(g_idMenuQuantity_buttonok)->SetProperty(UI_PROPERTY_CLICK, (int)UI_QuantityMenuOk, 0x20);
    pMenu->Get58(g_idMenuQuantity_buttoncancel)->SetProperty(UI_PROPERTY_CLICK, (int)UI_QuantityMenuCancel, 0x20);
    pMenu->PerformLayout(1);
    pMenu->TimingUpdate();
    pMenu->PerformLayout(1);
}
