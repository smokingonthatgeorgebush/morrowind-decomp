// Attaching scene graph objects to, and detaching them from, their parents.
// Class and member names are working names unless a header already has the
// class.
#include <game/iterated_list.h>
#include <ni/NiNode.h>

// include/ni/NiAVObject.h does not declare the parent pointer yet.
struct ParentView {
    char m_pad00[0x18];
    NiNode* m_pParent;                          // +0x18
};

static inline NiNode* ParentOf(NiAVObject* pObject) {
    return ((ParentView*)pObject)->m_pParent;
}

struct AttachmentSource {
    void Release(int iHandle, int iFirst, int iSecond);   // 0x004a1d80
};

class SoundSink {
public:
    virtual void V00(); virtual void V01(); virtual void V02(); virtual void V03(); virtual void V04();
    virtual void V05(); virtual void V06(); virtual void V07(); virtual void V08(); virtual void V09();
    virtual void V10(); virtual void V11(); virtual void V12(); virtual void V13(); virtual void V14();
    virtual void V15(); virtual void V16(); virtual void V17(); virtual void V18(); virtual void V19();
    virtual void V20(); virtual void V21(); virtual void V22(); virtual void V23(); virtual void V24();
    virtual void V25(); virtual void V26(); virtual void V27(); virtual void V28(); virtual void V29();
    virtual void V30(); virtual void V31(); virtual void V32(); virtual void V33(); virtual void V34();
    virtual void V35(); virtual void V36(); virtual void V37(); virtual void V38(); virtual void V39();
    virtual void V40(); virtual void V41(); virtual void V42(); virtual void V43(); virtual void V44();
    virtual void V45(); virtual void V46(); virtual void V47(); virtual void V48(); virtual void V49();
    virtual void V50(); virtual void V51(); virtual void V52(); virtual void V53(); virtual void V54();
    virtual void V55(); virtual void V56(); virtual void V57(); virtual void V58(); virtual void V59();
    virtual void V60(); virtual void V61();
    virtual void Remove(int iHandle);           // 0xF8
};

class ActorEffects {
public:
    void DetachSoundNode(int iHandle);          // 0x0049edd0
    void DetachEffectNode(int iHandle);         // 0x0049ee50
    char m_pad00[0x70];
    SoundSink* m_pSink;                         // +0x70
    NiPointer<NiAVObject> m_spSoundNode;        // +0x74
    AttachmentSource* m_pSource;                // +0x78
    NiPointer<NiAVObject> m_spEffectNode;       // +0x7C
};

void ActorEffects::DetachSoundNode(int iHandle) {
    if (m_spSoundNode.m_pObject) {
        if (ParentOf(m_spSoundNode.m_pObject)) ParentOf(m_spSoundNode.m_pObject)->DetachChild(m_spSoundNode.m_pObject);
        m_pSink->Remove(iHandle);
        m_pSink = 0;
        m_spSoundNode = 0;
    }
}

void ActorEffects::DetachEffectNode(int iHandle) {
    if (m_spEffectNode.m_pObject) {
        if (ParentOf(m_spEffectNode.m_pObject)) ParentOf(m_spEffectNode.m_pObject)->DetachChild(m_spEffectNode.m_pObject);
        m_pSource->Release(iHandle, 0, 0);
        m_pSource = 0;
        m_spEffectNode = 0;
    }
}

struct NodeEntry {
    NiAVObject* m_pNode;                        // +0x00
};

class NodeEntryList {
public:
    void Remove(NodeEntry* pEntry);             // 0x0054bc10
    char m_pad00[0x70];
    IteratedList* m_pEntries;                   // +0x70
};

void NodeEntryList::Remove(NodeEntry* pEntry) {
    if (ParentOf(pEntry->m_pNode)) ParentOf(pEntry->m_pNode)->DetachChild(pEntry->m_pNode);
    m_pEntries->RemoveData(pEntry);
    delete pEntry;
}

class MarkerHolder {
public:
    void Notify(void* pValue);                  // 0x004f1230
    void SetMarker(void* pValue);               // 0x004a1e10
    char m_pad00[0x3C];
    NiPointer<NiAVObject> m_spMarker;           // +0x3C
};

void MarkerHolder::SetMarker(void* pValue) {
    Notify(pValue);
    if (!pValue && m_spMarker.m_pObject) {
        if (ParentOf(m_spMarker.m_pObject)) ParentOf(m_spMarker.m_pObject)->DetachChild(m_spMarker.m_pObject);
        m_spMarker = 0;
    }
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

void SetFlagOnAll(class WalkObject* pObject);   // 0x00405680

class VisualRoot {
public:
    virtual void V00(); virtual void V01(); virtual void V02(); virtual void V03(); virtual void V04();
    virtual void V05(); virtual void V06(); virtual void V07(); virtual void V08(); virtual void V09();
    virtual void V10(); virtual void V11(); virtual void V12(); virtual void V13(); virtual void V14();
    virtual void Prepare();                     // 0x3C
};

class WorldModel {
public:
    void MarkStatic(VisualRoot* pRoot, int iFirst, int iSecond);   // 0x004f17f0
    int m_iField00;
    int m_iType;                                // +0x04
    char m_pad08[0x64];
    unsigned char m_ucLightFlags;               // +0x6C
};

void WorldModel::MarkStatic(VisualRoot* pRoot, int iFirst, int iSecond) {
    switch (m_iType) {
    case 'HGIL':
        if (!(m_ucLightFlags & 2)) break;
        return;
    case 'ITCA':
    case 'TATS':
    case 'ROOD':
    case 'DNAL':
    case 'TNOC':
        break;
    default:
        return;
    }
    pRoot->Prepare();
    SetFlagOnAll((WalkObject*)pRoot);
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

struct DetachTarget {
    void Detach(void* pNode);                   // 0x004f1670
};
class DetachQueue {
public:
    virtual void V00(); virtual void V01(); virtual void V02(); virtual void V03(); virtual void V04();
    virtual void V05(); virtual void V06(); virtual void V07(); virtual void V08(); virtual void V09();
    virtual void V10(); virtual void V11(); virtual void V12(); virtual void V13(); virtual void V14();
    virtual void V15(); virtual void V16(); virtual void V17(); virtual void V18(); virtual void V19();
    virtual void V20(); virtual void V21(); virtual void V22(); virtual void V23(); virtual void V24();
    virtual void V25(); virtual void V26(); virtual void V27(); virtual void V28(); virtual void V29();
    virtual void Update(int iFlags);            // 0x78
    void DetachAll(IteratedList* pList);        // 0x0055ed70
    char m_pad04[0x5C];
    void* m_pNode;                              // +0x60
};

void DetachQueue::DetachAll(IteratedList* pList) {
    if (m_pNode && pList) {
        IteratedList::Node* pSaved = pList->m_pCursor;
        for (IteratedList::Node* p = pList->GetFirst(); p; p = pList->GetNext()) {
            DetachTarget* pTarget = (DetachTarget*)p->m_pData;
            if (pTarget && m_pNode) {
                pTarget->Detach(m_pNode);
                Update(0);
            }
        }
        pList->m_pCursor = pSaved;
        Update(0);
    }
}
