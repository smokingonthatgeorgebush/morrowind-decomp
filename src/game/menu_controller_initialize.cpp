// The menu controller: the two root elements of the menus, and the colours from the ini file.
#include <windows.h>
#include <limits.h>
#include <stdio.h>
#include <string>
#include <game/empty_node.h>
#include <game/script.h>
#include <game/string_buffer.h>
#include <game/ui.h>
#include <game/ui_element_layout.h>
#include <game/world_controller.h>

class NamedNode {
public:
    void SetName(const char* pcName);                    // 0x006ea1a0 (NiObjectNET)
};

// What MenuController keeps at +0x18: lists of elements and a map. Working name.
class ElementLists {
public:
    ElementLists();                                      // 0x0058cda0

    char m_pad00[0x38];
};
MW_ASSERT_SIZE(ElementLists, 0x38);

extern UI_ID g_idNextUnnamed;                            // 0x007b2cb6: working name; counts down
extern NiPointer<NiNode> g_spUISceneRoot;                // 0x007d1bac

void UI_NameProperties();                                // 0x005788a0
UI_ID UI_LookUpID(std::string kName, int iUnknown);      // 0x0057b290

inline UI_ID UI_RegisterID(const char* pcName) {
    if (!pcName) return UI_RegisterID(" ");
    return UI_LookUpID(pcName, 0);
}

static inline UI_ID GetUnnamedID() { return g_idNextUnnamed--; }

static inline void SetElementID(Element* pElement, UI_ID id) {
    pElement->SetProperty(UI_PROPERTY_ID, IDValue(id), 0x10);
}

static inline PropertyValue TextValue(const char* pcText) {
    PropertyValue kValue;
    kValue.m_pPointer = (void*)pcText;
    return kValue;
}

static inline void SetClipMinX(Element* pElement, int iValue) {
    if (pElement->m_iClipMinX != iValue) pElement->m_bFlagVisibilityChanged = true;
    pElement->m_iClipMinX = iValue;
}

static inline void SetClipMaxX(Element* pElement, int iValue) {
    if (pElement->m_iClipMaxX != iValue) pElement->m_bFlagVisibilityChanged = true;
    pElement->m_iClipMaxX = iValue;
}

static inline void SetClipMinY(Element* pElement, int iValue) {
    if (pElement->m_iClipMinY != iValue) pElement->m_bFlagVisibilityChanged = true;
    pElement->m_iClipMinY = iValue;
}

static inline void SetClipMaxY(Element* pElement, int iValue) {
    if (pElement->m_iClipMaxY != iValue) pElement->m_bFlagVisibilityChanged = true;
    pElement->m_iClipMaxY = iValue;
}

static inline void SetSceneNode(Element* pElement, NiNode* pNode) {
    *(NiPointer<NiNode>*)&pElement->m_pSceneNode = pNode;
}

// NiPointer's assignment from another NiPointer, which ni/NiRefObject.h does not have yet.
static inline void AssignPointer(NiPointer<NiNode>& kTo, const NiPointer<NiNode>& kFrom) {
    if (kTo.m_pObject != kFrom.m_pObject) {
        if (kTo.m_pObject) kTo.m_pObject->DecRefCount();
        kTo.m_pObject = kFrom.m_pObject;
        if (kTo.m_pObject) kTo.m_pObject->IncRefCount();
    }
}

static inline Element* CreateNif(Element* pParent, const char* pcName, const char* pcPath) {
    return pParent->CreateNif(UI_RegisterID(pcName), pcPath, false);
}

// A macro, as the original has this written out for each of the 49 colours.
#define READ_FONT_COLOR(eColor, pcKey, pcDefault) \
    GetPrivateProfileStringA("FontColor", pcKey, pcDefault, pcBuffer, 0x200, ".\\Morrowind.ini"); \
    sscanf(pcBuffer, "%d,%d,%d", &m_akFontColors[eColor].m_iR, &m_akFontColors[eColor].m_iG, &m_akFontColors[eColor].m_iB)

MenuController::MenuController() {   // 0x00593ac0
    Initialize();
}

