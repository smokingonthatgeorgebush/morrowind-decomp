// Creating or refreshing the map menu. Function names are working names unless
// MWSE's.
#include <game/ui.h>
#include <game/world_controller.h>

extern UI_ID g_idMenuMap;                           // 0x007d45f2
extern UI_ID g_idMenuMap_panel;                     // 0x007d45ae
extern UI_ID g_idMenuMap_pane;                      // 0x007d4750
extern UI_ID g_idMenuMap_world_map_created;         // 0x007d4664
extern UI_ID g_idPartDragMenu_on_resizing;          // 0x007d7992

struct DeferredCall {
    Element* m_pElement;
    bool (*m_pfnHandler)();
    int m_iUnused;                                  // left unset
};
struct CallSink {
    void Push(DeferredCall kCall);                  // 0x0058e560
};

bool FUN_00587970(Element* pElement, UI_ID idA, UI_ID idB, int iC, int iD);   // 0x00587970
void __cdecl FUN_005e8de0(Element* pMenu);          // 0x005e8de0
void __cdecl LoadMenuPosition(Element* pMenu, int iArg);   // 0x005972c0
void __cdecl UI_MapHoverWorld(Element* pElement, int iProperty, int iData0, int iData1, Element* pSource);   // 0x005ed310
void __cdecl FUN_005ed850(Element* pElement, int iProperty, int iData0, int iData1, Element* pSource);   // 0x005ed850
void __cdecl FUN_005ec250(Element* pMenu);          // 0x005ec250
void UI_UpdateMapNotes();                           // 0x005e99c0
void UI_OnMapDestroy();                             // 0x005e9830
void UI_MapMouseOver();                             // 0x005eb650
void UI_HudResized();                               // 0x005f5c90
void UI_MapResized();                               // 0x005eddb0: working name
void UI_MapKey();                                   // 0x00727b50: working name
bool UI_MapFrameUpdate();                           // 0x005eb760: MWSE's TES3_ui_MenuMap_updateLocalPlayer

static inline void SetUpNewMap(Element* pMenu) {
    if (!FUN_00587970(pMenu, g_idMenuMap, g_idMenuMap_panel, (short)g_idMenuMap_pane, 0xFFFF80B4)) {
        FUN_005e8de0(pMenu);
    }
    pMenu->SetProperty((Property)0xFFFF8047, (int)UI_OnMapDestroy, 8);
    pMenu->SetProperty((Property)0xFFFF8044, (int)UI_MapMenuToggleEvent, 0x20);
    pMenu->SetProperty((Property)0xFFFF8045, (int)UI_MapMouseOver, 0x20);
    pMenu->SetProperty((Property)0xFFFF8038, (int)UI_HudResized, 0x20);
    pMenu->SetEventHandler(0xFFFF80AE, (void*)UI_MapKey);
    pMenu->SetEventHandler(0xFFFF8040, (void*)UI_MapResized);
    pMenu->SetEventHandler((unsigned short)g_idPartDragMenu_on_resizing, (void*)UI_MapMenuUpdateEvent);
}

// NOT MATCHING YET (0x005e95a0): 3 bytes short; the original cleans up the stack
// separately after creating the menu and after the content check, ours merges the two.
void UI_OpenMapMenu() {   // 0x005e95a0
    Element* pMenu = UI_FindMenu(g_idMenuMap);
    if (!pMenu) {
        pMenu = UI_CreateMenu(g_idMenuMap);
        SetUpNewMap(pMenu);
    }
    pMenu->TimingUpdate();
    pMenu->PerformLayout(1);
    pMenu->TimingUpdate();
    PropertyValue kOn;
    kOn.m_iInteger = 0xFFFF80BE;
    pMenu->SetProperty((Property)(unsigned short)g_idMenuMap_world_map_created, kOn, 0x10);
    LoadMenuPosition(pMenu, 0);
    bool bVisible = pMenu->m_bVisibleAtLastUpdate;
    pMenu->SetVisible(true);
    pMenu->PerformLayout(1);
    pMenu->TimingUpdate();
    UI_MapHoverWorld(pMenu, 0xFFFF80B4, 0, 0, pMenu);
    UI_UpdateMapMarkers(0, 0);
    FUN_005ec250(pMenu);
    pMenu->PerformLayout(1);
    pMenu->TimingUpdate();
    FUN_005ed850(pMenu, 0xFFFF80B4, 0, 0, pMenu);
    UI_UpdateMapMarkers(0, 0);
    FUN_005ec250(pMenu);
    pMenu->PerformLayout(1);
    pMenu->TimingUpdate();
    pMenu->SetVisible(bVisible);
    UI_UpdateMapNotes();
    DeferredCall kCall;
    kCall.m_pElement = pMenu;
    kCall.m_pfnHandler = UI_MapFrameUpdate;
    ((CallSink*)g_pWorldController->m_pMenuController->m_pMenuInputController)->Push(kCall);
    pMenu->PerformLayout(1);
}
