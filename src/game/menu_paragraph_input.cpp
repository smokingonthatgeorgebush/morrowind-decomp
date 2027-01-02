// The text box with several lines (PartParagraphInput): making it, its text,
// and typing in it.
#include <stdio.h>
#include <string>
#include <game/font.h>
#include <game/string_buffer.h>
#include <game/ui.h>
#include <game/ui_element_layout.h>
#include <game/ui_id.h>
#include <game/ui_parts.h>
#include <game/util.h>
#include <game/world_controller.h>

extern UI_ID g_idPartParagraphInput;                       // 0x007d7ee4
extern UI_ID g_idPartScrollPane_outer_frame;               // 0x007d81c0
extern UI_ID g_idPartScrollPane_pane;                      // 0x007d821c
extern UI_ID g_idPartScrollPane_vert_scrollbar;            // 0x007d81cc

void UI_ScrollSetCurrent(Element* pScroll, int iCurrent);   // 0x00649da0
void UpdateScrollPaneScrollBars(Element* pPane);            // 0x00649e40

UI_DEFINE_ID(PartParagraphInput_scroll_pane)
UI_DEFINE_ID(PartParagraphInput_text_input)
UI_DEFINE_ID(PartParagraphInput_wrapped_text_holder)
UI_DEFINE_ID(PartParagraphInput_last_width)
UI_DEFINE_ID(PartParagraphInput_last_height)
UI_DEFINE_ID(PartParagraphInput_max_length)

#define CURSOR "|"
#define NEW_LINE "\n"

#define min(a, b) (((a) < (b)) ? (a) : (b))
#define max(a, b) (((a) > (b)) ? (a) : (b))

// The keys that are not characters.
enum {
    KEY_BACKSPACE = 0x80000000,
    KEY_LEFT = 0x80000001,
    KEY_RIGHT = 0x80000002,
    KEY_UP = 0x80000003,
    KEY_DOWN = 0x80000004,
    KEY_HOME = 0x80000005,
    KEY_END = 0x80000006,
    KEY_DELETE = 0x80000007
};

inline void Element::SetText(const char* pcText) {
    SetTextString(pcText);
}

static inline int FrameLeft(const Element* pElement) {
    return pElement->m_iPaddingLeft <= 0 ? pElement->m_iPaddingAllSides : pElement->m_iPaddingLeft;
}

static inline int FrameRight(const Element* pElement) {
    return pElement->m_iPaddingRight <= 0 ? pElement->m_iPaddingAllSides : pElement->m_iPaddingRight;
}

static inline int BorderLeft(const Element* pElement) {
    return pElement->m_iBorderLeft <= 0 ? pElement->m_iBorderAllSides : pElement->m_iBorderLeft;
}

static inline int BorderRight(const Element* pElement) {
    return pElement->m_iBorderRight <= 0 ? pElement->m_iBorderAllSides : pElement->m_iBorderRight;
}

static inline int WrapText(char* pcText, Element* pInput) {
    return ((Font*)g_pWorldController->m_apFonts[0])->WrapTextInPlace(pcText, pInput->GetResolvedWidth(), false, '\n');
}

static inline void UpdateLayout(Element* pMenu) {
    pMenu->TimingUpdate();
    pMenu->PerformLayout(true);
}

std::string UI_GetIDNameString(UI_ID id);   // 0x0057b120
extern bool g_bUnknown7B2CB4;
extern bool g_bUnknown7B2CB5;
extern UI_ID g_idPartScrollBar_current;   // 0x007d8078

// The name of an element, which ui.h still has as m_aName. Working names.
class NamedElement : public Element {
public:
    std::string GetElementName();                // 0x0063ae30
    void SetElementName(std::string kName);      // 0x0063af70

    void SetID(PropertyKey kID) {
        *(int*)&m_id = kID.m_id;
        *(std::string*)m_aName = UI_GetIDNameString(kID.m_id);
    }
};

static inline PropertyValue PartValue(UI_ID id) {
    PropertyValue kValue;
    kValue.m_eProperty = id;
    return kValue;
}

