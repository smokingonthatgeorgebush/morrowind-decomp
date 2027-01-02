// Opening menus: find or create the menu, build it, and lay it out.
#include <game/debug.h>
#include <game/iterated_list.h>
#include <game/menu_position.h>
#include <game/ui.h>
#include <ni/NiRefObject.h>

extern UI_ID g_idMenuSpecialization;            // 0x007d6878
extern UI_ID g_idMenuInput;                     // 0x007d37e0

void UI_BuildStatMenu(Element* pMenu);              // 0x006241c0
void UI_LayoutStatMenu();                            // 0x00628de0
void UI_BuildInputMenu(Element* pMenu);              // 0x005c7bf0
void __cdecl UI_BuildSpecializationMenu(Element*);   // 0x0061f490
void UI_BuildMagicMenu(Element* pMenu);              // 0x005dfea0
void UpdateActiveMagicEffectIcons();                            // 0x005e2480
void UI_SetUpQuickMenu(Element* pMenu);              // 0x00606600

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
    pMenu->SetProperty(UI_PROPERTY_BECOME_FRONT, (int)&ReturnTrueHandler, 0x20);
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
    g_kPlayerWeapons.RemoveAll();
}

// The game's version in the corner of the screen while the options menu is open.
// The compiler-generated destructor for this pointer (0x005fa950) releases it at exit.
static NiPointer<NiRefObject> g_spVersionText;          // 0x007d4f48

extern "C" int g_g007c6cb0;                              // the node that text on the screen is under
extern UI_ID g_idMenuOptions;                            // 0x007d4f10
extern UI_ID g_idMenuOptions_was_in_menu_mode;           // 0x007d4fb4
extern UI_ID g_idMenuSwimFillBar;                        // 0x007d71d0
extern bool g_bScreenTextWasHidden;                      // 0x007d4fe4: working name
extern bool g_bOptionsHidMenus;                          // 0x007d5004: working name

// NiNode as far as it is used here. NiNode.h would renumber g_spVersionText's
// initializer.
class ScreenTextNode {
public:
    virtual void VirtualSlot00();
    virtual void VirtualSlot04();
    virtual void VirtualSlot08();
    virtual void VirtualSlot0C();
    virtual void VirtualSlot10();
    virtual void VirtualSlot14();
    virtual void VirtualSlot18();
    virtual void VirtualSlot1C();
    virtual void VirtualSlot20();
    virtual void VirtualSlot24();
    virtual void VirtualSlot28();
    virtual void VirtualSlot2C();
    virtual void VirtualSlot30();
    virtual void VirtualSlot34();
    virtual void VirtualSlot38();
    virtual void VirtualSlot3C();
    virtual void VirtualSlot40();
    virtual void VirtualSlot44();
    virtual void VirtualSlot48();
    virtual void VirtualSlot4C();
    virtual void SetAppCulled(bool bCulled);                                // 0x50
    virtual void VirtualSlot54();
    virtual void VirtualSlot58();
    virtual void VirtualSlot5C();
    virtual void VirtualSlot60();
    virtual void VirtualSlot64();
    virtual void VirtualSlot68();
    virtual void VirtualSlot6C();
    virtual void VirtualSlot70();
    virtual void VirtualSlot74();
    virtual void VirtualSlot78();
    virtual void VirtualSlot7C();
    virtual void VirtualSlot80();
    virtual void VirtualSlot84();
    virtual void VirtualSlot88();
    virtual void VirtualSlot8C();
    virtual void VirtualSlot90();
    virtual void VirtualSlot94();
    virtual NiPointer<NiRefObject> DetachChild(NiRefObject* pChild);        // 0x98
};

class MenuModes {
public:
    void LeaveMenuMode(UI_ID id);    // 0x00596680
};

// Only the menu controller is needed here; world_controller.h would renumber
// the initializer of g_spVersionText.
struct OptionsGame {
    char m_pad000[0x2E4];
    MenuModes* m_pMenuController;    // +0x2E4
};
extern OptionsGame* g_pOptionsGame;    // 0x007c67dc

bool __cdecl UI_DetachOptionsBackground(Element* pMenu) {   // 0x005fcb30
    if (g_spVersionText) {
        ((ScreenTextNode*)g_g007c6cb0)->DetachChild(g_spVersionText);
        ((ScreenTextNode*)g_g007c6cb0)->SetAppCulled(g_bScreenTextWasHidden);
        g_spVersionText = 0;
    }
    if (pMenu) {
        PropertyKey kKey = *(PropertyKey*)&g_idMenuOptions_was_in_menu_mode;
        if (pMenu->GetProperty(kKey, 0x10, 0, 0).m_eProperty != (Property)0x80BD)
            UI_RequestMenuModeOff((unsigned short)g_idMenuOptions);
        if (g_bOptionsHidMenus) {
            g_pOptionsGame->m_pMenuController->LeaveMenuMode(g_idMenuOptions);
            g_bOptionsHidMenus = false;
        }
        Element* pHelp = UI_FindHelpLayerMenu((unsigned short)g_idMenuSwimFillBar);
        if (pHelp) pHelp->ShowWithEvent(true);
    }
    return true;
}
