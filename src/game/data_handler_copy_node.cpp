// DataHandler: a copy of a model that shares no vertices with it.
#include <game/data_handler.h>
#include <ni/NiNode.h>

// NiObject::Clone, which include/ni does not declare. Working name.
struct CloneableObject {
    NiNode* Clone();                             // 0x006e9910
};

// Gives every geometry under a node its own copy of the vertices. Working name.
void CopyGeometryData(NiAVObject* pObject);      // 0x0048e960

NiNode* DataHandler::CopyNode(NiNode* pNode) {   // 0x0048e930
    NiNode* pCopy = 0;
    if (pNode) {
        pCopy = ((CloneableObject*)pNode)->Clone();
        CopyGeometryData(pCopy);
    }
    return pCopy;
}