static inline void SetFlag(Element* pElement, Property eProperty, Property eValue) {
    pElement->SetProperty(eProperty, IntegerValue(eValue), 0x10);
}

bool UI_ParagraphInputEnter(Element* pElement);                                          // 0x00643d40
bool UI_ParagraphInputKey(Element* pElement, int iEvent, int iKey, int iA, int iB);      // 0x00644420

void UI_CreatePartParagraphInput(Element* pElement) {   // 0x00643130
    Element* pParent = pElement->m_pParent;
    std::string kName = ((NamedElement*)pElement)->GetElementName();
    pElement->ReleaseContents(1);
    pElement->Reinitialize();
    pElement->ReattachToParent(pParent);

    bool bSavedFlag = g_bUnknown7B2CB4;
    bool bSavedPropertyMark = g_bUnknown7B2CB5;
    g_bUnknown7B2CB4 = false;
    g_bUnknown7B2CB5 = false;
    pElement->TimingUpdate();
    pElement->CreateBlock((unsigned short)g_idPartParagraphInput, true);
    g_bUnknown7B2CB5 = true;
    pElement->SetProperty(UI_PROPERTY_IS_PART, PartValue(g_idPartParagraphInput), 0x10);
    g_bUnknown7B2CB5 = false;
    if (kName != g_szEmptyString) ((NamedElement*)pElement)->SetElementName(kName);
    else ((NamedElement*)pElement)->SetID(*(PropertyKey*)&g_idPartParagraphInput);
    pElement->SetWidth(256);
    pElement->SetHeight(256);
    pElement->SetProperty(UI_PROPERTY_KEY, (int)UI_ParagraphInputKey, 0x20);
    pElement->SetProperty(UI_PROPERTY_ENTER, (int)UI_ParagraphInputEnter, 0x20);
    pElement->SetProperty((Property)(unsigned short)g_idPartParagraphInput_max_length, IntegerValue(1023), 1);

    Element* pWrapped = pElement->CreateBlock((unsigned short)g_idPartParagraphInput_wrapped_text_holder, false);
    pWrapped->SetWidth(0);
    pWrapped->SetHeight(0);
    Element* pScrollPane = pElement->CreateWidget((unsigned short)g_idPartParagraphInput_scroll_pane, UI_CreatePartHorizontalScrollPane, false);
    pScrollPane->m_fWidthProportional = 1.0f;
    pScrollPane->m_fHeightProportional = 1.0f;
    Element* pScrollBar = pScrollPane->Get58((unsigned short)g_idPartScrollPane_vert_scrollbar);
    pScrollBar->SetProperty((Property)(unsigned short)g_idPartScrollBar_current, IntegerValue(0), 1);
    Element* pFrame = pScrollPane->Get58((unsigned short)g_idPartScrollPane_outer_frame);
    Element* pPane = pScrollPane->Get58((unsigned short)g_idPartScrollPane_pane);
    pPane->SetAutoWidth(false);
    pPane->SetWidth(pFrame->GetResolvedWidth() - FrameLeft(pFrame) - FrameRight(pFrame) - pScrollBar->GetResolvedWidth() - BorderLeft(pScrollBar) - BorderRight(pScrollBar));
    Element* pInput = pScrollPane->CreateLabel((unsigned short)g_idPartParagraphInput_text_input, CURSOR, false, false);
    pInput->SetWidth(pFrame->GetResolvedWidth() - FrameLeft(pFrame) - FrameRight(pFrame) - pScrollBar->GetResolvedWidth() - BorderLeft(pScrollBar) - BorderRight(pScrollBar));
    SetFlag(pInput, UI_PROPERTY_KEY, UI_PROPERTY_INHERIT);
    SetFlag(pInput, UI_PROPERTY_ENTER, UI_PROPERTY_INHERIT);
    SetFlag(pInput, UI_PROPERTY_WRAP_TEXT, UI_PROPERTY_TRUE);
    g_bUnknown7B2CB4 = bSavedFlag;
    g_bUnknown7B2CB5 = bSavedPropertyMark;
}