void MenuController::Initialize() {   // 0x00593b90
    UI_NameProperties();
    m_pScriptCompiler = new ScriptCompiler;
    m_uiGameplayFlags = 0;
    m_bInventoryMenuEnabled = false;
    m_bStatsMenuEnabled = false;
    m_bMagicMenuEnabled = false;
    m_bMapMenuEnabled = false;
    m_bUnknown38 = false;
    m_bUnknown39 = true;
    m_fHelpDelay = g_pWorldController->m_fHelpDelay;
    m_bFlagClearHelpMenu = false;
    m_pMenuAtFront = 0;

    m_pMainRoot = new Element;
    SetElementID(m_pMainRoot, GetUnnamedID());
    m_pMainRoot->SetProperty(UI_PROPERTY_NAME, TextValue("Interface Manager"), 8);
    SetClipMinX(m_pMainRoot, INT_MIN);
    SetClipMaxX(m_pMainRoot, INT_MAX);
    SetClipMinY(m_pMainRoot, INT_MIN);
    SetClipMaxY(m_pMainRoot, INT_MAX);
    g_pUIMainRoot = m_pMainRoot;
    m_spMainNode = new EmptyNode;
    ((NamedNode*)(NiNode*)m_spMainNode)->SetName("InterfaceManager: Main Root");
    SetSceneNode(m_pMainRoot, m_spMainNode);
    AssignPointer(g_spUISceneRoot, m_spMainNode);

    m_pHelpRoot = new Element;
    SetElementID(m_pHelpRoot, GetUnnamedID());
    m_pHelpRoot->SetProperty(UI_PROPERTY_NAME, TextValue("Interface Help Layer"), 8);
    SetClipMinX(m_pHelpRoot, INT_MIN);
    SetClipMaxX(m_pHelpRoot, INT_MAX);
    SetClipMinY(m_pHelpRoot, INT_MIN);
    SetClipMaxY(m_pHelpRoot, INT_MAX);
    g_pUIHelpRoot = m_pHelpRoot;
    m_spHelpNode = new EmptyNode;
    ((NamedNode*)(NiNode*)m_spHelpNode)->SetName("InterfaceManager: Help Root");
    SetSceneNode(m_pHelpRoot, m_spHelpNode);
    CreateNif(m_pHelpRoot, "holder", "menu_thick_border.NIF");

    m_pElementLists = new ElementLists;
    UpdateViewSize();
    m_pMenuInputController = new MenuInputController(this);
    m_pUnknown28C = 0;
    m_pUnknown290 = 0;
    m_iUnknown14 = 0;
    m_iUnknown294 = 16;
    m_iUnknown298 = 0;
    m_fUnknown29C = 1073741824.0f;
    m_bUnknown2A0 = false;

    char* pcBuffer = g_kThreadSafeStringBuffer.Get();
    READ_FONT_COLOR(FONT_COLOR_NORMAL, "color_normal", "255,255,255");
    READ_FONT_COLOR(FONT_COLOR_NORMAL_OVER, "color_normal_over", "255,255,255");
    READ_FONT_COLOR(FONT_COLOR_NORMAL_PRESSED, "color_normal_pressed", "255,255,255");
    READ_FONT_COLOR(FONT_COLOR_ACTIVE, "color_active", "255,255,255");
    READ_FONT_COLOR(FONT_COLOR_ACTIVE_OVER, "color_active_over", "255,255,255");
    READ_FONT_COLOR(FONT_COLOR_ACTIVE_PRESSED, "color_active_pressed", "255,255,255");
    READ_FONT_COLOR(FONT_COLOR_DISABLED, "color_disabled", "255,255,255");
    READ_FONT_COLOR(FONT_COLOR_DISABLED_OVER, "color_disabled_over", "255,255,255");
    READ_FONT_COLOR(FONT_COLOR_DISABLED_PRESSED, "color_disabled_pressed", "255,255,255");
    READ_FONT_COLOR(FONT_COLOR_LINK, "color_link", "255,255,255");
    READ_FONT_COLOR(FONT_COLOR_LINK_OVER, "color_link_over", "255,255,255");
    READ_FONT_COLOR(FONT_COLOR_LINK_PRESSED, "color_link_pressed", "255,255,255");
    READ_FONT_COLOR(FONT_COLOR_JOURNAL, "color_journal_link", "255,255,255");
    READ_FONT_COLOR(FONT_COLOR_JOURNAL_OVER, "color_journal_link_over", "255,255,255");
    READ_FONT_COLOR(FONT_COLOR_JOURNAL_PRESSED, "color_journal_link_pressed", "255,255,255");
    READ_FONT_COLOR(FONT_COLOR_JOURNAL_TOPIC, "color_journal_topic", "255,255,255");
    READ_FONT_COLOR(FONT_COLOR_JOURNAL_TOPIC_OVER, "color_journal_topic_over", "255,255,255");
    READ_FONT_COLOR(FONT_COLOR_JOURNAL_TOPIC_PRESSED, "color_journal_topic_pressed", "255,255,255");
    READ_FONT_COLOR(FONT_COLOR_JOURNAL_FINISHED_QUEST_TOPIC, "color_journal_finished_quest", "60,60,60");
    READ_FONT_COLOR(FONT_COLOR_JOURNAL_FINISHED_QUEST_TOPIC_OVER, "color_journal_finished_quest_over", "100,100,100");
    READ_FONT_COLOR(FONT_COLOR_JOURNAL_FINISHED_QUEST_TOPIC_PRESSED, "color_journal_finished_quest_pressed", "220,220,220");
    READ_FONT_COLOR(FONT_COLOR_ANSWER, "color_answer", "255,255,255");
    READ_FONT_COLOR(FONT_COLOR_ANSWER_OVER, "color_answer_over", "255,255,255");
    READ_FONT_COLOR(FONT_COLOR_ANSWER_PRESSED, "color_answer_pressed", "255,255,255");
    READ_FONT_COLOR(FONT_COLOR_HEADER, "color_header", "255,255,255");
    READ_FONT_COLOR(FONT_COLOR_NOTIFY, "color_notify", "255,255,255");
    READ_FONT_COLOR(FONT_COLOR_BIG_NORMAL, "color_big_normal", "255,255,255");
    READ_FONT_COLOR(FONT_COLOR_BIG_NORMAL_OVER, "color_big_normal_over", "255,255,255");
    READ_FONT_COLOR(FONT_COLOR_BIG_NORMAL_PRESSED, "color_big_normal_pressed", "255,255,255");
    READ_FONT_COLOR(FONT_COLOR_BIG_LINK, "color_big_link", "255,255,255");
    READ_FONT_COLOR(FONT_COLOR_BIG_LINK_OVER, "color_big_link_over", "255,255,255");
    READ_FONT_COLOR(FONT_COLOR_BIG_LINK_PRESSED, "color_big_link_pressed", "255,255,255");
    READ_FONT_COLOR(FONT_COLOR_BIG_ANSWER, "color_big_answer", "255,255,255");
    READ_FONT_COLOR(FONT_COLOR_BIG_ANSWER_OVER, "color_big_answer_over", "255,255,255");
    READ_FONT_COLOR(FONT_COLOR_BIG_ANSWER_PRESSED, "color_big_answer_pressed", "255,255,255");
    READ_FONT_COLOR(FONT_COLOR_BIG_HEADER, "color_big_header", "255,255,255");
    READ_FONT_COLOR(FONT_COLOR_BIG_NOTIFY, "color_big_notify", "255,255,255");
    READ_FONT_COLOR(FONT_COLOR_BACKGROUND, "color_background", "255,255,255");
    READ_FONT_COLOR(FONT_COLOR_FOCUS, "color_focus", "255,255,255");
    READ_FONT_COLOR(FONT_COLOR_NPC_HEALTH, "color_npc_health", "255,186,0");
    READ_FONT_COLOR(FONT_COLOR_HEALTH, "color_health", "255,255,255");
    READ_FONT_COLOR(FONT_COLOR_MAGIC, "color_magic", "255,255,255");
    READ_FONT_COLOR(FONT_COLOR_FATIGUE, "color_fatigue", "255,255,255");
    READ_FONT_COLOR(FONT_COLOR_MISC, "color_misc", "255,255,255");
    READ_FONT_COLOR(FONT_COLOR_WEAPON_FILL, "color_weapon_fill", "255,128,128");
    READ_FONT_COLOR(FONT_COLOR_MAGIC_FILL, "color_magic_fill", "128,128,255");
    READ_FONT_COLOR(FONT_COLOR_POSITIVE, "color_positive", "255,255,255");
    READ_FONT_COLOR(FONT_COLOR_NEGATIVE, "color_negative", "255,255,255");
    READ_FONT_COLOR(FONT_COLOR_COUNT, "color_count", "255,255,255");
}
