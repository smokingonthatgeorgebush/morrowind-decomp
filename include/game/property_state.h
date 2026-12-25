// NiPropertyState: the render properties that apply to an object, one of each
// type. include/ni does not declare it yet; names after NetImmerse's.
#ifndef GAME_PROPERTY_STATE_H
#define GAME_PROPERTY_STATE_H

#include <game/render_properties.h>

class PropertyState : public NiRefObject {
public:
    enum { MAX_TYPES = 12 };

    // Out of line at 0x0042dc80.
    void SetProperty(NiProperty* pProperty) {
        if (pProperty && ((TypedProperty*)pProperty)->Type() < MAX_TYPES) {
            m_aspProperties[((TypedProperty*)pProperty)->Type()] = pProperty;
        }
    }

    NiPointer<NiProperty> m_aspProperties[MAX_TYPES];      // +0x08: by NiProperty::PropertyType
};
MW_ASSERT_SIZE(PropertyState, 0x38);

#endif // GAME_PROPERTY_STATE_H