// The text, without the cursor.
std::string UI_GetInputText(Element* pElement) {   // 0x006435b0: working name
    Element* pPart = pElement->FindPartRootOrComponent((unsigned short)g_idPartParagraphInput);
    Element* pInput = pPart->Get58((unsigned short)g_idPartParagraphInput_text_input);
    std::string kText = pInput->GetTextString();
    int iCursor = kText.find_first_of(CURSOR);
    if (iCursor >= 0) kText.erase(iCursor, 1);
    return kText;
}

void UI_ParagraphInputSetText(Element* pElement, std::string kText) {   // 0x00643780
    Element* pMenu = pElement->GetTopLevelParent();
    Element* pPart = pElement->FindPartRootOrComponent((unsigned short)g_idPartParagraphInput);
    Element* pWrapped = pPart->Get58((unsigned short)g_idPartParagraphInput_wrapped_text_holder);
    Element* pInput = pPart->Get58((unsigned short)g_idPartParagraphInput_text_input);
    char* pcBuffer = g_kThreadSafeStringBuffer.Get();
    int iCursor = kText.find_first_of(CURSOR);
    UpdateLayout(pMenu);

    Element* pFrame = pPart->Get58((unsigned short)g_idPartScrollPane_outer_frame);
    Element* pPane = pPart->Get58((unsigned short)g_idPartScrollPane_pane);
    Element* pScrollBar = pPart->Get58((unsigned short)g_idPartScrollPane_vert_scrollbar);
    pPane->SetWidth(pFrame->GetResolvedWidth() - FrameLeft(pFrame) - FrameRight(pFrame) - pScrollBar->GetResolvedWidth() - BorderLeft(pScrollBar) - BorderRight(pScrollBar));
    pInput->SetWidth(pFrame->GetResolvedWidth() - FrameLeft(pFrame) - FrameRight(pFrame) - pScrollBar->GetResolvedWidth() - BorderLeft(pScrollBar) - BorderRight(pScrollBar));

    if (iCursor < 0) kText += CURSOR;
    pInput->SetTextString(kText);
    UpdateLayout(pMenu);
    sprintf(pcBuffer, "%s", pInput->GetText());
    int iLines = WrapText(pcBuffer, pInput);
    pWrapped->SetText(pcBuffer);

    // The line the cursor is in.
    kText = pWrapped->GetTextString();
    int iLine = 1;
    int iBreak = kText.find(NEW_LINE);
    while (iBreak > 0) {
        if ((int)kText.find(CURSOR, iBreak) > 0) iLine++;
        iBreak = kText.find(NEW_LINE, iBreak + 1);
    }

    Element* pScrollPane = pPart->Get58((unsigned short)g_idPartParagraphInput_scroll_pane);
    pFrame = pScrollPane->Get58((unsigned short)g_idPartScrollPane_outer_frame);
    pPane = pScrollPane->Get58((unsigned short)g_idPartScrollPane_pane);
    int iHidden = pPane->GetResolvedHeight() - pFrame->GetResolvedHeight();
    UI_ScrollSetCurrent(pScrollPane, (int)((float)(iLine - 1) / max(iLines - 1, 1) * iHidden));
    UpdateScrollPaneScrollBars(pPart);
}

static inline int MaximumLength(Element* pPart) {
    PropertyKey kKey = *(PropertyKey*)&g_idPartParagraphInput_max_length;
    return pPart->GetProperty(kKey, 1, 0, 0).m_iInteger;
}

