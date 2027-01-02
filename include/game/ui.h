// The UI: elements (MWSE TES3::UI::Element), the menu roots and the menu
// functions. An element keeps its children in a std::vector and its
// properties in a std::map, as VC6's STL lays them out.
#ifndef GAME_UI_H
#define GAME_UI_H

#include <map>
#include <string>
#include <vector>
#include <mw/common.h>
#include <game/ni_pick.h>
#include <game/ui_id.h>
#include <game/ui_property.h>
#include <ni/NiRefObject.h>

class NiNode;
class NiPoint3;
class PhysicalObject;
class BaseObject;
class ItemData;
class MobileActor;
class Reference;
class Statistic;
class NiAVObject;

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
    Property m_eProperty;
    int m_iInteger;
    float m_fFloat;
    void* m_pPointer;
};

// What the property map stores per id: the value and its type.
struct PropertyEntry {
    PropertyValue m_kValue;  // +0x00
    unsigned char m_ucType;  // +0x04 (low 7 bits)
};

// What Element::UpdateSizes returns.
struct ElementSize {
    int m_iWidth;   // +0x00
    int m_iHeight;  // +0x04
};

class Element {
public:
    Element();                                      // 0x00577dc0
    ~Element();                                     // 0x00577fb0
    Element* CreateChild();
    Element* GetTopLevelParent();
    Element* Get58(UI_ID iId);                      // 0x00582de0: working name
    Element* FindChild(UI_ID id);
    Element* FindChild(PropertyKey kId);            // the same function, for an id read as a whole dword
    void TimingUpdate();                            // 0x00583b60
    void UpdateSceneGraph();
    void UpdateLayoutContent();
    void DestroyChildren();
    void RemoveProperty(Property eProperty);
    short GetPropertyType(Property eProperty);
    // Working names for small wrappers around GetProperty / SetProperty.
    short GetPropertyShort(int iProperty, int iUnknown);          // 0x0058b0a0
    float GetPropertyFloat(int iProperty, int iUnknown);          // 0x0063b0e0
    void SetPropertyProperty(Property eProperty, Property eValue);     // 0x0063e3c0
    void SetPropertyFloat(Property eProperty, float fValue);           // 0x005a83b0
    PropertyValue GetProperty(PropertyKey kProperty, int iType, int iUnknown1, int iUnknown2);   // 0x00581440
    // The same function, for a fixed property id (pushed sign-extended, as
    // MWSE's 4-byte Property enum).
    PropertyValue GetProperty(int iProperty, int iType, int iUnknown1, int iUnknown2);           // 0x00581440
    // And for an id passed as a Property (a short): an unsigned short id is then
    // loaded zero-extended (xor eax,eax; mov ax,id).
    PropertyValue GetProperty(Property eProperty, int iType, int iUnknown1, int iUnknown2);      // 0x00581440
    // The function itself: from which element down the property may be inherited,
    // and whether it may be. The three above are how callers pass the id.
    PropertyValue GetProperty(Property eProperty, unsigned char ucType, Element* pSource, bool bInherit);   // 0x00581440
    // The properties that are members of the element. Working name.
    bool GetMemberProperty(Property eProperty, unsigned char ucType, Element* pSource, PropertyValue* pValue);   // 0x005816c0
    void SetProperty(Property eProperty, int iValue, int iType);   // 0x00581f30
    void SetPropertyInt(Property eProperty, int iValue);       // 0x0050fc30: SetProperty(eProperty, iValue, 1)
    void SetProperty(Property eProperty, PropertyValue kValue, int iType);   // 0x00581f30 (MWSE's signature)
    // Changes places with the sibling before it. Working name.
    void SwapWithPrevious(int iUnknown);            // 0x00583420
    // Takes the place of pOther, which gets this one. Working name.
    void SwapPlaces(Element* pOther);               // 0x00583340
    void PerformLayout(bool bUpdateTimestamp);      // 0x00583b70
    // Hides the element (flagging the change) unless bVisible is true; it
    // never shows one.
    // The element's text; with text_inherit set, the first text found going
    // up to its menu (or the main root's).
    const char* GetText();                          // 0x00580bb0
    std::string GetTextString();                    // 0x00580c50: working name; GetText as a string object
    // The same for the file name, with UI_PROPERTY_FILENAME_INHERIT. Working name.
    const char* GetFilename();                      // 0x00580fc0
    std::string GetFilenameString();                // 0x00581060: working name; GetFilename as a string object
    void SetUnknown15C(void* pUnknown);              // 0x00580B90: stores it at +0x15C
    void SetText(const char* pcText);               // 0x0058ad30
    void SetEventHandler(int iEvent, void* pfnHandler);   // 0x005b03e0: working name; SetProperty with the callback type
    void SetIcon(const char* pcPath);               // 0x0058ae20
    void SetVisibleUnlessTrue(bool bVisible);       // 0x0057f270
    void RestoreVisibility();                       // 0x0057f290: back to the last update's
    void SetVisible(bool bVisible);                 // 0x0057f2a0
    // Sets m_bFlagContentChanged on every element in the tree whose content
    // type is idProperty (and every element for the property 0x80B4). Working name.
    void SetContentChangedForType(bool bChanged, Property idProperty);   // 0x0057f3f0
    // Colour from 0-255 components, and an alpha kept unless negative. Working name.
    // Culls the scene node of every element that is not stuck at its limits
    // (not for one whose parent is below both maximums), going down the tree.
    // Working name.
    void SetSceneNodeCulled(bool bShown);                               // 0x0057f380
    // Updates the scene node when the element is shown and the node is not
    // culled; always when its parent is a root, otherwise only if bUpdate.
    // Working name.
    void UpdateSceneNodeIfShown(bool bUpdate);                          // 0x00587160
    void UpdateSceneColour();                                                // 0x00583950
    // Recomputes the absolute position from the parent's, flagging a change,
    // then does the same for the children. Working name.
    void UpdateAbsolutePosition();                                      // 0x00586b00
    // Working names: recomputes the clip rectangle from the parent's limits, and does so down the tree
    // for visible elements whose position, size or visibility changed (or whose parent's did).
    void UpdateClipRect();                                              // 0x00586c80
    void UpdateClipRectTree();                                          // 0x00586c00
    void SetColour(int iRed, int iGreen, int iBlue, float fAlpha);       // 0x0057f490
    void SetColourFloat(float fRed, float fGreen, float fBlue, float fAlpha);   // 0x0057f440: working name; 0-1 components
    // The colour of a palette property. Working name.
    void SetPaletteColour(UI_ID idProperty);                             // 0x0057f5b0
    // Show or hide the element, with bFireEvent first sending it the show or
    // hide event; its menu is laid out unless already waiting for an update.
    void ShowWithEvent(bool bFireEvent);            // 0x00582f20 (MWSE setMenuVisibleWithEvent)
    void HideWithEvent(bool bFireEvent);            // 0x00582fb0
    int GetIntegerProperty(int iProperty, int iUnknown1);   // 0x005f2880: working name
    void* GetPointerProperty(int iProperty, int iUnknown1); // 0x005d5450: working name
    void SetFlag57F2(int iFlag);                    // 0x0057f2a0: placeholder name
    bool CheckMouseEventInElement(int iX, int iY);  // 0x00587730
    void UpdateScreenPosition();                   // 0x00587050: working name; updates the position
    void UpdateElementSceneNode();                 // 0x005871b0: working name; updates the scene node
    Element* FindLinkAt(int iUnknown1, int iUnknown2);   // 0x00587e20
    Element* FindPartRootOrComponent(UI_ID id);                // 0x00582b80
    Element* FindChildByTag58(UI_ID id);           // 0x00582c10: working name
    Element* FindChildAfter(UI_ID id, Element** ppSkipUntil);   // 0x00582e60: working name
    Element* FindChildAfterTag58(UI_ID id, Element** ppSkipUntil);   // 0x00582cd0: working name
    // Adds a child, or takes this element with bReplace, and has pfnInitialize make it a
    // part (see ui_parts.h).
    Element* CreateWidget(UI_ID id, void (__cdecl *pfnInitialize)(Element*), bool bReplace);   // 0x00588140
    // One for each kind of content. Working names.
    bool UpdateModelContent();                       // 0x0057b880
    // pText, if given, is the text already drawn. False without a node for it.
    bool UpdateTextContent(NiAVObject* pText);       // 0x0057c3e0
    bool UpdateRectContent();                        // 0x0057d170
    bool UpdateImageContent();                       // 0x0057dca0: false without a texture
    bool LoadTexture();                              // 0x0057ed20: working name; of the file name
    void ReattachChildNodes(Element* pElement);      // 0x005837e0
    void SetMenuID(UI_ID id);                      // 0x00589680: working name; makes this a menu with the given id
    void ReattachToParent(Element* pParent);
    void ReleaseContents(int iUnknown);                // 0x005784d0
    void Reinitialize();                            // 0x005780f0
    // The type of a property (2 is float). Working name.
    short GetPropertyType(int iProperty);           // 0x00582ad0
    Element* CreateBlock(UI_ID id, bool bReplace);   // 0x00588980: MWSE createBlock
    Element* CreateNif(UI_ID id, const char* pcPath, bool bReplace);   // 0x00588830
    Element* CreateImage(UI_ID id, const char* pcPath, bool bReplace);   // 0x00588630: MWSE createImage
    Element* CreateRect(UI_ID id, bool bReplace, bool bRandomColour);   // 0x00588340: MWSE createRect
    Element* CreateLabel(UI_ID id, const char* pcText, bool bBlack, bool bReplace);   // 0x00588be0: MWSE createLabel
    int GetMaxWidth();                              // 0x0058a750: working name; follows the parent chain
    int GetMaxHeight();                             // 0x0058a780: working name
    void RequestRelayout();                         // 0x00583060: working name
    int GetResolvedWidth();                         // 0x0041d1b0: working name; absolute value
    int GetResolvedHeight();                        // 0x0041d1e0: working name; absolute value
    int GetMinWidth();                              // 0x0058a2c0: working name
    int GetMinHeight();                             // 0x0058a2f0: working name
    int GetInheritedWidth();                        // 0x0058a7b0: working name
    int GetInheritedHeight();                       // 0x0058a7e0: working name
    void SetPositionX(int iValue);                  // 0x0058a010: working name
    void MoveTowardsFront(int iUnused);             // 0x00583420: working name; swaps with the previous sibling
    void SetPositionY(int iValue);                  // 0x0058a040: working name
    void SetChildOffsetX(int iValue);               // 0x005812f0: working name
    void SetChildOffsetY(int iValue);               // 0x00581390: working name
    void SetColourFields(float fRed, float fGreen, float fBlue, float fAlpha) {   // working name; inline
        m_fRed = fRed;
        m_fGreen = fGreen;
        m_fBlue = fBlue;
        m_fAlpha = fAlpha;
        m_bFlagColourChanged = true;
    }
    bool DispatchInputEvent(UI_ID id, int iData0, int iData1, Element* pSource);   // 0x00583460: MWSE ui_dispatchInputEvent
    void MovePositionX(int iX) {                    // working name; inline
        if (m_iPositionX != iX) {
            m_bFlagPosChanged = true;
            m_iCachedOffsetX += iX - m_iPositionX;
            m_iPositionX = iX;
        }
    }
    void MovePositionY(int iY) {                    // working name; inline
        if (m_iPositionY != iY) {
            m_bFlagPosChanged = true;
            m_iCachedOffsetY += iY - m_iPositionY;
            m_iPositionY = iY;
        }
    }
    void SetPosition(int iX, int iY) {              // working name; inline
        if (m_iPositionX != iX) {
            m_bFlagPosChanged = true;
            m_iCachedOffsetX += iX - m_iPositionX;
            m_iPositionX = iX;
        }
        if (m_iPositionY != iY) {
            m_bFlagPosChanged = true;
            m_iCachedOffsetY += iY - m_iPositionY;
            m_iPositionY = iY;
        }
    }
    void SetMenuAlpha(float fAlpha) {              // working name; inline
        m_fAlpha = fAlpha;
        m_bFlagColourChanged = true;
    }
    void SetAutoWidth(bool bAuto);                        // 0x005813c0
    void SetAutoHeight(bool bAuto);                       // 0x00581400
    void SetWidth(int iWidth);                      // 0x00581130: working name
    void SetHeight(int iHeight);                    // 0x00581210: working name
    static Element* AllocateChild();               // 0x0057b390: working name; allocates and constructs an element
    // Adds a child before the given position, or at the end if that is null, and
    // returns its position.
    Element** AttachChild(Element* pChild, Element** ppBefore);   // 0x0057b740
    // Takes the nodes of this element's children out of pNode. Working name.
    void DetachChildNodes(NiNode* pNode);           // 0x0057b620
    // Applies changes of visibility, colour and content to the scene nodes, down
    // the tree. Working name.
    void UpdateNodes();                             // 0x00586a00
    // The steps of PerformLayout. Working names.
    ElementSize UpdateSizes();                      // 0x00583e60: returns the size it came to
    void PlaceChildren();                           // 0x00584850
    void AlignChildren();                           // 0x00586460
    void AlignMenu();                               // 0x00586720
    // The setters behind SetText and SetIcon. Working names.
    void SetTextString(std::string strText);        // 0x00580d20
    void SetFilename(std::string strPath);          // 0x0058af10
    // Has the children without a text of their own show the new one. Working name.
    void UpdateInheritedText(std::string strText);  // 0x00580ea0
    short RemoveChild(Element* pChild);             // 0x0057b4a0 (working name): 0x8002/0x8003 on failure
    void CallPostSetHandler(UI_ID idEvent, int iA, unsigned char ucType);   // 0x00582980: working name; calls the pointer in UI_PROPERTY_POST_PROCESS_SET
    // Asks the handler in UI_PROPERTY_PRE_PROCESS_SET whether a property may change;
    // it may rewrite the type. Working name.
    bool CallPreSetHandler(UI_ID id, int iValue, unsigned char* pucType);   // 0x00582010
    // Stores a property value without the handlers. Working name.
    void SetPropertyRaw(UI_ID id, int iValue, unsigned char ucType);   // 0x005829c0
    void ReaddToParent();                          // 0x00583400: working name; takes itself out of its parent and adds itself back
    // Moves to before itBefore among the parent's children, or to the top when
    // it is null. Returns its new place.
    std::vector<Element*>::iterator MoveToParent(Element* pParent, std::vector<Element*>::iterator itBefore);   // 0x00583300: working name

