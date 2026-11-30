// NiAVObject: an object in the scene graph, with a transform, bounds and
// properties. Its NiObject/NiObjectNET bases and its fields are not declared
// yet; the size is.
#ifndef NI_AV_OBJECT_H
#define NI_AV_OBJECT_H

#include <mw/common.h>
#include <ni/NiRefObject.h>

class NiObject;
class NiPoint3;
class NiRTTI;

class NiAVObject : public NiRefObject {
public:
    static NiObject* CreateObject();
    static const NiRTTI m_RTTI;

    void SetVelocity(const NiPoint3& kVelocity);   // 0x0050e040

    char m_pad08[0x74 - 0x08];
    void* m_pkVelocities;            // +0x74: local and world velocity, allocated on first use
    char m_pad78[0x90 - 0x78];
};
MW_ASSERT_OFFSET(NiAVObject, m_pkVelocities, 0x74);
MW_ASSERT_SIZE(NiAVObject, 0x90);

#endif // NI_AV_OBJECT_H
