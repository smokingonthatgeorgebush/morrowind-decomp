// NiMaterialProperty: material colours and transparency. Only the alpha is
// declared so far; the NiProperty base and colours before it are not.
#ifndef NI_MATERIAL_PROPERTY_H
#define NI_MATERIAL_PROPERTY_H

#include <mw/common.h>

class NiObject;
class NiRTTI;

class NiMaterialProperty {
public:
    static NiObject* CreateObject();
    static const NiRTTI m_RTTI;

    char m_pad00[0x50];
    float m_fAlpha;                  // +0x50
};
MW_ASSERT_OFFSET(NiMaterialProperty, m_fAlpha, 0x50);

#endif // NI_MATERIAL_PROPERTY_H
