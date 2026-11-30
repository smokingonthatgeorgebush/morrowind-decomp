// The UI: elements (MWSE TES3::UI::Element), the menu roots and the menu
// functions. An element keeps its children in a std::vector and its
// properties in a std::map, as VC6's STL lays them out.
#ifndef GAME_UI_H
#define GAME_UI_H

#include <map>
#include <vector>
#include <mw/common.h>
#include <game/ui_id.h>

typedef short Property;

struct PropertyValue {
    int m_iValue;            // +0x00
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
    void SetProperty(Property eProperty, int iValue, int iType);   // 0x00581f30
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
    std::map<Property, PropertyValue> m_mapProperties;   // +0x02C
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

#endif // GAME_UI_H
