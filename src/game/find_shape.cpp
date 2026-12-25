// Finding a shape in a model by its name.
#include <string.h>
#include <game/body_part_nodes.h>
#include <game/node_cast.h>
#include <game/node_children.h>
#include <ni/NiClasses.h>

// NiObjectNET's name.
struct NamedObject {
    const char* GetName();   // 0x006ea1b0
};

NiAVObject* FindShape(NiAVObject* pObject, const char* pcName) {   // 0x004f18a0
    if (!pObject) return 0;
    NodeChildren* pChildren = (NodeChildren*)(IsKindOf(pObject, &NiNode::m_RTTI) ? pObject : 0);
    if (pChildren) {
        unsigned int i = pChildren->GetSize();
        while (i--) {
            NiAVObject* pShape = FindShape(pChildren->GetAt(i), pcName);
            if (pShape) return pShape;
        }
    } else if (IsKindOf(pObject, &NiGeometry::m_RTTI)) {
        const char* pcShapeName = ((NamedObject*)pObject)->GetName();
        if (pcShapeName) {
            if (_strnicmp(pcShapeName, "Tri ", 4)) pcName += 4;
            if (!_stricmp(pcName, pcShapeName)) return pObject;
        }
    }
    return 0;
}
