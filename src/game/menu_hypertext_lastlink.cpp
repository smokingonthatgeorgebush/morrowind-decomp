// Hyper-text link event: forgets the remembered last link when it is the one left.
#include <game/ui.h>

extern UI_ID g_idPartHyperText_last_link;       // 0x007d7ce8

bool UI_HyperTextLastLinkLeave(Element* pElement, int iA, int iB, int iC, int iLink) {
    PropertyKey kKey = *(PropertyKey*)&g_idPartHyperText_last_link;
    if (pElement->GetProperty(kKey, 8, 0, 0).m_iInteger == iLink) {
        PropertyValue kZero;
        kZero.m_iInteger = 0;
        pElement->SetProperty(g_idPartHyperText_last_link, kZero, 1);
    }
    return true;
}
