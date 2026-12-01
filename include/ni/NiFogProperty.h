// NiFogProperty: distance fog for the objects it is attached to.
#ifndef NI_FOG_PROPERTY_H
#define NI_FOG_PROPERTY_H

#include <ni/NiRefObject.h>

class NiObject;
class NiRTTI;

class NiFogProperty : public NiRefObject {
public:
    static NiObject* CreateObject();
    static const NiRTTI m_RTTI;

    char m_pad08[0x14 - 8];      // NiObjectNET: name, extra data, controllers
    unsigned short m_usFlags;    // +0x14: NiProperty flags
    char m_pad16[2];
    float m_fDensity;            // +0x18
    unsigned int m_uiColor;      // +0x1C: packed ARGB, blue in the low byte
};
MW_ASSERT_OFFSET(NiFogProperty, m_uiColor, 0x1C);

#endif // NI_FOG_PROPERTY_H
