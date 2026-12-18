// A dragged window's title properties: the caption and its tint. Function names
// are working names.
#include <game/ui.h>

extern UI_ID g_idPartDragMenu_title_blue;   // 0x007d7944
extern UI_ID g_idPartDragMenu_right_title_block;   // 0x007d7978
extern UI_ID g_idPartDragMenu_title;   // 0x007d7990
extern UI_ID g_idPartDragMenu_title_alpha;   // 0x007d79c2
extern UI_ID g_idPartDragMenu_title_green;   // 0x007d79f0
extern UI_ID g_idPartDragMenu_left_title_block;   // 0x007d7a00
extern UI_ID g_idPartDragMenu_title_red;   // 0x007d7a0c
extern UI_ID g_idPartDragMenu_title_tint;   // 0x007d7a14

const char* __cdecl UI_GetIDName(UI_ID id);        // 0x0057b220

bool __cdecl UI_DragMenuTitleProperty(Element* pElement, UI_ID idProperty, PropertyValue kValue, unsigned char ucType) {   // 0x0063ca20
    bool bResult = true;
    Element* pTop = pElement->GetTopLevelParent();
    if ((ucType & 0x7F) == 0x10) {
        if (idProperty == g_idPartDragMenu_title) {
            Element* pCaption = pTop->Get58(g_idPartDragMenu_title);
            if (pCaption) pCaption->SetText(UI_GetIDName((UI_ID)kValue.m_iInteger));
            bResult = false;
        }
    } else if ((ucType & 0x7F) == 2) {
        if (idProperty == g_idPartDragMenu_title_red) {
            {
                Element* pPart = pElement->Get58(g_idPartDragMenu_title_tint);
                pPart->m_fRed = kValue.m_fFloat;
                pPart->m_bFlagColourChanged = bResult;
            }
            {
                Element* pPart = pElement->Get58(g_idPartDragMenu_left_title_block);
                pPart->m_fRed = kValue.m_fFloat;
                pPart->m_bFlagColourChanged = bResult;
            }
            {
                Element* pPart = pElement->Get58(g_idPartDragMenu_right_title_block);
                pPart->m_fRed = kValue.m_fFloat;
                pPart->m_bFlagColourChanged = bResult;
            }
            bResult = false;
        } else if (idProperty == g_idPartDragMenu_title_green) {
            {
                Element* pPart = pElement->Get58(g_idPartDragMenu_title_tint);
                pPart->m_fGreen = kValue.m_fFloat;
                pPart->m_bFlagColourChanged = bResult;
            }
            {
                Element* pPart = pElement->Get58(g_idPartDragMenu_left_title_block);
                pPart->m_fGreen = kValue.m_fFloat;
                pPart->m_bFlagColourChanged = bResult;
            }
            {
                Element* pPart = pElement->Get58(g_idPartDragMenu_right_title_block);
                pPart->m_fGreen = kValue.m_fFloat;
                pPart->m_bFlagColourChanged = bResult;
            }
            bResult = false;
        } else if (idProperty == g_idPartDragMenu_title_blue) {
            {
                Element* pPart = pElement->Get58(g_idPartDragMenu_title_tint);
                pPart->m_fBlue = kValue.m_fFloat;
                pPart->m_bFlagColourChanged = bResult;
            }
            {
                Element* pPart = pElement->Get58(g_idPartDragMenu_left_title_block);
                pPart->m_fBlue = kValue.m_fFloat;
                pPart->m_bFlagColourChanged = bResult;
            }
            {
                Element* pPart = pElement->Get58(g_idPartDragMenu_right_title_block);
                pPart->m_fBlue = kValue.m_fFloat;
                pPart->m_bFlagColourChanged = bResult;
            }
            bResult = false;
        } else if (idProperty == g_idPartDragMenu_title_alpha) {
            {
                Element* pPart = pElement->Get58(g_idPartDragMenu_title_tint);
                pPart->m_fAlpha = kValue.m_fFloat;
                pPart->m_bFlagColourChanged = bResult;
            }
            {
                Element* pPart = pElement->Get58(g_idPartDragMenu_left_title_block);
                pPart->m_fAlpha = kValue.m_fFloat;
                pPart->m_bFlagColourChanged = bResult;
            }
            {
                Element* pPart = pElement->Get58(g_idPartDragMenu_right_title_block);
                pPart->m_fAlpha = kValue.m_fFloat;
                pPart->m_bFlagColourChanged = bResult;
            }
            bResult = false;
        }
    }
    return bResult;
}
