// The Element handler-pointer properties.
#include <game/ui.h>

typedef void (__cdecl *ElementHandler)(Element* pElement, UI_ID idEvent, int iA, unsigned char ucType);

void Element::CallPostSetHandler(UI_ID idEvent, int iA, unsigned char ucType) {
    if (idEvent > (UI_ID)0x8108) {
        ElementHandler pHandler = (ElementHandler)GetProperty(UI_PROPERTY_POST_PROCESS_SET, 0x40, 0, 0).m_pPointer;
        if (pHandler) pHandler(this, idEvent, iA, ucType);
    }
}
