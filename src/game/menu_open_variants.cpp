// Opening menus: find or create the menu, build it, and lay it out.
#include <game/debug.h>
#include <game/iterated_list.h>
#include <game/ui.h>

extern UI_ID g_idMenuStat;                      // 0x007d6b9c
extern UI_ID g_idMenuSpecialization;            // 0x007d6878
extern UI_ID g_idMenuInput;                     // 0x007d37e0
extern UI_ID g_idMenuMagic;                     // 0x007d431e
extern UI_ID g_idMenuInventory;                 // 0x007d3988
extern IteratedList DAT_007d3b30;               // 0x007d3b30
extern UI_ID g_idMenuQuick;                     // 0x007d55cc

void UI_BuildStatMenu(Element* pMenu);              // 0x006241c0
void UI_LayoutStatMenu();                            // 0x00628de0
void LoadMenuPosition(Element* pMenu, int iArg);    // 0x005972c0
void FUN_005c7bf0(Element* pMenu);              // 0x005c7bf0
void __cdecl UI_BuildSpecializationMenu(Element*);   // 0x0061f490
void UI_BuildMagicMenu(Element* pMenu);              // 0x005dfea0
void UpdateActiveMagicEffectIcons();                            // 0x005e2480
void FUN_00606600(Element* pMenu);              // 0x00606600

void UI_OpenStatMenu() {
    Element* pMenu = UI_FindMenu(g_idMenuStat);
    if (!pMenu) {
        pMenu = UI_CreateMenu(g_idMenuStat);
        UI_BuildStatMenu(pMenu);
    }
    pMenu->TimingUpdate();
    pMenu->PerformLayout(1);
    UI_LayoutStatMenu();
    LoadMenuPosition(pMenu, 0);
    UI_ScrollPane_UpdateScrollBars(pMenu);
}

void UI_OpenSpecializationMenu() {
    Element* pMenu = UI_FindMenu(g_idMenuSpecialization);
    if (!pMenu) {
        pMenu = UI_CreateMenu(g_idMenuSpecialization);
        UI_BuildSpecializationMenu(pMenu);
    }
    pMenu->TimingUpdate();
    pMenu->SetProperty((Property)0xFFFF80AE, (int)&ReturnTrueHandler, 0x20);
    pMenu->PerformLayout(1);
}

void UI_OpenMagicMenu() {
    Element* pMenu = UI_FindMenu(g_idMenuMagic);
    if (!pMenu) {
        pMenu = UI_CreateMenu(g_idMenuMagic);
        UI_BuildMagicMenu(pMenu);
        UpdateActiveMagicEffectIcons();
    }
    pMenu->TimingUpdate();
    pMenu->PerformLayout(1);
    pMenu->TimingUpdate();
    LoadMenuPosition(pMenu, 0);
    pMenu->PerformLayout(1);
}

void UI_TraceInventoryMenu(Element* pMenu) {
    if (pMenu) DebugTrace(pMenu, UI_GetIDName(g_idMenuInventory));
    DAT_007d3b30.RemoveAll();
}

// NOT MATCHING YET (0x005fa950, 0x006095f0, 0x00609640, 0x00609690, 0x006096e0,
// 0x00609730, 0x00609780, 0x006097d0, 0x00609820): each drops a reference on a
// global NiRefObject, but the original decrements through a separate load and
// store (`mov edx,[eax+4]; dec edx; mov [eax+4],edx`) and re-tests the pointer
// before the virtual delete (35 bytes against 26 with DecRefCount, a local
// pointer, an address-of-count local or `NiPointer`).
// Retried: a free inline taking the count by reference or pointer emits
// `dec [ecx+4]`; a member doing the decrement through a reference, a pointer
// or a separate value is 26 to 30 bytes.