    char m_cTag;                                    // +0x000: 'X' alive, 'x' destroyed
    char m_pad001[3];
    char m_aName[0x10];                             // +0x004 (MWSE: a String)
    UI_ID m_id;                                     // +0x014
    char m_pad016[2];
    std::vector<Element*> m_vChildren;              // +0x018
    Element* m_pParent;                             // +0x028
    std::map<Property, PropertyEntry> m_mapProperties;   // +0x02C
    Element* m_pLastChild;                          // +0x03C: the child added last (working name)
    char m_pad040[0x70 - 0x40];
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
    bool m_bHitTestNodeBox;                         // +0x080: the mouse has to be in the box of the scene node (working name)
    char m_pad081[2];
    bool m_bUnknown083;                             // +0x083: set around the layout of a dragged window
    char m_pad084[0x88 - 0x84];
    NiAVObject* m_pSceneNode;                       // +0x088 (an NiPointer)
    void* m_pExtraData;                             // +0x08C
    char m_pad090[4];
    int m_iCachedOffsetX;                           // +0x094: moves with m_iPositionX
    int m_iCachedOffsetY;                           // +0x098: moves with m_iPositionY
    int m_iNodeMinX;                                // +0x09C: the box of the scene node, relative to the element
    int m_iNodeMaxX;                                // +0x0A0
    int m_iNodeMinY;                                // +0x0A4
    int m_iNodeMaxY;                                // +0x0A8
    int m_iNodeOffsetX;                             // +0x0AC: its middle (working names)
    int m_iNodeOffsetY;                             // +0x0B0
    int m_iBorderAllSides;                          // +0x0B4: MWSE's names for these ten
    int m_iBorderLeft;                              // +0x0B8
    int m_iBorderRight;                             // +0x0BC
    int m_iBorderBottom;                            // +0x0C0
    int m_iBorderTop;                               // +0x0C4
    int m_iPaddingAllSides;                         // +0x0C8
    int m_iPaddingLeft;                             // +0x0CC
    int m_iPaddingRight;                            // +0x0D0
    int m_iPaddingBottom;                           // +0x0D4
    int m_iPaddingTop;                              // +0x0D8
    int m_iPositionX;                               // +0x0DC: relative to the parent (working name)
    int m_iPositionY;                               // +0x0E0
    int m_iAbsoluteX;                               // +0x0E4: parent's plus this (working name)
    int m_iAbsoluteY;                               // +0x0E8
    int m_iWidth;                                   // +0x0EC
    int m_iHeight;                                  // +0x0F0
    int m_iChildOffsetX;                            // +0x0F4
    int m_iChildOffsetY;                            // +0x0F8
    // UI_PROPERTY_INHERIT in one of these six means "ask the parent".
    int m_iMinWidth;                                // +0x0FC: MWSE's names from here to +0x134
    int m_iMinHeight;                               // +0x100
    int m_iMaxWidth;                                // +0x104: negative for no limit
    int m_iMaxHeight;                               // +0x108
    int m_iInheritedWidth;                          // +0x10C
    int m_iInheritedHeight;                         // +0x110
    bool m_bFlagAutoWidth;                          // +0x114
    bool m_bFlagAutoHeight;                         // +0x115
    char m_pad116[2];
    float m_fWidthProportional;                     // +0x118: a share of the parent's width
    float m_fHeightProportional;                    // +0x11C
    float m_fAbsolutePositionAlignX;                // +0x120
    float m_fAbsolutePositionAlignY;                // +0x124
    int m_iClipMinX;                                // +0x128: the clipping rectangle
    int m_iClipMaxX;                                // +0x12C
    int m_iClipMinY;                                // +0x130
    int m_iClipMaxY;                                // +0x134
    char m_pad138[0x144 - 0x138];
    float m_fImageScaleX;                           // +0x144: MWSE imageScaleX
    float m_fImageScaleY;                           // +0x148
    float m_fRed;                                   // +0x14C: colour, 0-1
    float m_fGreen;                                 // +0x150
    float m_fBlue;                                  // +0x154
    float m_fAlpha;                                 // +0x158
    void* m_pUnknown15C;                            // +0x15C
    int m_iContentType;                             // +0x160 (a Property)
    std::string m_strRawText;                       // +0x164 (MWSE rawText)
    std::string m_strFilename;                      // +0x174: of the image or model (working name)
};
MW_ASSERT_OFFSET(Element, m_id, 0x14);
MW_ASSERT_OFFSET(Element, m_vChildren, 0x18);
MW_ASSERT_OFFSET(Element, m_pParent, 0x28);
MW_ASSERT_OFFSET(Element, m_iMaxWidth, 0x104);
MW_ASSERT_OFFSET(Element, m_mapProperties, 0x2C);
MW_ASSERT_OFFSET(Element, m_iUpdateReqTimestamp, 0x70);
MW_ASSERT_OFFSET(Element, m_bVisible, 0x75);
MW_ASSERT_OFFSET(Element, m_bFlagConsumeMouseEvents, 0x7F);
MW_ASSERT_OFFSET(Element, m_pSceneNode, 0x88);
MW_ASSERT_OFFSET(Element, m_iChildOffsetX, 0xF4);
MW_ASSERT_OFFSET(Element, m_bFlagAutoWidth, 0x114);
MW_ASSERT_OFFSET(Element, m_strRawText, 0x164);
MW_ASSERT_SIZE(Element, 0x184);
MW_ASSERT_OFFSET(Element, m_iContentType, 0x160);
MW_ASSERT_OFFSET(Element, m_pUnknown15C, 0x15C);

