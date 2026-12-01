// The UI: elements (MWSE TES3::UI::Element), the menu roots and the menu
// functions. An element keeps its children in a std::vector and its
// properties in a std::map, as VC6's STL lays them out.
#ifndef GAME_UI_H
#define GAME_UI_H

#include <map>
#include <vector>
#include <mw/common.h>
#include <game/ui_id.h>

class MobileActor;
class Reference;
class Statistic;

typedef short Property;

// A property id as Element::GetProperty takes it: passed by value as a
// four-byte struct whose low half is the id (0x005c0860 pushes a dword
// straight from an id variable).
struct PropertyKey {
    UI_ID m_id;
    short m_sUnused;
};

// A property's value (MWSE PropertyValue). It has a constructor, so VC6
// returns it through a hidden pointer, as GetProperty's callers expect.
union PropertyValue {
    PropertyValue() {}
    int m_iInteger;
    float m_fFloat;
    void* m_pPointer;
};

// What the property map stores per id: the value and its type.
struct PropertyEntry {
    PropertyValue m_kValue;  // +0x00
    unsigned char m_ucType;  // +0x04 (low 7 bits)
};

class Element {
public:
    ~Element();                                     // 0x00577fb0
    Element* CreateChild();
    Element* GetTopLevelParent();
    Element* FindChild(UI_ID id);
    void TimingUpdate();                            // 0x00583b60
    void UpdateSceneGraph();
    void UpdateLayoutContent();
    void DestroyChildren();
    void RemoveProperty(Property eProperty);
    short GetPropertyType(Property eProperty);
    PropertyValue GetProperty(PropertyKey kProperty, int iType, int iUnknown1, int iUnknown2);   // 0x00581440
    void SetProperty(Property eProperty, int iValue, int iType);   // 0x00581f30
    void PerformLayout(int bUpdateTimestamp);       // 0x00583b70
    bool CheckMouseEventInElement(int iX, int iY);  // 0x00587730
    void FUN_00587050();                            // updates the position
    void FUN_005871b0();                            // updates the scene node
    void FUN_0057b880();
    void FUN_0057c3e0(int iUnknown);
    void FUN_0057d170();
    void FUN_0057dca0();
    void FUN_005837e0(Element* pElement);
    void FUN_00589680(UI_ID id);                    // makes this a menu with the given id
    void FUN_0057f270(int iUnknown);
    void ReattachToParent(Element* pParent);
    void SetAutoWidth(bool bAuto);
    void SetAutoHeight(bool bAuto);
    Element* FUN_0057b390();                        // allocates a child
    void FUN_0057b740(Element* pChild, int iUnknown);   // adds a child
    void FUN_00583300(Element* pParent, int iUnknown);  // moves to the top of the parent

    char m_cTag;                                    // +0x000: 'X' alive, 'x' destroyed
    char m_pad001[3];
    char m_aName[0x10];                             // +0x004 (MWSE: a String)
    UI_ID m_id;                                     // +0x014
    char m_pad016[2];
    std::vector<Element*> m_vChildren;              // +0x018
    Element* m_pParent;                             // +0x028
    std::map<Property, PropertyEntry> m_mapProperties;   // +0x02C
    char m_pad03C[0x70 - 0x3C];
    int m_iUpdateReqTimestamp;                      // +0x070
    bool m_bFlagExtendImageToBounds;                // +0x074
    bool m_bVisible;                                // +0x075
    bool m_bVisibleAtLastUpdate;                    // +0x076
    bool m_bFlagColourChanged;                      // +0x077
    bool m_bFlagPosChanged;                         // +0x078
    bool m_bFlagSizeChanged;                        // +0x079
    bool m_bFlagVisibilityChanged;                  // +0x07A
    bool m_bFlagClippingChanged;                    // +0x07B
    bool m_bFlagContentChanged;                     // +0x07C
    char m_pad07D[2];
    bool m_bFlagConsumeMouseEvents;                 // +0x07F
    char m_pad080[0x88 - 0x80];
    void* m_pSceneNode;                             // +0x088 (an NiPointer)
    void* m_pExtraData;                             // +0x08C
    char m_pad090[0xEC - 0x90];
    int m_iWidth;                                   // +0x0EC
    int m_iHeight;                                  // +0x0F0
    int m_iChildOffsetX;                            // +0x0F4
    int m_iChildOffsetY;                            // +0x0F8
    char m_pad0FC[0x114 - 0xFC];
    bool m_bFlagAutoWidth;                          // +0x114
    bool m_bFlagAutoHeight;                         // +0x115
    char m_pad116[0x160 - 0x116];
    int m_iContentType;                             // +0x160 (a Property)
};
MW_ASSERT_OFFSET(Element, m_id, 0x14);
MW_ASSERT_OFFSET(Element, m_vChildren, 0x18);
MW_ASSERT_OFFSET(Element, m_pParent, 0x28);
MW_ASSERT_OFFSET(Element, m_mapProperties, 0x2C);
MW_ASSERT_OFFSET(Element, m_iUpdateReqTimestamp, 0x70);
MW_ASSERT_OFFSET(Element, m_bVisible, 0x75);
MW_ASSERT_OFFSET(Element, m_bFlagConsumeMouseEvents, 0x7F);
MW_ASSERT_OFFSET(Element, m_pSceneNode, 0x88);
MW_ASSERT_OFFSET(Element, m_iChildOffsetX, 0xF4);
MW_ASSERT_OFFSET(Element, m_bFlagAutoWidth, 0x114);
MW_ASSERT_OFFSET(Element, m_iContentType, 0x160);

