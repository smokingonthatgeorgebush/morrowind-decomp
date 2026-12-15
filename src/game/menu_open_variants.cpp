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

void FUN_006241c0(Element* pMenu);              // 0x006241c0
void FUN_00628de0();                            // 0x00628de0
void FUN_005972c0(Element* pMenu, int iArg);    // 0x005972c0
void FUN_005c7bf0(Element* pMenu);              // 0x005c7bf0
void FUN_0061f490(Element* pMenu);              // 0x0061f490
void FUN_005dfea0(Element* pMenu);              // 0x005dfea0
void FUN_005e2480();                            // 0x005e2480
void FUN_00606600(Element* pMenu);              // 0x00606600
void FUN_00595230(UI_ID id);                    // 0x00595230

void UI_OpenStatMenu() {
    Element* pMenu = UI_FindMenu(g_idMenuStat);
    if (!pMenu) {
        pMenu = UI_CreateMenu(g_idMenuStat);
        FUN_006241c0(pMenu);
    }
    pMenu->TimingUpdate();
    pMenu->PerformLayout(1);
    FUN_00628de0();
    FUN_005972c0(pMenu, 0);
    UI_ScrollPane_UpdateScrollBars(pMenu);
}

void UI_OpenSpecializationMenu() {
    Element* pMenu = UI_FindMenu(g_idMenuSpecialization);
    if (!pMenu) {
        pMenu = UI_CreateMenu(g_idMenuSpecialization);
        FUN_0061f490(pMenu);
    }
    pMenu->TimingUpdate();
    pMenu->SetProperty((Property)0xFFFF80AE, (int)&FUN_00727b50, 0x20);
    pMenu->PerformLayout(1);
}

void UI_OpenMagicMenu() {
    Element* pMenu = UI_FindMenu(g_idMenuMagic);
    if (!pMenu) {
        pMenu = UI_CreateMenu(g_idMenuMagic);
        FUN_005dfea0(pMenu);
        FUN_005e2480();
    }
    pMenu->TimingUpdate();
    pMenu->PerformLayout(1);
    pMenu->TimingUpdate();
    FUN_005972c0(pMenu, 0);
    pMenu->PerformLayout(1);
}

void UI_TraceInventoryMenu(Element* pMenu) {
    if (pMenu) DebugTrace(pMenu, UI_GetIDName(g_idMenuInventory));
    DAT_007d3b30.RemoveAll();
}

// NOT MATCHING YET (0x005c7ed0, 0x00607490): the input and quick menu openers
// are the same find-or-create shape as the ones above, but the original pops
// the create call's argument and the builder's separately (`add esp,4` after
// the create, `add esp,8` after the builder) where VC6 merges them into one
// `add esp,8`/`0xc` (68 vs 71 and 92 vs 95 bytes). Tried the builder and the
// create as separate statements and a local for the id; not tried: other
// declarations of the builder.
//
// NOT MATCHING YET (0x005fa950, 0x006095f0, 0x00609640, 0x00609690, 0x006096e0,
// 0x00609730, 0x00609780, 0x006097d0, 0x00609820): each drops a reference on a
// global NiRefObject, but the original decrements through a separate load and
// store (`mov edx,[eax+4]; dec edx; mov [eax+4],edx`) and re-tests the pointer
// before the virtual delete (35 bytes against 26 with DecRefCount, a local
// pointer, an address-of-count local or `NiPointer`).
