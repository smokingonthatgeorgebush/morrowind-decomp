// Attaching scene graph objects to, and detaching them from, their parents.
// Class and member names are working names unless a header already has the
// class.
#include <game/splash_controller.h>
#include <ni/NiNode.h>

// include/ni/NiAVObject.h does not declare the parent pointer yet.
struct ParentView {
    char m_pad00[0x18];
    NiNode* m_pParent;                          // +0x18
};

static inline NiNode* ParentOf(NiAVObject* pObject) {
    return ((ParentView*)pObject)->m_pParent;
}

void SplashController::Remove(Splash* pSplash) {
    if (ParentOf(pSplash->m_pNode)) ParentOf(pSplash->m_pNode)->DetachChild(pSplash->m_pNode);
    m_pSplashes->RemoveData(pSplash);
    delete pSplash;
}

class NodeOwner {
public:
    void AttachTo(NiNode* pParent);             // 0x0051bb10
    char m_pad00[0xB4];
    NiAVObject* m_pNode;                        // +0xB4
};

void NodeOwner::AttachTo(NiNode* pParent) {
    pParent->AttachChild(m_pNode, true);
}

struct OwnedPayload {
    ~OwnedPayload();                            // 0x0055c0e0
};

struct PayloadPointer {
    OwnedPayload* m_pPayload;
    void Destroy();                             // 0x0055ba30
};

void PayloadPointer::Destroy() {
    delete m_pPayload;
}

struct CellInterior {
    void* FindReference(void* pReference);      // 0x004dc440
};
struct CellEntry {
    CellInterior* m_pCell;                      // +0x00
};
struct CellMap {
    CellEntry* GetFirst();                      // 0x004f1ab0
};
struct CellMapOwner {
    CellEntry* GetNext(CellEntry* pEntry);      // 0x004d4270
};
struct ReferenceView {
    char m_pad00[8];
    unsigned int m_uiFlags;                     // +0x08
    bool IsPersistent() { return (m_uiFlags >> 6) & 1; }
};

class CellSearch {
public:
    CellInterior* FindCellOf(ReferenceView* pReference);   // 0x004c8af0
    char m_pad00[0xB264];
    CellMap* m_pCells;                          // +0xB264
};

CellInterior* CellSearch::FindCellOf(ReferenceView* pReference) {
    if (pReference && pReference->IsPersistent()) {
        for (CellEntry* pEntry = m_pCells->GetFirst(); pEntry; pEntry = ((CellMapOwner*)m_pCells)->GetNext(pEntry)) {
            CellInterior* pCell = pEntry->m_pCell;
            if (pCell->FindReference(pReference)) return pCell;
        }
    }
    return 0;
}

struct LightHolder;
struct SceneLight {
    NiAVObject* m_pLight;                       // +0x00
    void* m_pTarget;                            // +0x04
};
struct LightSlot {
    int m_iType;                                // +0x00
    void* m_pNode;                              // +0x04
};
void __cdecl DetachAffectedNodes(class NiLight* pLight);   // 0x004d3360
void __cdecl AttachLightToNode(NiAVObject* pLight, void* pNode, void* pTarget, int iFirst, int iSecond);   // 0x004d2c20
struct ReferenceLight {
    char m_pad00[0x78];
    SceneLight* m_pLight;                       // +0x78
};

class LightGrid {
public:
    void Refresh(ReferenceLight* pReference);   // 0x00485bc0
    void* m_pField00;
    LightSlot* m_apSlots[3][3];                 // +0x04
    char m_pad28[0x84];
    void* m_pInterior;                          // +0xAC
};

void LightGrid::Refresh(ReferenceLight* pReference) {
    SceneLight* pLight = pReference->m_pLight;
    if (pLight) {
        DetachAffectedNodes((NiLight*)pLight->m_pLight);
        if (m_pInterior) {
            AttachLightToNode(pLight->m_pLight, m_pInterior, pLight->m_pTarget, 1, 1);
            return;
        }
        for (int i = 0; i < 3; i++) {
            for (int j = 0; j < 3; j++) {
                LightSlot* pSlot = m_apSlots[i][j];
                if (pSlot && pSlot->m_iType == 1 && pSlot->m_pNode) {
                    AttachLightToNode(pLight->m_pLight, pSlot->m_pNode, pLight->m_pTarget, 1, 1);
                }
            }
        }
    }
}
