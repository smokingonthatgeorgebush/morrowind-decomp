// NPCs: the model of a reference placed in the world.
#include <game/body_part_manager.h>
#include <game/debug.h>
#include <game/node_cast.h>
#include <game/npc.h>
#include <game/reference.h>
#include <game/vector3.h>

// Reference::GetPlacement, which is not inlined here.
struct PlacementSource {
    ReferencePlacement* GetPlacement();              // 0x0045e5c0
};

// The reference gets an instance of the NPC, and guards and those that respawn
// start where the editor placed them. Without an instance the model is the record's.
NiNode* NPC::CloneNewModelWithBodyParts(Reference* pReference) {   // 0x004d80c0
    Actor* pInstance = CreateInstance(pReference);
    if ((IsRespawn() && !pReference->GetLeveledBaseReference()) || IsGuard()) {
        PlacementSource* pSource = (PlacementSource*)pReference;
        pReference->SetAttachedPosition(pSource->GetPlacement()->m_kPosition);
        pReference->SetAttachedOrientation(pSource->GetPlacement()->m_kOrientation);
    }
    if (pInstance) return pInstance->CloneNewModelWithBodyParts(pReference);
    if (pReference->GetAttachedBodyPartManager()) {
        ReportWarning("This npc \"%s\" has already been used.\r\nOnly the first reference will be used.\r\n", PhysicalObject::GetObjectID());
        return 0;
    }
    NiNode* pNode = PhysicalObject::CloneModelForReference(pReference, false);
    if (pNode && pNode->GetObjectByName("Bip01")) {
        pReference->AttachBodyPartManager(new BodyPartManager(AsNode(pNode), pReference));
        pNode->UpdateProperties();
        pNode->UpdateEffects();
        pNode->Update(0.0f, false, true);
    }
    return pNode;
}

NiNode* NPCInstance::CloneNewModelWithBodyParts(Reference* pReference) {   // 0x004da0f0
    if (pReference->GetAttachedBodyPartManager()) {
        ReportWarning("This npc \"%s\" has already been used.\r\nOnly the first reference will be used.\r\n", PhysicalObject::GetObjectID());
        return 0;
    }
    NiNode* pNode = PhysicalObject::CloneModelForReference(pReference, false);
    if (pNode && pNode->GetObjectByName("Bip01")) {
        pReference->AttachBodyPartManager(new BodyPartManager(AsNode(pNode), pReference));
        pNode->UpdateProperties();
        pNode->UpdateEffects();
        pNode->Update(0.0f, false, true);
    }
    return pNode;
}