class MenuController;

// Something that happened to an element: one of these at a time waits, or two when the
// pointer leaves one element and enters another. Working names.
enum MenuInputEventType {
    MENU_INPUT_NONE = 0,
    MENU_INPUT_MOUSE_UP = 1,
    MENU_INPUT_MOUSE_DOWN = 2,
    MENU_INPUT_MOUSE_HELD = 5,
    MENU_INPUT_POINTER_ENTER = 6,
    MENU_INPUT_POINTER_LEAVE = 7,
    MENU_INPUT_WHEEL_UP = 14,
    MENU_INPUT_WHEEL_DOWN = 15,
    MENU_INPUT_KEY = 16,
    MENU_INPUT_KEY_ENTER = 17
};

// What a text input gets for the keys that are not characters. Working names.
enum TextKey {
    TEXT_KEY_BACKSPACE = 0x80000000,
    TEXT_KEY_LEFT = 0x80000001,
    TEXT_KEY_RIGHT = 0x80000002,
    TEXT_KEY_UP = 0x80000003,
    TEXT_KEY_DOWN = 0x80000004,
    TEXT_KEY_HOME = 0x80000005,
    TEXT_KEY_END = 0x80000006,
    TEXT_KEY_DELETE = 0x80000007,
    TEXT_KEY_ENTER = 0x80000008
};

// Bits of MenuInputController::m_iModifierKeys.
enum ModifierKey {
    MODIFIER_ALT = 1,
    MODIFIER_CONTROL = 2,
    MODIFIER_SHIFT = 4
};

struct MenuInputEvent {
    int m_iType;                            // +0x00: MenuInputEventType
    int m_iData0;                           // +0x04: the mouse's x, or the key
    int m_iData1;                           // +0x08: the mouse's y
    Element* m_pSource;                     // +0x0C
};

// A function that is called for an element every frame (with UI_PROPERTY_STILL_IDLE)
// until it is removed again. Working names.
struct FrameCall {
    enum { STATE_NEW = 1, STATE_REMOVED = 4 };
    Element* m_pElement;                    // +0x00
    bool (__cdecl *m_pfnHandler)(Element* pSource, int iEvent, int iData0, int iData1, Element* pWidget);   // +0x04: a UIEventCallback
    // +0x08: new ones wait for the next frame, and those removed while the calls are
    // made are erased after them. Once called it is the low byte of the element's id.
    char m_cState;
};

class MenuInputController : public NiPick {
public:
    MenuInputController(MenuController* pController);   // 0x0058e040
    ~MenuInputController();                               // 0x0058e0b0
    // Once a frame: the input, the frame calls and the updates of the menus. Working name.
    void Update(bool bSkipFrameCalls);      // 0x0058e190
    // Sends the waiting events to their elements. Working name.
    void ProcessEvents();                   // 0x0058f060
    // The element under the mouse, by its place on the screen. Working name.
    Element* FindElementUnderCursor();
    // What the pointer is on in the world, while it is on no menu. Working name.
    void UpdateWorldPointer();              // 0x0058f810
    void AddFrameCall(FrameCall kCall);     // 0x0058e560: working name
    // Erases the removed calls and lets the new ones take part from now on. Expanded in Update.
    void SettleFrameCalls();
    // False if there is no such call. Working name.
    bool RemoveFrameCall(FrameCall kCall);  // 0x0058e7d0
    Element* FindTopElementAt(Element* pParent, int iX, int iY);   // 0x0058ede0: working name
    // Where a ray first hits the world, and the reference hit. False when it
    // hits nothing to put an object down on. Working name.
    bool FindDropPoint(PhysicalObject* pObject, const NiPoint3* pOrigin, const NiPoint3* pDirection, float fMaxDistance,
                       NiPoint3* pPoint, Reference** ppReference);   // 0x00590560
    // Sends the events of the mouse's position and buttons to the elements under
    // it; bForce does so even if it has not moved. Working name.
    void UpdateMouse(bool bForce);          // 0x0058e9e0
    void DisplayObjectTooltip(void* pFirst, void* pSecond, int iThird);   // 0x00590d90
    void Reset();                           // 0x0058e0f0: working name
    // Forgets pElement wherever it is the source of a mouse event or has the text input. MWSE name.
    void InvalidateElementReferences(Element* pElement);   // 0x0058ee90
    void FlushBufferedTextEvents();         // 0x0058e9c0
    // Turns a key read from the input controller into a pending text event
    // for the focused text input, with key repeat while the input repeats.
    bool KeyboardInput();                   // 0x0058e8a0 (MWSE keyboardInput)
    // The character or control code for a key press. Working name.
    int TranslateKey(int iPressed, unsigned long dwKey);   // 0x0058f570
    // Replaces both waiting events with this one. Working name.
    void SetPendingEvent(int iType, int iData0, int iData1, Element* pSource);   // 0x0058ee60

