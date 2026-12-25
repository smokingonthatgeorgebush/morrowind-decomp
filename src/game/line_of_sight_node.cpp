// Whether one of the objects of a cell is in the line of sight.
#include <ni/NiNode.h>
#include <ni/NiPoint3.h>

// NiNode with the fields used here, which ni/ does not lay out yet.
class ObjectsRoot : public NiNode {
public:
    // Whether the line hits the bounding sphere, and how far along. Working name.
    bool IntersectsBound(const NiPoint3* pFrom, const NiPoint3* pLine, float* pfDistance);   // 0x006eb930
    NiAVObject* GetAt(unsigned int i) { return m_uiFilled <= i ? 0 : m_ppChildren[i]; }

    char m_pad90[4];
    NiAVObject** m_ppChildren;     // +0x94
    int m_iUnknown98;
    unsigned int m_uiFilled;       // +0x9C
};

bool IsLineBlockedByObject(NiAVObject* pObject, const NiPoint3* pFrom, const NiPoint3* pLine, float fLength);   // 0x0053af90

// Working name.
bool IsLineBlocked(NiNode* pNode, const NiPoint3* pFrom, const NiPoint3* pLine, float fLength) {   // 0x0053b190
    ObjectsRoot* pRoot = (ObjectsRoot*)pNode;
    if (pRoot && pRoot->IntersectsBound(pFrom, pLine, 0)) {
        int i = pRoot->m_uiFilled;
        while (i--) {
            if (IsLineBlockedByObject(pRoot->GetAt(i), pFrom, pLine, fLength)) return true;
        }
    }
    return false;
}
