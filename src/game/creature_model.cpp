// Creature: the model of a reference placed in the world.
#include <game/body_part_nodes.h>
#include <game/creature.h>
#include <game/reference.h>
#include <game/vector3.h>

// Reference::GetPlacement, which is not inlined here.
struct PlacementSource {
    ReferencePlacement* GetPlacement();              // 0x0045e5c0
};

// The reference gets an instance of the creature, and one that respawns starts
// where the editor placed it. Without an instance the model is the record's.
NiNode* Creature::CloneNewModelWithBodyParts(Reference* pReference) {   // 0x0049cf70
    Actor* pInstance = CreateInstance(pReference);
    if (IsRespawn() && !pReference->GetLeveledBaseReference()) {
        PlacementSource* pSource = (PlacementSource*)pReference;
        pReference->SetAttachedPosition(pSource->GetPlacement()->m_kPosition);
        pReference->SetAttachedOrientation(pSource->GetPlacement()->m_kOrientation);
    }
    if (pInstance) return pInstance->CloneNewModelWithBodyParts(pReference);
    NiNode* pNode = PhysicalObject::CloneModelForReference(pReference, false);
    DetachBoundingBox(pNode, false);
    return pNode;
}
