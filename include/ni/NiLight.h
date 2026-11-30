// NiLight: the base of the NetImmerse lights.
#ifndef NI_LIGHT_H
#define NI_LIGHT_H

#include <ni/NiColor.h>
#include <ni/NiDynamicEffect.h>

class NiLight : public NiDynamicEffect {
public:
    static NiObject* CreateObject();
    static const NiRTTI m_RTTI;

    float m_fDimmer;               // +0xA8
    NiColor m_kAmbient;            // +0xAC
    NiColor m_kDiffuse;            // +0xB8
    NiColor m_kSpecular;           // +0xC4
};
MW_ASSERT_OFFSET(NiLight, m_kDiffuse, 0xB8);
MW_ASSERT_SIZE(NiLight, 0xD0);

#endif // NI_LIGHT_H
