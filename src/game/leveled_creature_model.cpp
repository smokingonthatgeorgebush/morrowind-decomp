// Leveled creatures: the model, and the creature that a reference to a list spawns.
#include <game/cell.h>
#include <game/data_handler.h>
#include <game/empty_node.h>
#include <game/leveled_list.h>
#include <game/node_properties.h>
#include <game/reference.h>
#include <ni/NiNode.h>

// The first time, a creature is picked from the list and placed where the
// reference is; each keeps the other as its leveled base reference.
NiNode* LeveledCreature::CloneNewModelWithBodyParts(Reference* pReference) {   // 0x004cfa90
    m_spSceneNode = new EmptyNode;
    if (!m_spSceneNode) return 0;
    NODE_PROPERTIES(m_spSceneNode)->SetName(PhysicalObject::GetObjectID());
    if (!pReference->GetLeveledBaseReference()) {
        BaseObject* pCreature = Resolve();
        if (pCreature) {
            NonDynamicData* pData = g_pDataHandler->m_pNonDynamicData;
            Reference* pSpawned = pData->CreateReferenceWithModel(pCreature, pReference->GetAttachedPosition(), pReference->GetAttachedOrientation(), false, 0);
            pSpawned->SetScale(pReference->GetScale(), true);
            Cell* pCell = pReference->GetCell();
            if (pCell) {
                pCell->InsertReference(pSpawned);
                g_pDataHandler->AttachReferenceToCellRoots(pSpawned, pCell->GetOrCreateStaticObjectsRoot(), pCell->GetOrCreatePickObjectsRoot(), 0);
            }
            pSpawned->SetLeveledBaseReference(pReference, true);
            pSpawned->SetObjectModified(true);
            pSpawned->SetScale(pReference->GetScale(), true);
            pReference->SetLeveledBaseReference(pSpawned, true);
        } else {
            pReference->SetLeveledBaseReference(0, true);
        }
    }
    pReference->SetObjectModified(true);
    return m_spSceneNode;
}