    MenuController* m_pMenuController;      // +0x38
    Element* m_pPointerMoveEventSource;     // +0x3C
    Element* m_pPointerMovePreviousEventSource;   // +0x40
    Element* m_pButtonPressEventSource;     // +0x44
    Element* m_pButtonPressPreviousEventSource;   // +0x48
    Element* m_pMouseDownSource;            // +0x4C: working name
    int m_iLastMouseX;                      // +0x50
    int m_iLastMouseY;                      // +0x54
    bool m_bFlagUpdateOnMouseReleased;      // +0x58
    bool m_bIsMouseButtonHeldDown;          // +0x59
    bool m_bTransitionToMenuMode;           // +0x5A
    char m_pad5B;
    int m_iRepeatKeyCode;                   // +0x5C
    float m_fRepeatKeyTimer;                // +0x60
    MenuInputEvent m_akEvents[2];           // +0x64: those waiting for ProcessEvents
    bool m_bShiftKeyDown;                   // +0x84
    char m_pad85[3];
    Element* m_pTextInputFocus;             // +0x88
    std::vector<FrameCall> m_vFrameCalls;   // +0x8C
    int m_iModifierKeys;                    // +0x9C: the ones held, MODIFIER_*
    bool m_bChargenNameDone;                // +0xA0: MWSE's names for these
    bool m_bUnknownA1;                      // +0xA1
    bool m_bChargenClassDone;               // +0xA2
    bool m_bChargenRaceSexDone;             // +0xA3
    bool m_bChargenBirthsignDone;           // +0xA4
    char m_padA5[3];
    Reference* m_pTooltipReference;         // +0xA8: the one under the pointer in the world
};
MW_ASSERT_OFFSET(MenuInputController, m_iModifierKeys, 0x9C);
MW_ASSERT_OFFSET(MenuInputController, m_pMenuController, 0x38);
MW_ASSERT_OFFSET(MenuInputController, m_iRepeatKeyCode, 0x5C);
MW_ASSERT_OFFSET(MenuInputController, m_pTextInputFocus, 0x88);
MW_ASSERT_OFFSET(MenuInputController, m_pTooltipReference, 0xA8);

// A UI colour as 0-255 components (MWSE FontColor).
struct FontColor {
    int m_iR;                               // +0x00
    int m_iG;                               // +0x04
    int m_iB;                               // +0x08
};

// The MenuController's colours, by index (MWSE FontColorId).
enum FontColorID {
    FONT_COLOR_NORMAL = 0,
    FONT_COLOR_NORMAL_OVER = 1,
    FONT_COLOR_NORMAL_PRESSED = 2,
    FONT_COLOR_ACTIVE = 3,
    FONT_COLOR_ACTIVE_OVER = 4,
    FONT_COLOR_ACTIVE_PRESSED = 5,
    FONT_COLOR_DISABLED = 6,
    FONT_COLOR_DISABLED_OVER = 7,
    FONT_COLOR_DISABLED_PRESSED = 8,
    FONT_COLOR_LINK = 9,
    FONT_COLOR_LINK_OVER = 10,
    FONT_COLOR_LINK_PRESSED = 11,
    FONT_COLOR_JOURNAL = 12,
    FONT_COLOR_JOURNAL_OVER = 13,
    FONT_COLOR_JOURNAL_PRESSED = 14,
    FONT_COLOR_JOURNAL_TOPIC = 15,
    FONT_COLOR_JOURNAL_TOPIC_OVER = 16,
    FONT_COLOR_JOURNAL_TOPIC_PRESSED = 17,
    FONT_COLOR_JOURNAL_FINISHED_QUEST_TOPIC = 18,
    FONT_COLOR_JOURNAL_FINISHED_QUEST_TOPIC_OVER = 19,
    FONT_COLOR_JOURNAL_FINISHED_QUEST_TOPIC_PRESSED = 20,
    FONT_COLOR_ANSWER = 21,
    FONT_COLOR_ANSWER_OVER = 22,
    FONT_COLOR_ANSWER_PRESSED = 23,
    FONT_COLOR_HEADER = 24,
    FONT_COLOR_NOTIFY = 25,
    FONT_COLOR_BIG_NORMAL = 26,
    FONT_COLOR_BIG_NORMAL_OVER = 27,
    FONT_COLOR_BIG_NORMAL_PRESSED = 28,
    FONT_COLOR_BIG_LINK = 29,
    FONT_COLOR_BIG_LINK_OVER = 30,
    FONT_COLOR_BIG_LINK_PRESSED = 31,
    FONT_COLOR_BIG_ANSWER = 32,
    FONT_COLOR_BIG_ANSWER_OVER = 33,
    FONT_COLOR_BIG_ANSWER_PRESSED = 34,
    FONT_COLOR_BIG_HEADER = 35,
    FONT_COLOR_BIG_NOTIFY = 36,
    FONT_COLOR_BACKGROUND = 37,
    FONT_COLOR_FOCUS = 38,
    FONT_COLOR_NPC_HEALTH = 39,
    FONT_COLOR_HEALTH = 40,
    FONT_COLOR_MAGIC = 41,
    FONT_COLOR_FATIGUE = 42,
    FONT_COLOR_MISC = 43,
    FONT_COLOR_WEAPON_FILL = 44,
    FONT_COLOR_MAGIC_FILL = 45,
    FONT_COLOR_POSITIVE = 46,
    FONT_COLOR_NEGATIVE = 47,
    FONT_COLOR_COUNT = 48,
    FONT_COLOR_NUM = 49                     // the number of colours (FONT_COLOR_COUNT is a colour)
};

// Events are properties too (MWSE names).
const int UI_EVENT_UPDATE = UI_PROPERTY_UPDATE;
const int UI_EVENT_DESTROY = UI_PROPERTY_DESTROY;
const int UI_PROPERTY_TYPE_PROPERTY = 0x10; // MWSE PropertyType::Property

class Element;
// An event handler stored in an event property (MWSE EventCallback).
typedef bool (__cdecl *UIEventCallback)(Element* pSource, int iEvent, int iData0, int iData1, Element* pWidget);

// The text that means "none" when looking for inherited text.
extern char g_acEmptyText[];                        // 0x007c6180


// Hides the 3D cursor and every menu, and the help menu with its event.
void HideCursor();                                  // 0x005966f0

extern bool g_bCursorHidden;                        // 0x007d2218

class NiPoint3;
// The colour of a palette property, 0-1 per component; (0.5, 0.5, 0.5) for
// anything else.
NiPoint3& UI_GetPaletteColour(NiPoint3& kOut, UI_ID idProperty);   // 0x0057f610

// Bits of MenuController::m_uiGameplayFlags, which console commands switch (MWSE).
enum GameplayFlag {
    GAMEPLAY_FLAG_SHOW_COMBAT_STATS = 0x1,
    GAMEPLAY_FLAG_LIGHTING_UPDATE_DISABLED = 0x2,
    GAMEPLAY_FLAG_GOD_MODE = 0x4,
    GAMEPLAY_FLAG_AI_DISABLED = 0x8,
    GAMEPLAY_FLAG_BORDERS = 0x10,
    GAMEPLAY_FLAG_SKY_DISABLED = 0x20,
    GAMEPLAY_FLAG_WORLD_DISABLED = 0x40,
    GAMEPLAY_FLAG_WIREFRAME = 0x80,
    GAMEPLAY_FLAG_COLLISION_DISABLED = 0x100,
    GAMEPLAY_FLAG_COLLISION_BOXES = 0x200,
    GAMEPLAY_FLAG_COLLISION_GRID = 0x400,
    GAMEPLAY_FLAG_DEBUG_TEXT = 0x800,
    GAMEPLAY_FLAG_TEXTURE_STRING = 0x1000,
    GAMEPLAY_FLAG_GRID = 0x2000,
    GAMEPLAY_FLAG_MENUS_DISABLED = 0x4000,
    GAMEPLAY_FLAG_SCRIPT_OUTPUT = 0x8000,
    GAMEPLAY_FLAG_MOVE_ONE_TO_ONE = 0x10000,
    GAMEPLAY_FLAG_WATER_DISABLED = 0x20000,
    GAMEPLAY_FLAG_SHOW_MAGIC_STATS = 0x40000,
    GAMEPLAY_FLAG_SHOW_DIALOGUE_STATS = 0x80000,
    GAMEPLAY_FLAG_SHOW_KILL_STATS = 0x100000,
    GAMEPLAY_FLAG_SCRIPTS_DISABLED = 0x400000,
    GAMEPLAY_FLAG_SHOW_PATH_GRID = 0x800000,
    GAMEPLAY_FLAG_FULL_HELP = 0x1000000,
    GAMEPLAY_FLAG_FOG_OF_WAR_DISABLED = 0x2000000
};