// Enter starts a new line.
bool UI_ParagraphInputEnter(Element* pElement) {   // 0x00643d40
    Element* pMenu = pElement->GetTopLevelParent();
    Element* pPart = pElement->FindPartRootOrComponent((unsigned short)g_idPartParagraphInput);
    Element* pWrapped = pPart->Get58((unsigned short)g_idPartParagraphInput_wrapped_text_holder);
    Element* pInput = pPart->Get58((unsigned short)g_idPartParagraphInput_text_input);
    std::string kText = pInput->GetTextString();
    int iCursor = kText.find_first_of(CURSOR);
    bool bChanged = false;
    char* pcBuffer = g_kThreadSafeStringBuffer.Get();

    Element* pFrame = pPart->Get58((unsigned short)g_idPartScrollPane_outer_frame);
    Element* pPane = pPart->Get58((unsigned short)g_idPartScrollPane_pane);
    Element* pScrollBar = pPart->Get58((unsigned short)g_idPartScrollPane_vert_scrollbar);
    pPane->SetWidth(pFrame->GetResolvedWidth() - FrameLeft(pFrame) - FrameRight(pFrame) - pScrollBar->GetResolvedWidth() - BorderLeft(pScrollBar) - BorderRight(pScrollBar));
    pInput->SetWidth(pFrame->GetResolvedWidth() - FrameLeft(pFrame) - FrameRight(pFrame) - pScrollBar->GetResolvedWidth() - BorderLeft(pScrollBar) - BorderRight(pScrollBar));

    if (kText.length() < MaximumLength(pPart) && iCursor == -1) {
        kText += CURSOR;
        iCursor = kText.find_first_of(CURSOR);
        bChanged = true;
    }
    if (kText.length() < MaximumLength(pPart)) {
        kText.insert(iCursor, NEW_LINE);
        bChanged = true;
    }

    if (bChanged) {
        pInput->SetTextString(kText);
        if (!pMenu->m_iUpdateReqTimestamp) {
            UpdateLayout(pMenu);
        }
        sprintf(pcBuffer, "%s", pInput->GetText());
        int iLines = WrapText(pcBuffer, pInput);
        pWrapped->SetText(pcBuffer);

        // The line the cursor is in.
        kText = pWrapped->GetTextString();
        int iLine = 1;
        int iBreak = kText.find(NEW_LINE);
        while (iBreak > 0) {
            if ((int)kText.find(CURSOR, iBreak) > 0) iLine++;
            iBreak = kText.find(NEW_LINE, iBreak + 1);
        }

        Element* pScrollPane = pPart->Get58((unsigned short)g_idPartParagraphInput_scroll_pane);
        pFrame = pScrollPane->Get58((unsigned short)g_idPartScrollPane_outer_frame);
        pPane = pScrollPane->Get58((unsigned short)g_idPartScrollPane_pane);
        int iHidden = pPane->GetResolvedHeight() - pFrame->GetResolvedHeight();
        UI_ScrollSetCurrent(pScrollPane, (int)((float)(iLine - 1) / max(iLines - 1, 1) * iHidden));
        UpdateScrollPaneScrollBars(pPart);
    }
    return true;
}

