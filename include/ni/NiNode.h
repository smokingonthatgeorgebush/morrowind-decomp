// NiNode: a scene-graph node with children. Its own fields are not declared yet.
#ifndef NI_NODE_H
#define NI_NODE_H

#include <ni/NiAVObject.h>

class NiNode : public NiAVObject {
public:
    static NiObject* CreateObject();
    static const NiRTTI m_RTTI;
};

#endif // NI_NODE_H
