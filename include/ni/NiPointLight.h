// NiPointLight: a light radiating from a point, with attenuation.
#ifndef NI_POINT_LIGHT_H
#define NI_POINT_LIGHT_H

#include <ni/NiLight.h>

class NiPointLight : public NiLight {
public:
    static NiObject* CreateObject();
    static const NiRTTI m_RTTI;

    float m_fConstantAttenuation;  // +0xD0
    float m_fLinearAttenuation;    // +0xD4
    float m_fQuadraticAttenuation; // +0xD8
};
MW_ASSERT_OFFSET(NiPointLight, m_fLinearAttenuation, 0xD4);

#endif // NI_POINT_LIGHT_H