class MenuController;

class MenuInputController {
public:
    void FlushBufferedTextEvents();
    Element* CheckMouseEventInChildren(Element* pParent, int iX, int iY);

    char m_aPick[0x38];                     // +0x00 (an NiPick)
    MenuController* m_pMenuController;      // +0x38
    Element* m_pPointerMoveEventSource;     // +0x3C
    Element* m_pPointerMovePreviousEventSource;   // +0x40
    Element* m_pButtonPressEventSource;     // +0x44
    Element* m_pButtonPressPreviousEventSource;   // +0x48
    char m_pad4C[4];
    int m_iLastMouseX;                      // +0x50
    int m_iLastMouseY;                      // +0x54
    bool m_bFlagUpdateOnMouseReleased;      // +0x58
    bool m_bIsMouseButtonHeldDown;          // +0x59
    bool m_bTransitionToMenuMode;           // +0x5A
    char m_pad5B;
    int m_iRepeatKeyCode;                   // +0x5C
    float m_fRepeatKeyTimer;                // +0x60
    char m_aEvents[0x20];                   // +0x64
    bool m_bShiftKeyDown;                   // +0x84
    char m_pad85[3];
    Element* m_pTextInputFocus;             // +0x88
};
MW_ASSERT_OFFSET(MenuInputController, m_pMenuController, 0x38);
MW_ASSERT_OFFSET(MenuInputController, m_iRepeatKeyCode, 0x5C);
MW_ASSERT_OFFSET(MenuInputController, m_pTextInputFocus, 0x88);

class MenuController {
public:
    void FUN_00596790();                    // closes the loading screen's menu mode

    Element* m_pMainRoot;                   // +0x00
    Element* m_pHelpRoot;                   // +0x04
    void* m_pMainNode;                      // +0x08
    void* m_pHelpNode;                      // +0x0C
    MenuInputController* m_pMenuInputController;   // +0x10
    char m_pad14[0x20 - 0x14];
    void* m_pScriptCompiler;                // +0x20
    unsigned int m_uiGameplayFlags;         // +0x24
    int m_iHelpDelay;                       // +0x28
    bool m_bFlagClearHelpMenu;              // +0x2C
    char m_pad2D[3];
    Element* m_pMenuAtFront;                // +0x30
    bool m_bInventoryMenuEnabled;           // +0x34
    bool m_bStatsMenuEnabled;               // +0x35
    bool m_bMagicMenuEnabled;               // +0x36
    bool m_bMapMenuEnabled;                 // +0x37
    char m_pad38[4];
    UI_ID m_idMenuModeRequest;              // +0x3C: the menu that asked for menu mode
};
MW_ASSERT_OFFSET(MenuController, m_pMenuInputController, 0x10);
MW_ASSERT_OFFSET(MenuController, m_uiGameplayFlags, 0x24);
MW_ASSERT_OFFSET(MenuController, m_idMenuModeRequest, 0x3C);

extern Element* g_pUIMainRoot;   // 0x007d1c28
extern Element* g_pUIHelpRoot;   // 0x007d1c74

Element* UI_FindMenu(UI_ID id);                // 0x00595370
Element* UI_CreateMenu(UI_ID id);
Element* UI_FindHelpLayerMenu(UI_ID id);
Element* UI_GetMenuOnTop();
void UI_MoveMenuToFront(Element* pElement);
bool UI_RequestMenuModeOn(UI_ID idMenu);
bool UI_RequestMenuModeOff(UI_ID idMenu);      // 0x00595270: the id is unused
const char* UI_GetIDName(UI_ID id);            // 0x0057b220
void FUN_005958e0();                           // updates the menu focus
void UI_SaveMenuPosition(Element* pMenu, int iUnknown);   // 0x00596fa0
void UI_UpdateInventoryTiles();                // 0x005cc910
void UI_UpdateStatsPane();                     // 0x006266d0
void UI_UpdateFillBar(UI_ID id, float fCurrent, float fMax);   // 0x006262d0
void UI_UpdateEncumbrance();                    // 0x005cd1b0
Element* UI_ShowMessageBox(const char* pcMessage, const char* pcImage, bool bShowInDialog);   // 0x005f90c0
void FUN_005f73d0(Statistic* pHealth);          // updates the HUD's enemy health bar
void UI_ConsoleLogResult(const char* pcText, bool bUnknown);   // 0x005b2c20
void UI_ScrollPane_UpdateScrollBars(Element* pScrollPane);   // 0x00649e40
bool FUN_00727b50(Element* pOwner, int iEvent, int iData0, int iData1, Element* pSource);   // a folded "return true" event handler

#endif // GAME_UI_H
