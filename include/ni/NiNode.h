// NiNode: a scene-graph node with children. Its own fields are not declared yet.
#ifndef NI_NODE_H
#define NI_NODE_H

#include <ni/NiAVObject.h>

class NiNode : public NiAVObject {
public:
    virtual void AttachChild(NiAVObject* pChild, bool bFirstAvailable);   // 0x94
    virtual NiPointer<NiAVObject> DetachChild(NiAVObject* pChild);        // 0x98
    static NiObject* CreateObject();
    static const NiRTTI m_RTTI;
};

#endif // NI_NODE_H
