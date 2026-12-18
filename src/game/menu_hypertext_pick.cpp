// A hypertext event: forward the picked pair of values.
#include <game/ui.h>

extern UI_ID g_idPartHyperText_plain_text;      // 0x007d7ce0
extern UI_ID g_idUnknown7D7CF4;                 // 0x007d7cf4
extern UI_ID g_idUnknown7D7C78;                 // 0x007d7c78
extern UI_ID g_idUnknown7D7C80;                 // 0x007d7c80

void UI_SelectDialogueLink(void* pFirst, void* pSecond);   // 0x005c0960

bool UI_HyperTextPick(Element* pElement, int iB, int iC, int iD) {
    Element* pText = pElement->FindChild(g_idPartHyperText_plain_text);
    Element* pFound = pText->FindLinkAt(iC, iD);
    if (pFound) {
        PropertyKey kKind = *(PropertyKey*)&g_idUnknown7D7CF4;
        if (pFound->GetProperty(kKind, 0x10, 0, 0).m_eProperty != (Property)0x80BD) {
            PropertyKey kFirst = *(PropertyKey*)&g_idUnknown7D7C78;
            void* pFirst = pElement->GetProperty(kFirst, 8, (int)pElement, 0).m_pPointer;
            PropertyKey kSecond = *(PropertyKey*)&g_idUnknown7D7C80;
            void* pSecond = pFound->GetProperty(kSecond, 8, 0, 0).m_pPointer;
            UI_SelectDialogueLink(pFirst, pSecond);
        }
    }
    return true;
}
