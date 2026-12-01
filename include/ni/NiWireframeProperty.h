// NiWireframeProperty: draws the objects it is attached to as wireframes
// (bit 0 of the NiProperty flags).
#ifndef NI_WIREFRAME_PROPERTY_H
#define NI_WIREFRAME_PROPERTY_H

#include <ni/NiRefObject.h>

class NiObject;
class NiRTTI;

class NiWireframeProperty : public NiRefObject {
public:
    static NiObject* CreateObject();
    static const NiRTTI m_RTTI;

    void SetWireframe(bool bWireframe) {
        if (bWireframe) m_usFlags |= 1;
        else m_usFlags &= ~1;
    }

    char m_pad08[0x14 - 8];      // NiObjectNET: name, extra data, controllers
    unsigned short m_usFlags;    // +0x14: NiProperty flags
};
MW_ASSERT_OFFSET(NiWireframeProperty, m_usFlags, 0x14);

#endif // NI_WIREFRAME_PROPERTY_H
