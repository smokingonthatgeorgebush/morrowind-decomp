// Hyper-text click: finds the link under the cursor and, unless it is the pressed one
// (0x80BD), passes the click on.
#include <game/ui.h>

extern UI_ID g_idPartHyperText_plain_text;            // 0x007d7ce0
extern UI_ID g_idPartHyperText_disabled;      // 0x007d7cf4

bool UI_ApplyElementColour(Element* pText, int iEvent, int iX, int iY, Element* pLink);   // 0x00640eb0

bool UI_HyperTextClick(Element* pElement, int iEvent, int iX, int iY) {
    Element* pText = pElement->FindPartRootOrComponent(UI_PROPERTY_NULL);
    Element* pPlain = pText->FindChild(g_idPartHyperText_plain_text);
    int iArgX = iX;
    int iArgY = iY;
    Element* pLink = pPlain->FindLinkAt(iArgX, iArgY);
    if (pLink) {
        PropertyKey kKey = *(PropertyKey*)&g_idPartHyperText_disabled;
        if ((unsigned short)pLink->GetProperty(kKey, 0x10, 0, 0).m_iInteger != 0x80BD) {
            UI_ApplyElementColour(pText, iEvent, iX, iY, pLink);
        }
    }
    return true;
}
