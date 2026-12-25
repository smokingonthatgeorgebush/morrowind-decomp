// PropertyList::Set.
#include <game/node_properties.h>

void PropertyList::Set(NiPointer<NiProperty> spProperty) {   // 0x00430ef0
    if (!spProperty) return;
    m_spProperty = spProperty.m_pObject;
}
