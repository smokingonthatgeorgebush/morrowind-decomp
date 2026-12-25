// PickNearbyReferences: a pick limited to the references around its start.
#include <game/ai_position.h>
#include <game/data_handler.h>
#include <game/iterated_list.h>
#include <game/ni_pick.h>
#include <game/reference.h>
#include <game/vector3.h>
#include <ni/NiNode.h>

// NiBound, what NiAVObject::GetWorldBound returns.
struct WorldBound {
    NiPoint3 m_kCenter;   // +0x00
    float m_fRadius;      // +0x0C
};

static inline WorldBound* GetBound(NiAVObject* pObject) { return (WorldBound*)pObject->GetWorldBound(); }

// Whether a reference is near enough is judged from above. One that has a
// collision node is picked by that, though it is hidden.
// NOT MATCHING YET (0x0053baa0): 5 bytes; before the second GetWorldBound the
// original loads the vtable after subtracting the first centre, ours before.
// Tried the differences in locals, in a point and through helpers, and the
// centre and radius through getters (about 600 variants).
bool PickNearbyReferences(NiPick* pPick, Vector3 kOrigin, Vector3 kDirection, float fDistance) {
    bool bResult = false;
    float fMaxSquared = fDistance * fDistance;
    pPick->ClearResults();
    bool bObserveAppCull = pPick->m_bObserveAppCullFlag;
    int iCellX = 0;
    int iCellY = 0;
    IteratedList* pReferences = g_pDataHandler->GetCollisionReferenceList(&kOrigin.x, &iCellX, &iCellY);
    if (pReferences) {
        IteratedList::Node* pCursor = pReferences->m_pCursor;
        for (IteratedList::Node* p = pReferences->GetFirst(); p; p = pReferences->GetNext()) {
            Reference* pReference = (Reference*)p->m_pData;
            if (pReference) {
                NiAVObject* pRoot = pReference->m_spSceneCollisionRoot.m_pObject;
                if (pRoot) {
                    pPick->m_bObserveAppCullFlag = false;
                } else {
                    pPick->m_bObserveAppCullFlag = true;
                    pRoot = pReference->m_spSceneNode.m_pObject;
                }
                float fDeltaX = kOrigin.x - GetBound(pRoot)->m_kCenter.x;
                float fDeltaY = kOrigin.y - GetBound(pRoot)->m_kCenter.y;
                float fRadius = GetBound(pRoot)->m_fRadius;
                if (fDeltaY * fDeltaY + fDeltaX * fDeltaX - fRadius * fRadius <= fMaxSquared) {
                    pPick->m_spRoot = pRoot;
                    if (pPick->PickObjects((NiPoint3&)kOrigin, (NiPoint3&)kDirection, true, false)) bResult = true;
                }
            }
        }
        pReferences->m_pCursor = pCursor;
    }
    pPick->m_spRoot = 0;
    pPick->m_bObserveAppCullFlag = bObserveAppCull;
    return bResult;
}
