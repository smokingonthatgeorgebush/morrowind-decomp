// The parts of an actor's model that are not drawn: bounding boxes, the shapes
// of its skeleton and the shape its shadow is made from. Working names.
#ifndef GAME_BODY_PART_NODES_H
#define GAME_BODY_PART_NODES_H

#include <ni/NiNode.h>

// NiAVObject::m_usFlags, which NiAVObject.h does not declare yet.
struct SceneObjectFlags {
    bool IsShadow() const { return (m_usFlags >> 6) & 1; }

    char m_pad00[0x14];
    unsigned short m_usFlags;          // +0x14
};
enum { SCENE_OBJECT_SHADOW = 0x40 };   // only casts a shadow

// The first shape under pObject (or pObject itself) that only casts a shadow.
NiAVObject* FindShadowShape(NiAVObject* pObject);            // 0x004724f0
// The shape with a name, which has to start with "Tri "; the shape's own name
// may lack that.
NiAVObject* FindShape(NiAVObject* pObject, const char* pcName);   // 0x004f18a0
// Hides the shadow shapes of a model and takes out those of the skeleton
// ("Tri Bip..."), or with bAllShapes everything but the bounding box.
void DetachHelperShapes(NiNode* pNode, bool bAllShapes);     // 0x00472c00
// The same, and for a new model also its bounding box nodes.
void DetachBoundingBox(NiNode* pNode, bool bAllShapes);      // 0x00472b70

#endif // GAME_BODY_PART_NODES_H
