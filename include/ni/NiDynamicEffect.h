// NiDynamicEffect: a scene object that affects other objects (lights and
// texture effects). include/ni/NiClasses.h includes this header in place of
// its one-line declaration.
#ifndef NI_DYNAMIC_EFFECT_H
#define NI_DYNAMIC_EFFECT_H

#include <ni/NiAVObject.h>

class NiDynamicEffect : public NiAVObject {
public:
    static NiObject* CreateObject();
    static const NiRTTI m_RTTI;

    bool m_bEnabled;               // +0x90
    char m_pad91[3];
    unsigned int m_uiIndex;        // +0x94
    unsigned int m_uiPushCount;    // +0x98
    unsigned int m_uiRevisionID;   // +0x9C: incremented on every change
    char m_aAffectedNodes[8];      // +0xA0: the nodes the effect applies to
};
MW_ASSERT_OFFSET(NiDynamicEffect, m_uiRevisionID, 0x9C);
MW_ASSERT_SIZE(NiDynamicEffect, 0xA8);

#endif // NI_DYNAMIC_EFFECT_H
