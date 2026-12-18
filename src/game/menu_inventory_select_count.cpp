// The stack count shown on an entry of the inventory selection menu. Function
// names are working names.
#include <stdio.h>
#include <string.h>
#include <game/string_buffer.h>
#include <game/ui.h>

extern UI_ID g_idMenuEnchantment;                   // 0x007d36bc
extern UI_ID g_idMenuInventorySelect_icon_brick;    // 0x007d3bc0
extern UI_ID g_idMenuInventorySelect_count_brick;   // 0x007d3bcc
extern UI_ID g_idMenuInventorySelect_count;         // 0x007d3bce
extern UI_ID g_idPartHelpMenu_brick;                // 0x007d7c60

static inline int UI_SelectCount(Element* pElement) {
    PropertyKey kCount;
    kCount.m_id = g_idMenuInventorySelect_count;
    return pElement->GetProperty(kCount, 1, 0, 0).m_iInteger;
}

void __cdecl UI_UpdateSelectCount(Element* pElement) {   // 0x005d4980
    bool bEnchanting = false;
    if (UI_FindMenu(g_idMenuEnchantment)) {
        bEnchanting = true;
    }
    Element* pLabel = pElement->FindChild(g_idMenuInventorySelect_count_brick);
    if (UI_SelectCount(pElement) > 1) {
        char* pcBuffer = g_kThreadSafeStringBuffer.Get();
        sprintf(pcBuffer, "%i", UI_SelectCount(pElement));
        if (pLabel) {
            if (strcmp(pcBuffer, pLabel->GetText()) == 0) {   // only when unchanged, as shipped
                pLabel->SetText(pcBuffer);
            }
        } else {
            Element* pRoot = pElement->FindPartRootOrComponent(g_idPartHelpMenu_brick);
            Element* pHolder = pRoot->m_vChildren[1];
            Element* pIcon = pHolder->FindChild(g_idMenuInventorySelect_icon_brick);
            Element* pNew = pIcon->CreateLabel(g_idMenuInventorySelect_count_brick, pcBuffer, 0, 0);
            pNew->m_fAbsolutePositionAlignX = 1.0f;
            pNew->m_fAbsolutePositionAlignY = 1.0f;
            pNew->m_bFlagConsumeMouseEvents = false;
            pNew->SetPaletteColour((UI_ID)0xFFFF8101);
            if (bEnchanting) {
                pNew->SetVisible(false);
            }
        }
    } else if (pLabel) {
        delete pLabel;
    }
}