class ElementLists;
class ScriptCompiler;

class MenuController {
public:
    MenuController();                               // 0x00593ac0
    void Initialize();                              // 0x00593b90: working name
    // Working names for these three.
    void UpdateViewSize();                          // 0x00596c50: after a change of resolution
    NiPointer<NiNode> GetMainNode();                // 0x00412820 (folded)
    NiPointer<NiNode> GetHelpNode();                // 0x00439790 (folded)
    void PlayMenuClick();                           // 0x005984c0
    void LeaveLoadingMenuMode();                    // closes the loading screen's menu mode
    // 1 when the menu is enabled, or the character generation state is below 0. Working names.
    int IsInventoryMenuUsable();                  // 0x00596810
    int IsStatsMenuUsable();                      // 0x00596840
    int IsMagicMenuUsable();                      // 0x00596870
    int IsMapMenuUsable();                        // 0x005968a0
    void SetInventoryMenuEnabled(bool bEnabled);   // 0x005968d0
    // Whether the HUD is to be shown. Working name.
    bool IsHudVisible();                    // 0x00596840
    void HideAllMenus();                    // 0x005966f0: HideCursor, called on the controller
    void SetStatsMenuEnabled(bool bEnabled);       // 0x005969b0
    unsigned int GetGameplayFlags() { return m_uiGameplayFlags; }   // GAMEPLAY_FLAG_*
    void RunMenuTest(const char* pcNumber);        // 0x0064dbb0: the console's MenuTest; working name
    void SetMagicMenuEnabled(bool bEnabled);       // 0x00596a90
    void SetMapMenuEnabled(bool bEnabled);         // 0x00596b70

    Element* m_pMainRoot;                   // +0x00
    Element* m_pHelpRoot;                   // +0x04
    NiPointer<NiNode> m_spMainNode;         // +0x08
    NiPointer<NiNode> m_spHelpNode;         // +0x0C
    MenuInputController* m_pMenuInputController;   // +0x10
    int m_iUnknown14;                       // +0x14
    ElementLists* m_pElementLists;          // +0x18
    char m_pad1C[4];
    ScriptCompiler* m_pScriptCompiler;      // +0x20
    unsigned int m_uiGameplayFlags;         // +0x24
    float m_fHelpDelay;                     // +0x28
    bool m_bFlagClearHelpMenu;              // +0x2C
    char m_pad2D[3];
    Element* m_pMenuAtFront;                // +0x30
    bool m_bInventoryMenuEnabled;           // +0x34
    bool m_bStatsMenuEnabled;               // +0x35
    bool m_bMagicMenuEnabled;               // +0x36
    bool m_bMapMenuEnabled;                 // +0x37
    bool m_bUnknown38;                      // +0x38
    bool m_bUnknown39;                      // +0x39: true at the start
    bool m_bUnknown3A;                      // +0x3A
    char m_pad3B;
    UI_ID m_idMenuModeRequest;              // +0x3C: the menu that asked for menu mode
    char m_pad3E[2];
    FontColor m_akFontColors[FONT_COLOR_NUM];   // +0x40
    void* m_pUnknown28C;                    // +0x28C
    void* m_pUnknown290;                    // +0x290
    int m_iUnknown294;                      // +0x294: 16 at the start
    int m_iUnknown298;                      // +0x298
    float m_fUnknown29C;                    // +0x29C
    bool m_bUnknown2A0;                     // +0x2A0
};
MW_ASSERT_OFFSET(MenuController, m_akFontColors, 0x40);
MW_ASSERT_SIZE(MenuController, 0x2A4);
MW_ASSERT_OFFSET(MenuController, m_pMenuInputController, 0x10);
MW_ASSERT_OFFSET(MenuController, m_uiGameplayFlags, 0x24);
MW_ASSERT_OFFSET(MenuController, m_idMenuModeRequest, 0x3C);

extern Element* g_pUIMainRoot;   // 0x007d1c28
extern Element* g_pUIHelpRoot;   // 0x007d1c74

