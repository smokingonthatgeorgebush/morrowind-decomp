// Opening the inventory select menu (pick an item from an actor's or a
// container's inventory). The main function's name is MWSE's.
#include <game/actor.h>
#include <game/object.h>
#include <game/reference.h>
#include <game/ui.h>
#include <game/world_controller.h>

extern UI_ID g_idMenuInventorySelect;                    // 0x007d3c14
extern UI_ID g_idMenuInventorySelect_scrollpane;         // 0x007d3b98
extern UI_ID g_idMenuInventorySelect_prompt;             // 0x007d3bac
extern UI_ID g_idMenuInventorySelect_func;               // 0x007d3c68
extern UI_ID g_idMenuInventorySelect_container_object;   // 0x007d3c3c
extern UI_ID g_idMenuInventorySelect_container;          // 0x007d3c32
extern UI_ID g_idMenuInventorySelect_object_refr;        // 0x007d3c96

Element* __cdecl CreateSkillsMenu(UI_ID id);             // 0x00595400
// Variadic: callers pass five or eight arguments, and a short among the
// extras is sign-extended.
bool UI_RestoreSavedLayout(Element* pMenu, UI_ID idMenu, UI_ID idPrompt, ...);   // 0x00587970
void UI_BuildInventorySelectMenu(Element* pMenu);        // 0x005d3390: working name
bool UI_ScrollStepEvent(Element* pElement, int iEvent, int iA, int iB);   // 0x00649bb0
void __cdecl UI_IsConsoleEvent();                        // 0x0058f790
bool __cdecl ReturnTrueHandler(Element* pElement, int iA, int iB, int iC, Element* pSource);   // 0x00727b50
// Fills the menu with the items to choose from; returns how many there are.
int UI_FillInventorySelectMenu();                        // 0x005d3e70: working name
void UI_SaveMenuPosition(Element* pMenu, int iUnknown);  // 0x00596fa0

// NOT MATCHING YET (0x005d35b0): 579 bytes against 582; only the menu
// creation's argument is popped differently: the original pops it on its own
// (add esp,4) while loading the next call's arguments, ours merges it into
// that call's add esp,0x18. UI_OpenRestMenu (0x00610170) has the same
// difference. Tried: the creator through an inline wrapper, its result in a
// second local, the creator and UI_RestoreSavedLayout declared variadic, and the scroll
// pane id in a local, and the setup call through an inline wrapper or in its
// own block. TES3_ShowScrollMenu (0x006138a0) pops the same way.
// Opens the menu on pObject's inventory; pfnPicked runs when an item is
// chosen. With nothing to choose the menu closes again and says so.
void __cdecl TES3_UI_showInventorySelectMenu(void* pObject, void (*pfnPicked)(), const char* pcTitle) {   // 0x005d35b0
    Element* pMenu = UI_FindMenu(g_idMenuInventorySelect);
    if (!pMenu) {
        pMenu = CreateSkillsMenu(g_idMenuInventorySelect);
        if (!UI_RestoreSavedLayout(pMenu, g_idMenuInventorySelect, g_idMenuInventorySelect_prompt,
                          g_idMenuInventorySelect_scrollpane, 0xFFFF80B4))
            UI_BuildInventorySelectMenu(pMenu);
        pMenu->SetProperty((Property)0xFFFF8036, (int)UI_ScrollStepEvent, 0x20);
        pMenu->SetProperty((Property)0xFFFF8037, (int)UI_ScrollStepEvent, 0x20);
        pMenu->SetEventHandler(0xFFFF8043, UI_IsConsoleEvent);
        pMenu->SetEventHandler(0xFFFF80AE, ReturnTrueHandler);
        pMenu->m_fAlpha = 1.0f;
        pMenu->m_bFlagColourChanged = true;
    }
    pMenu->SetProperty((Property)(unsigned short)g_idMenuInventorySelect_func, (int)pfnPicked, 0x20);
    Element* pPrompt = pMenu->Get58(g_idMenuInventorySelect_prompt);
    if (pPrompt) pPrompt->SetText(pcTitle);
    pMenu->TimingUpdate();
    BaseObject* pContainer = (BaseObject*)pObject;
    Inventory* pInventory = 0;
    if (pContainer->m_kObjectType.Get() == 'AERC' || pContainer->m_kObjectType.Get() == '_CPN'
        || pContainer->m_kObjectType.Get() == 'TNOC') {
        pContainer->GetItemStacks();
        pInventory = &((Actor*)pContainer)->m_kInventory;
    }
    pMenu->SetProperty((Property)(unsigned short)g_idMenuInventorySelect_container_object, (int)pContainer, 8);
    pMenu->SetProperty((Property)(unsigned short)g_idMenuInventorySelect_container, (int)pInventory, 8);
    pMenu->SetText(pContainer->GetName());
    if (!UI_FillInventorySelectMenu()) {
        Element* pOld = UI_FindMenu(g_idMenuInventorySelect);
        if (pOld) {
            Element* pSelect = UI_FindMenu(g_idMenuInventorySelect);
            UI_SaveMenuPosition(pSelect, 0);
            PropertyKey kKey;
            kKey.m_id = g_idMenuInventorySelect_object_refr;
            Reference* pReference = (Reference*)pSelect->GetProperty(kKey, 8, 0, 0).m_pPointer;
            if (pReference && pReference->m_pBaseObject->m_kObjectType.Get() == 'TNOC') {
                ((Actor*)pReference->m_pBaseObject)->OnCloseInventory(pReference, 0);
            }
            delete pOld;
        }
        UI_ShowMessageBox((const char*)g_pWorldController->GetGameSettingValue(0x352), 0, true);
        return;
    }
    pMenu->PerformLayout(1);
    pMenu->TimingUpdate();
    pMenu->PerformLayout(1);
}