bool UI_ParagraphInputKey(Element* pElement, int iEvent, int iKey, int iA, int iB) {   // 0x00644420
    Element* pMenu = pElement->GetTopLevelParent();
    Element* pPart = pElement->FindPartRootOrComponent((unsigned short)g_idPartParagraphInput);
    Element* pWrapped = pPart->Get58((unsigned short)g_idPartParagraphInput_wrapped_text_holder);
    Element* pInput = pPart->Get58((unsigned short)g_idPartParagraphInput_text_input);
    std::string kText = pInput->GetTextString();
    std::string kShown = pWrapped->GetTextString();
    int iCursor = kText.find_first_of(CURSOR);
    char* pcBuffer = g_kThreadSafeStringBuffer.Get();

    Element* pFrame = pPart->Get58((unsigned short)g_idPartScrollPane_outer_frame);
    Element* pPane = pPart->Get58((unsigned short)g_idPartScrollPane_pane);
    Element* pScrollBar = pPart->Get58((unsigned short)g_idPartScrollPane_vert_scrollbar);
    pPane->SetWidth(pFrame->GetResolvedWidth() - FrameLeft(pFrame) - FrameRight(pFrame) - pScrollBar->GetResolvedWidth() - BorderLeft(pScrollBar) - BorderRight(pScrollBar));
    pInput->SetWidth(pFrame->GetResolvedWidth() - FrameLeft(pFrame) - FrameRight(pFrame) - pScrollBar->GetResolvedWidth() - BorderLeft(pScrollBar) - BorderRight(pScrollBar));

    if (iCursor == -1) {
        kText += CURSOR;
        iCursor = kText.find_first_of(CURSOR);
    }

    bool bChanged = true;
    if (iCursor > 0 && iKey == KEY_BACKSPACE) {
        kText.erase(iCursor - 1, 1);
    } else if (iCursor > 0 && iKey == KEY_LEFT) {
        kText[iCursor] = kText[iCursor - 1];
        kText[iCursor - 1] = '|';
    } else if (iCursor < kText.length() - 1 && iKey == KEY_RIGHT) {
        kText[iCursor] = kText[iCursor + 1];
        kText[iCursor + 1] = '|';
    } else if (iCursor > 0 && iKey == KEY_UP) {
        int iLine = kShown.find_last_of(NEW_LINE, iCursor);
        if (iLine > 0) {
            int iPrevious = max(1, kShown.find_last_of(NEW_LINE, iLine - 1));
            kText.erase(iCursor, 1);
            kText.insert(max(iPrevious + min(iCursor - iLine, iLine - iPrevious), 0), CURSOR);
        } else {
            kText.erase(iCursor, 1);
            kText.insert(0, CURSOR);
        }
    } else if (iCursor < kText.length() - 1 && iKey == KEY_DOWN) {
        int iLine = kShown.find_last_of(NEW_LINE, iCursor);
        int iNext = kShown.find(NEW_LINE, iLine + 1);
        if (iNext > 0) {
            int iEnd = min(kText.length(), kShown.find(NEW_LINE, iNext + 1));
            kText.erase(iCursor, 1);
            kText.insert(min(iNext + min(iCursor - iLine, iEnd - iNext), iEnd) - 1, CURSOR);
        } else {
            kText.erase(iCursor, 1);
            kText += CURSOR;
        }
    } else if (iCursor < kText.length() - 1 && iKey == KEY_DELETE) {
        kText.erase(++iCursor, 1);
    } else if (iKey == KEY_HOME) {
        kText.erase(iCursor, 1);
        kText.insert(0, CURSOR);
    } else if (iKey == KEY_END) {
        kText.erase(iCursor, 1);
        kText += CURSOR;
    } else if (iKey > 0 && kText.length() < MaximumLength(pPart)) {
        char acKey[2];
        acKey[0] = (char)iKey;
        acKey[1] = 0;
        kText.insert(iCursor, acKey);
    } else {
        bChanged = false;
    }

    if (bChanged) {
        pInput->SetTextString(kText);
        if (!pMenu->m_iUpdateReqTimestamp) {
            UpdateLayout(pMenu);
        }
        sprintf(pcBuffer, "%s", pInput->GetText());
        int iLines = WrapText(pcBuffer, pInput);
        pWrapped->SetText(pcBuffer);

        // The line the cursor is in.
        kText = pWrapped->GetTextString();
        int iLine = 1;
        int iBreak = kText.find(NEW_LINE);
        while (iBreak > 0) {
            if ((int)kText.find(CURSOR, iBreak) > 0) iLine++;
            iBreak = kText.find(NEW_LINE, iBreak + 1);
        }

        Element* pScrollPane = pPart->Get58((unsigned short)g_idPartParagraphInput_scroll_pane);
        pFrame = pScrollPane->Get58((unsigned short)g_idPartScrollPane_outer_frame);
        pPane = pScrollPane->Get58((unsigned short)g_idPartScrollPane_pane);
        int iHidden = pPane->GetResolvedHeight() - pFrame->GetResolvedHeight();
        UI_ScrollSetCurrent(pScrollPane, (int)((float)(iLine - 1) / max(iLines - 1, 1) * iHidden));
        UpdateScrollPaneScrollBars(pPart);
    }
    return true;
}