Element* UI_FindMenu(UI_ID id);                // 0x00595370
// Opens the Set Values menu (spellmaking and enchanting) for an effect,
// with its skill or attribute. Working name.
void UI_ShowSetValuesMenu(void* pEffect, Element* pBrick, int iSkill, int iAttribute, bool bExisting);   // 0x0061a9c0
Element* UI_CreateMenu(UI_ID id);
// Matches children of a menu by name to the listed ids; the list ends with
// UI_PROPERTY_NULL. False when one of them is missing. Working name. The ids after
// idFirst are pushed sign-extended, as (short).
bool UI_RestoreSavedLayout(Element* pMenu, UI_ID idMenu, UI_ID idFirst, ...);   // 0x00587970
// The audio menu and its handlers (working names, in address order).
void UI_SetOptionsPage(int iPage);             // 0x005ff260: 0 prefs, 1 video, 2 controls, 3 audio
// Opens the yes/no message box; the answer goes to the handler set on MenuMessage.
// The buttons' texts end with 0.
void UI_ShowQuestionBox(const char* pcText, const char* pcFirst, ...);   // 0x005f1aa0
// Character generation: class choice (working names).
bool UI_ClassChoiceCloseA(Element* pSource);   // 0x005b0770
bool UI_ClassChoiceCloseB(Element* pSource);   // 0x005b07b0
bool UI_ClassChoiceCloseC(Element* pSource);   // 0x005b07f0
bool UI_ClassChoiceCloseD(Element* pSource);   // 0x005b0830
bool UI_ChooseClassSpecialA(Element* pOwner, int iEvent, int iData0, int iData1, Element* pSource);    // 0x005afba0
bool UI_ChooseClassFavorite(Element* pOwner, int iEvent, int iData0, int iData1, Element* pSource);    // 0x005afbd0
bool UI_ChooseClassSpecialB(Element* pOwner, int iEvent, int iData0, int iData1, Element* pSource);    // 0x005afc00
// The inventory select menu's property getters (working names).
void* UI_GetInventorySelectObject();           // 0x005d3d90
void* UI_GetInventorySelectExtra();            // 0x005d3de0
int UI_GetInventorySelectCount();              // 0x005d3e20
void* UI_GetInventorySelectFilterObject();     // 0x005d4390
void* UI_GetInventorySelectFilterExtra();      // 0x005d43d0
// Small handlers of the enchantment, text input, map, multiplayer and level-up menus (working names).
bool UI_EnchantmentFocusSpellName();           // 0x005c72a0
bool UI_InventorySelectFilterHasCharge();      // 0x005c6b00
bool UI_InputMenuTextEvent(Element* pOwner, int iB, int iC, int iD);   // 0x005c7f80
void UI_RefreshLevelUpMenu();                  // 0x005da820
void UI_UpdateMapAndMultiMenus(int iArg);      // 0x005eca80
// Refresh handlers of the dialog, inventory and map menus (working names).
int UI_GetDialogAnswer();                      // 0x005c0740: -1 when none
void UI_RefreshDialogMenu();                   // 0x005c0b10
void UI_ShowInventoryMenuQuietly(int iA, int iB, int iC, int iD, int iE);   // 0x005d1a80: the arguments are unused
bool UI_MapMenuToggleEvent(Element* pMenu);    // 0x005eb710
bool UI_MapMenuUpdateEvent(Element* pMenu);    // 0x005ebc50
void UI_RefreshMapMenuIfOpen();                // 0x005ec9d0
// The message menu helpers and other small handlers (working names).
Element* UI_GetMessageBrickFrame();            // 0x005f1f10
void UI_RelayoutMessageMenu();                 // 0x005f1f50
void UI_CloseMessageMenu();                    // 0x005f1f90
bool UI_CloseMapNoteEditMenu();                // 0x005f0d40
int UI_GetMainMenuIndex(UI_ID idMenu);         // 0x005f65a0: stats 0, inventory 1, magic 2, map 3, else -1
bool UI_MultiMagicIconEvent(Element* pOwner, int iEvent, int iData0, int iData1);   // 0x005f70c0
// Small helpers of the notification, multi and confirmation menus (working names).
int UI_CountNotifyMenus();                     // 0x005f9660
void UI_SetMultiSneakIcon(const char* pcText); // 0x005f53b0
void UI_SetMultiMenuIconFlag(UI_ID idIcon, int iFlag);   // 0x005f67d0
bool UI_AskConfirm5F0C00();                    // 0x005f0c00
// The barter menu's stolen-goods properties (working names).
void* UI_GetBarterStolenObject();              // 0x005a7680
void* UI_GetBarterNpcStolenFrom();             // 0x005a76d0
void UI_ClearBarterStolenObject();             // 0x005a7720
void UI_ClearBarterNpcStolenFrom();            // 0x005a7750
bool UI_ClickForwardEvent(Element* pElement, int iB, int iC, int iD, int iE);   // 0x005ba5b0
// Attributes, alchemy, barter and birth sign small handlers (working names).
void UI_OpenAttributesMenu();                  // 0x0059f640
void UI_SetAttributesMenuValues(int iAttributes, int iType);   // 0x0059f6a0
bool UI_CloseAttributesMenu(Element* pSource); // 0x0059f6f0
bool UI_FocusAlchemyPotionName();              // 0x0059eb90
void UI_SetBarterObjectRefr(int iObjectRefr);  // 0x005a42e0
bool UI_CloseBirthSignMenu(Element* pSource);  // 0x005a9110
// Checks on the inventory select filter for the alchemy menu, and the class creation pickers (working names).
bool UI_IsFilterApparatusType2();              // 0x0059a160
bool UI_IsFilterApparatusType0();              // 0x0059a190
bool UI_IsFilterApparatusType3();              // 0x0059a1c0
bool UI_IsFilterApparatusType1();              // 0x0059a1f0
bool UI_IsFilterIngredient();                  // 0x0059a220
bool UI_CreateClassSkillEvent(Element* pOwner, int iEvent, int iData0, int iData1, Element* pSource);       // 0x005baed0
bool UI_CreateClassAttributeEvent(Element* pOwner, int iEvent, int iData0, int iData1, Element* pSource);   // 0x005baf10
bool UI_CreateClassSpecialEvent(Element* pOwner, int iEvent, int iData0, int iData1, Element* pSource);     // 0x005baf40
// Fills a freshly created menu with its elements (working names; the callee of each open function).
void UI_BuildAudioMenu(Element* pMenu);   // 0x005a10d0
void UI_BuildPrefsMenu(Element* pMenu);   // 0x00600fd0
void UI_BuildControlsMenu(Element* pMenu);   // 0x005bb9f0
void UI_BuildVideoMenu(Element* pMenu);   // 0x006372a0
void UI_BuildAttributesMenu(Element* pMenu);   // 0x0059f3d0
// Class message and console menu handlers (working names).
bool UI_CloseClassMessageMenu();               // 0x005b15c0
bool UI_RefreshConsoleMenu();                  // 0x005b2390
void UI_RefreshConsoleForReference(void* pReference);   // 0x005b2eb0
bool UI_ArrangeOnClickEvent(Element* pOwner, int iEvent, int iData0, int iData1, Element* pSource);   // 0x005b7b30
// Class menus' close and picker handlers (working names).
bool UI_WrappedPickerEvent(int iA, int iB, int iC, int iD, int iE);   // 0x005a9300
bool UI_CloseChooseClassMenu(Element* pSource);   // 0x005aedb0
bool UI_CloseCreateClassMenu(Element* pSource);   // 0x005b9ef0
bool UI_ClassPickerEvent(Element* pSource, int iB, int iC, int iD, int iE);   // 0x005ba660
void UI_TraceDialogMenuClose(Element* pMenu);     // 0x005be610
// Creates the class choice menu if needed, builds it and shows it again (working name).
void UI_ShowClassChoiceMenu();                 // 0x005b0870
void UI_OpenVideoMenu();                       // 0x00637f60
// The video menu's other handlers (working names, in address order).
void UI_CloseVideoMenu();                      // 0x00637ff0
// The quantity menu and main-menu pane wrappers (working names).
bool UI_CloseQuantityMenu();                   // 0x00603790
bool UI_QuantityEvent(Element* pOwner, int iEvent, int iData0, int iData1, Element* pSource);   // 0x00603910
bool UI_CancelQuantityMenu();                  // 0x00603950
int UI_GetQuantityAmount();                    // 0x00603ac0
void UI_CloseQuestionAnswerMenu();             // 0x00605220
void UI_StatMenuPaneEvent(int iA, int iB, int iC, int iD);        // 0x005f57b0
void UI_InventoryMenuPaneEvent(int iA, int iB, int iC, int iD);   // 0x005f57f0
void UI_MagicMenuPaneEvent(int iA, int iB, int iC, int iD);       // 0x005f5830
void UI_MapMenuPaneEvent(int iA, int iB, int iC, int iD);         // 0x005f5870
// The options menu and the persuasion menu's close handlers (working names).
void UI_CloseOptionsMenu();                    // 0x005fcaf0
void UI_HideOptionsMenu();                     // 0x005feb10
bool UI_OptionsReturn();                       // 0x005fd2d0
bool UI_OptionsToLastPage();                   // 0x005fd4f0
bool UI_OptionsAskQuit();                      // 0x005fda70
void UI_ClosePersuasionMenu();                 // 0x00600180
bool UI_ClosePersuasionMenuEvent();            // 0x006001d0
bool UI_VideoToAudio();                        // 0x00638030
bool UI_VideoToControls();                     // 0x00638070
bool UI_VideoToPrefs();                        // 0x006380b0
bool UI_VideoToGame();                         // 0x006380f0
bool UI_VideoGammaSlider(Element* pSlider);    // 0x00638240: gamma is (value + 50) / 100
bool UI_VideoAskConfirm(Element* pOwner, int iEvent, int iData0, int iData1, int iSelection);   // 0x00638350
void UI_OpenGameMenu(int iUnknown);            // 0x005fc540: the options menu
// The death message's answer: load the last game or return to the menu.
// Working name.
bool UI_OnDeathMessageAnswer();                // 0x005fb5c0
bool UI_EquipInventoryItemToPlayer(BaseObject* pItem, ItemData* pItemData);   // 0x005d1190 (MWSE)
void UI_CloseSwimFillBar();                    // 0x006300b0
void ShowSkillRaisedNotification(int iSkill, int iUnknown);   // 0x00629fc0 (MWSE)
extern UI_ID g_idMenuMessage;                  // 0x007d492c
extern UI_ID g_idMenuMessage_on_result;        // 0x007d4964
extern UI_ID g_idMenuOptions;                  // 0x007d4f10
void UI_OpenAudioMenu();                       // 0x005a1a70
void UI_CloseAudioMenu();                      // 0x005a1ae0
bool UI_AudioToVideo();                         // 0x005a1b20: closes it and opens the video menu
bool UI_AudioToControls();                        // 0x005a1b60
bool UI_AudioToPrefs();                        // 0x005a1ba0
bool UI_AudioToGame();                     // 0x005a1be0
bool UI_AudioMasterSlider();                   // 0x005a1c30
bool UI_AudioVoiceSlider();                    // 0x005a1cb0
bool UI_AudioDetailSlider();                   // 0x005a2050 (the footstep volume)
bool UI_AudioMusicSlider();                    // 0x005a20e0
bool UI_Audio3DButton();                       // 0x005a2170
// The preferences menu and its handlers (working names, in address order).
void UI_OpenPrefsMenu();                       // 0x00601cd0
void UI_ClosePrefsMenu();                      // 0x00601d50
bool UI_PrefsToVideo();                         // 0x00601d90
bool UI_PrefsToAudio();                        // 0x00601dd0
bool UI_PrefsToControls();                        // 0x00601e10
bool UI_PrefsToGame();                     // 0x00601e50
bool UI_PrefsToggleQuickSaveWhenResting(Element* pButton);   // 0x00601ea0
bool UI_PrefsToggleUseBestAttack(Element* pButton);          // 0x00601f30
bool UI_PrefsToggleSubtitles(Element* pButton);              // 0x00601fc0
bool UI_PrefsToggleCursorOff(Element* pButton);              // 0x00602270
// The controls menu and its handlers (working names, in address order).
void UI_OpenControlsMenu();                    // 0x005bc3d0
void UI_CloseControlsMenu();                   // 0x005bc470
bool UI_CtrlsToVideo();                        // 0x005bc4b0
bool UI_CtrlsToAudio();                        // 0x005bc4f0
bool UI_CtrlsToPrefs();                        // 0x005bc530
bool UI_CtrlsToGame();                         // 0x005bc570
bool UI_CtrlsAskConfirm();                     // 0x005bc5c0
bool UI_CtrlsMouseSensitivitySlider(Element* pOwner, int iEvent, int iData0, int iData1, Element* pSlider);   // 0x005bc720
bool UI_CtrlsHorzSensitivitySlider(Element* pOwner, int iEvent, int iData0, int iData1, Element* pSlider);    // 0x005bc790
Element* UI_FindHelpLayerMenu(UI_ID id);
extern UI_ID g_idPartHelpMenu_lifespan;        // 0x007d7b8c
// UI_PROPERTY_FAMILY remembers which menu id hid or showed a menu.
// Hides every shown menu except the multi menu and idKeep, remembering idKeep
// in each; and the reverse (shows the menus that remember idKeep). Working names.
void __stdcall UI_HideMenusExcept(UI_ID idKeep);          // 0x00596610
void __stdcall UI_ShowMenusHiddenBy(UI_ID idKeep);       // 0x00596680
// Sets the lifespan of the help menu to 0 unless it is shown or was at the last
// update. Working name.
void UI_ExpireHelpMenu();                      // 0x00595dc0
// Shows the cursor again if it was hidden, and restores every menu's
// visibility unless the character generation state is set (as in the
// original, a missing state counts as unset). Working name.
void UI_ShowCursorAndRestoreMenus();           // 0x00596790
Element* UI_GetMenuOnTop();
bool UI_IsMenuOnTop(UI_ID id);                  // 0x005952c0
bool UI_IsElementOnTop(Element* pMenu);         // 0x00595310
bool UI_IsMenuVisible(UI_ID id);                // 0x005953b0
void UI_MoveMenuToFront(Element* pElement);
bool UI_RequestMenuModeOn(UI_ID idMenu);
bool UI_RequestMenuModeOff(UI_ID idMenu);      // 0x00595270: the id is unused
const char* UI_GetIDName(UI_ID id);            // 0x0057b220
void UpdateMenuFocus();                            // 0x005958e0: working name; updates the menu focus
void UI_SaveMenuPosition(Element* pMenu, int iUnknown);   // 0x00596fa0
// Saves the position of the menu when there is one (UI_PROPERTY_NULL). Working names.
void UI_SaveMenuPositionIfAny(Element* pMenu);   // 0x005b2370
void UI_UpdateInventoryTiles();                // 0x005cc910
void UI_UpdateContainerContents(int iUnknown);   // 0x005e3070
void UI_ShowRestMenu(bool bResting);             // 0x00610170 (MWSE ShowRestMenu)
void UI_OpenNameMenu();                          // 0x005f8490
void UI_RefreshRaceSexMenu();                    // 0x0060bcb0
// Working names. The part of a menu that holds its contents, by kind of menu,
// and the frame around a scroll pane.
Element* UI_GetDragMenuMain(Element* pElement);      // 0x0063cc30
Element* UI_GetNonDragMenuMain(Element* pElement);   // 0x00642850
Element* UI_GetScrollPaneFrame(Element* pElement);   // 0x00649cc0
void UI_BringMenuToFront(Element* pElement);         // 0x00595350
void UI_OpenBirthSignMenu();                     // 0x005aaa20
// The message for gold gained or lost. Working name.
void UI_ShowItemRemovedMessage(BaseObject* pItem, class ItemData* pItemData, int iCount);   // 0x005d2150
extern BaseObject* g_pGoldItem;                 // 0x00791c60: working name
void UI_UpdateStatsPane();                     // 0x006266d0
void UI_UpdateFillBar(UI_ID id, float fCurrent, float fMax);   // 0x006262d0
void UI_UpdatePlayerAttribute(float fValue, int iAttribute);        // 0x00626410
void UI_FlagSkillUpdated(int iUnknown);                              // 0x00627320
void UI_UpdateEncumbrance();                    // 0x005cd1b0
// Runs the inventory menu's update and titles it with the readied weapon
// (or Hand-to-hand).
void UI_UpdateInventoryWindowTitle();           // 0x005ce080
// The contents menu of a container or an actor. Working name (MWSE:
// showContentsMenu).
void UI_ShowContentsMenu(class PhysicalObject* pObject, class Reference* pReference, class MobileActor* pMobile, int iPickpocket);   // 0x005b4220
bool MenuInventory_OnUpdate(Element* pOwner, int iEvent, int iData0, int iData1, Element* pSource);   // 0x005cadd0
extern UI_ID g_idMenuInventory;                 // 0x007d3988
extern UI_ID g_idMenuStat;                      // 0x007d6b9c
extern UI_ID g_idMenuMagic;                     // 0x007d431e
extern UI_ID g_idMenuMap;                       // 0x007d45f2
extern UI_ID g_idMenuMulti;                     // 0x007d4ab0
// The magic menu's selected-item property. Working name.
extern UI_ID g_idMagicSelectedProperty;         // 0x007d4448
void UI_SetHudMagicText(const char* pcIcon, const char* pcName, int iUnknown);   // 0x005f4e70: working name
void UI_UpdateCurrentMagicFillBar(int iCurrent, int iMax, float f1, float f2, float f3);   // 0x005f5500
// A game colour's channels. Working names.
float UI_GetColorRed(int iColor);               // 0x0057f4f0
float UI_GetColorGreen(int iColor);             // 0x0057f530
float UI_GetColorBlue(int iColor);              // 0x0057f570
extern UI_ID g_idMenuMulti_magic;               // 0x007d4a9c: working name
extern UI_ID g_idMenuDialog_disposition;   // 0x007d3544
extern UI_ID g_idMenuAlchemy;   // 0x007d225c
extern UI_ID g_idMenuContents;   // 0x007d3098
extern UI_ID g_idMenuContents_Container;   // 0x007d3072
extern UI_ID g_idMenuBarter;               // 0x007d2704
extern UI_ID g_idMenuBarter_Container;     // 0x007d2822
extern UI_ID g_idPartFillbar_max;   // 0x007d7ad6
extern UI_ID g_idPartFillbar_current;   // 0x007d7ad8
extern UI_ID g_idPartFillbar_red;   // 0x007d7b44
extern UI_ID g_idPartFillbar_green;   // 0x007d7ad4
extern UI_ID g_idPartFillbar_blue;   // 0x007d7a6c
void UI_UpdateDialogDisposition();              // 0x005c0780
void UI_ShowAlchemyMenu();                      // 0x00599a30
void UI_BuildAlchemyMenu(Element* pMenu);       // 0x00599040: working name
bool UI_ScrollStepEvent(Element* pElement, int iEvent, int iA, int iB);   // 0x00649bb0
void UI_ShowInventoryFor(int i1, int i2, int i3, int i4, int i5);   // 0x005d1a80: working name
void UI_ArrangeContentsMenu(Element* pMenu, int i1, int i2, int i3, Element* pOther);   // 0x005b7330: working name
extern UI_ID g_idMenuLoading;         // 0x007d4238
extern UI_ID g_idMenuLoading_label;   // 0x007d4204
extern UI_ID g_idMenuLoading_fill;    // 0x007d41ea
extern UI_ID g_idMenuNotify3;         // 0x007d4d10
extern UI_ID g_idMenuMulti_button_info;   // 0x007d4a64
// Opens the loading screen's menu with a message and a fill amount.
void UI_ShowLoadingMenu(const char* pcText, float fProgress);   // 0x005ded20
void UI_SetupLoadingMenu(Element* pMenu);       // 0x005deb50: working name
extern bool g_bLoadingMenuShown;                // 0x007d4294: working name
// The journal's bookmark page lists the quests, not the topics; and it lists the
// finished quests too. Working names.
extern bool g_bJournalShowsQuests;              // 0x007d3e14
extern bool g_bJournalShowsAllQuests;           // 0x007d3e15
// Set once a saved game is picked: the save list then shows no tooltips. Working name.
extern bool g_bSaveTooltipOff;                  // 0x007d5dd4
// Advances the loading bar; redraws the screen. Working names.
bool UI_UpdateLoadingMenu(float fPercent);      // 0x004c7d90
bool UI_SetLoadingProgress(float fPercent);     // 0x005def50
extern float g_fSplashTimer;                // 0x007ca9b0: working name
extern UI_ID g_idMenuMulti_magic_layout;   // 0x007d4a74
extern UI_ID g_idMenuMulti_weapon_icon;    // 0x007d4aa8
extern UI_ID g_idMenuMulti_magic_icon;     // 0x007d4b54
// Shows the readied magic's icon on the HUD.
// The first two arguments are not read.
void UI_UpdateCurrentMagicFromEquipmentStack(void* pUnused1, void* pUnused2, struct EquipmentStack* pStack);   // 0x005f4db0
void UI_SetCurrentMagicIcon(struct EquipmentStack* pStack);   // 0x005f48a0: working name
bool UI_CurrentMagicHelpEvent(Element* pSource, int iEvent, int iData0, int iData1, Element* pWidget);   // 0x005f6ee0: working name
extern UI_ID g_idMenuStatReview;   // 0x007d6f1e
extern UI_ID g_idMenuQuick;   // 0x007d55cc
extern UI_ID g_idMenuQuick_selectedquickkey;   // 0x007d55fa
extern UI_ID g_idMenuQuick_quickobject;   // 0x007d55ec
// Stores what the quick key being edited holds and redraws its icon.
bool UI_QuickMenuSetSlot(int iType, void* pObject, void* pItemData, void* pSpell);   // 0x006084e0
bool UI_ShowStatReviewMenu();                   // 0x0062ce60
void UI_BuildStatReviewMenu(Element* pMenu);    // 0x0062af20: working name
// What a quick key holds; kept per slot. Working names.
struct QuickKeySlot {
    int m_iType;                // +0x00: 1 is a spell
    void* m_pSpell;             // +0x04
    void* m_pObject;            // +0x08
    void* m_pItemData;          // +0x0C
};
extern QuickKeySlot g_akQuickKeys[];            // 0x007d56a0: working name
void UI_QuickMenuShowSpell(Element* pIcon, void* pSpell);   // 0x00607a40: working name
void UI_QuickMenuShowItem(Element* pIcon, void* pObject, void* pData, int iUnknown);   // 0x00607830: working name
void UI_UpdateAlchemyMenu();                    // 0x0059d730: working name
extern UI_ID g_idMenuEnchantment;   // 0x007d36bc
extern UI_ID g_idMenuEnchantment_EffectsScroll;   // 0x007d35ac
extern UI_ID g_idMenuEnchantment_Effect;   // 0x007d36ba
extern UI_ID g_idMenuSpellmaking;   // 0x007d698c
Element* WidgetScrollPane_GetContentPane(Element* pScrollPane);   // 0x00649ca0
void UI_SortEnchantingMenu();                   // 0x005c36d0
void UI_SortSpellmakingMenu();                  // 0x00621eb0
extern UI_ID g_idMenuSpellmaking_EffectsScroll;   // 0x007d6990: working name
extern UI_ID g_idMenuSpellmaking_Effect;          // 0x007d698e: working name
extern int g_aiMagicEffectNameSettings[];       // 0x0079454c: working name, GMST per effect
void UI_DeselectMagic();                        // 0x005e4500
// Each menu's builder and first refresh. Working names.
void UI_CreateInventoryMenu();                  // 0x005caaa0
void UI_RefreshInventoryMenu();                 // 0x005ca900
void UI_CreateStatsMenu();                      // 0x00626280
void UI_RefreshStatsMenu();                     // 0x00626220
void UI_CreateMagicMenu();                      // 0x005e13a0
void UI_RefreshMagicMenu();                     // 0x005e1330
void UI_CreateMapMenu();                        // 0x005e97a0
void UI_RefreshMapMenu();                       // 0x005e95a0
void UI_UpdateMapMenu();                        // 0x005e9890
bool UI_UpdateMapMarkers(Element* pMenu, int iUnknown);   // 0x005ebca0
extern UI_ID g_idMenuDialog;                    // 0x007d3442
// The dialogue menu.
extern UI_ID g_idPartHyperText_actor;           // 0x007d7c78
extern UI_ID g_idPartHyperText_dialog;          // 0x007d7c80
// Adds a line to the dialogue menu; iType is a DialogueResponseType (menu_dialog.h)
// and iAnswer the number of an answer.
void UI_CreateResponseText(Element* pMenu, const char* pcText, int iType, int iAnswer);   // 0x005c00d0
void ShowDialogueMessage(const char* pcText, int iType, int iAnswer);
// ShowDialogueMessage, first storing pDialogue in the menu's dialog property.
void ShowDialogueTopicMessage(const char* pcText, void* pDialogue, int iType, int iAnswer);   // 0x005c0050
// Opens the dialogue menu on an actor (it becomes g_pDialogueActor). Working name.
void UI_OpenDialogueMenu(MobileActor* pActor);   // 0x005be3d0
// Refreshes the topic list of the open dialogue menu. Working name.
void UI_RefreshTopicMenu();                      // 0x00636270
extern UI_ID g_idMenuTopic;                      // 0x007d75c4
// Show the answers to choose from in a Choice command's text. Working names.
void UI_AddDialogueChoices(Element* pMenu, const char* pcText);   // 0x005bff00
void UI_AddDialogueMenuChoices(const char* pcText);              // 0x005bfee0: on the dialogue menu
bool UI_WasDialogMenuVisible();                 // 0x005c0840: at its last update
extern UI_ID g_idMenuMagicSelect;               // 0x007d4570
void UI_ShowMagicSelectMenu();
void UI_CloseMagicSelectMenu();                 // 0x005e75e0
extern UI_ID g_idMenuServiceRepair;             // 0x007d6100
// Lets the dialogue menu take input again after a service menu.
void UI_ReenableMenuDialog();                   // 0x005c0b60
// Closes the repair service menu and refreshes the inventory; returns true.
bool UI_CloseRepairServiceMenu();               // 0x00615520
extern UI_ID g_idMenuStat_health_fillbar;
extern UI_ID g_idMenuStat_magic_fillbar;        // 0x007d6d44
extern UI_ID g_idMenuStat_fatigue_fillbar;
extern bool g_bMenuInventoryUpdateRequested;    // 0x007d3b65: set before the inventory menu's update event
Element* UI_ShowMessageBox(const char* pcMessage, const char* pcImage, bool bShowInDialog);   // 0x005f90c0
void UpdateEnemyHealthBar(Statistic* pHealth);     // 0x005f73d0: working name; updates the HUD's enemy health bar
void UI_ConsoleLogResult(const char* pcText, bool bUnknown);   // 0x005b2c20
void UI_ScrollPane_UpdateScrollBars(Element* pScrollPane);   // 0x00649e40
bool ReturnTrueHandler(Element* pOwner, int iEvent, int iData0, int iData1, Element* pSource);   // a folded "return true" event handler

// The inventory menu's tiles take the new item. Working name.
void UI_AddInventoryTile(class BaseObject* pObject, class ItemData* pItemData, int iCount);   // 0x005d1f00

#endif // GAME_UI_H
