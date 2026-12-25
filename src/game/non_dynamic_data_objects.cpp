// TES3::NonDynamicData: object helpers used while loading, unloading cells
// and playing creature sounds.
#include <string.h>
#include <game/actor.h>
#include <game/cell.h>
#include <game/creature.h>
#include <game/data_handler.h>
#include <game/misc_item.h>
#include <game/reference.h>
#include <game/sound_generator.h>
#include <game/static.h>
#include <game/object_type.h>
#include <ni/NiNode.h>

// NiAVObject's parent node, which ni/NiAVObject.h does not lay out yet.
struct SceneNodeParentView {
    char m_pad00[0x18];
    NiNode* m_pParent;   // +0x18
};

static inline bool HasActorFlag8(Object* pObject) {
    return (((Actor*)pObject)->m_uiActorFlags >> 3) & 1;
}

bool NonDynamicData::RevertObject(Object* pObject) {
    if (m_bIsSavingOrLoading) {
        switch (pObject->m_kObjectType.Get()) {
        case OBJECT_TYPE_NPC:
        case OBJECT_TYPE_CREATURE:
        case OBJECT_TYPE_CONTAINER:
            if (HasActorFlag8(pObject)) break;
        case OBJECT_TYPE_NPC_CLONE:
        case OBJECT_TYPE_CREATURE_CLONE:
        case OBJECT_TYPE_CONTAINER_CLONE: {
            Actor* pActor = (Actor*)pObject;
            Reference* pReference = (Reference*)pActor->m_pReferenceToThis;
            if (pReference) {
                if (pReference->m_spSceneNode) m_pInitiallyLoadedObjects->AddTail(pReference);
                int iCloneCount = pActor->GetBaseActor()->m_iCloneCount - 1;
                // Tests == where != was surely meant, so the count is seldom written.
                if (pActor->m_iCloneCount == iCloneCount) pActor->GetBaseActor()->m_iCloneCount = iCloneCount;
                pReference->m_pBaseObject = pActor->GetBaseActor();
            }
            return true;
        }
        case OBJECT_TYPE_WEAPON:
        case OBJECT_TYPE_ARMOR:
        case OBJECT_TYPE_CLOTHING:
            pObject->GetEnchantment();
            break;
        case OBJECT_TYPE_BOOK:
        case OBJECT_TYPE_ENCHANTMENT:
        case OBJECT_TYPE_ALCHEMY:
        case OBJECT_TYPE_SPELL:
            break;
        default:
            return true;
        }
    }
    return true;
}

static inline ReferenceList* GetReferenceList(Cell* pCell, int iList) {
    switch (iList) {
    case 0: return &pCell->m_kPersistentRefs;
    case 1: return &pCell->m_kActors;
    }
    return 0;
}

int NonDynamicData::ReleaseCellObjects(Cell* pCell) {
    if (pCell->GetDeleted()) return 0;
    pCell->StoreTemporaryRefs();
    for (int i = 0; i < 2; i++) {
        ReferenceList* pList = GetReferenceList(pCell, i);
        if (pList) {
            for (Reference* p = pList->GetHead(); p; p = pList->GetNext(p)) p->ResetVisualNode(false);
        }
    }
    PathGrid* pGrid = pCell->GetPathGrid();
    if (pGrid) pGrid->ReleaseNodes(false);
    pCell->DeleteMapImage(0);
    pCell->ReleaseObjectRoots(false);
    return 1;
}

bool NonDynamicData::AddReferenceToCell(Cell* pCell, Reference* pReference) {
    NiNode* pNode = pReference->GetSceneGraphNode();
    if (pNode) {
        NiNode* pParent = ((SceneNodeParentView*)pNode)->m_pParent;
        if (pParent) pParent->DetachChild(pNode);
    }
    bool bModified = pCell->GetModified();
    pCell->AddReference(pReference);
    if (pReference->m_pBaseObject == g_pDoorMarker || pReference->m_pBaseObject == g_pTravelMarker) pCell->SetObjectModified(bModified);
    NiNode* pRoot = pCell->GetOrCreateStaticObjectsRoot();
    if (pRoot && pNode) pRoot->AttachChild(pNode, true);
    return true;
}

bool NonDynamicData::IsBuiltInObject(BaseObject* pObject) {
    int i;
    switch (pObject->m_kObjectType.Get()) {
    case OBJECT_TYPE_STATIC:
        if (!_stricmp(pObject->GetObjectID(), "DoorMarker")) return true;
        if (!_stricmp(pObject->GetObjectID(), "TempleMarker")) return true;
        if (!_stricmp(pObject->GetObjectID(), "DivineMarker")) return true;
        if (!_stricmp(pObject->GetObjectID(), "NorthMarker")) return true;
        if (!_stricmp(pObject->GetObjectID(), "TravelMarker")) return true;
        if (!_stricmp(pObject->GetObjectID(), "VFX_DefaultCast")) return true;
        if (!_stricmp(pObject->GetObjectID(), "VFX_DefaultHit")) return true;
        if (!_stricmp(pObject->GetObjectID(), "VFX_DefaultArea")) return true;
        break;
    case OBJECT_TYPE_CONTAINER:
        if (!_stricmp(pObject->GetObjectID(), "LootBag")) return true;
        break;
    case OBJECT_TYPE_DOOR:
        if (!_stricmp(pObject->GetObjectID(), "PrisonMarker")) return true;
        break;
    case OBJECT_TYPE_WEAPON:
        if (!_stricmp(pObject->GetObjectID(), "VFX_DefaultBolt")) return true;
        break;
    case OBJECT_TYPE_MISC_ITEM:
        for (i = 0; i < 5; i++) {
            if (!_stricmp(pObject->GetObjectID(), g_akGoldData[i].m_pcID)) return true;
        }
        for (i = 0; i < 6; i++) {
            if (!_stricmp(pObject->GetObjectID(), g_akSoulGemData[i].m_pcID)) return true;
        }
        break;
    }
    return false;
}

Sound* NonDynamicData::GetCreatureSound(Creature* pCreature, int iType) {
    if (iType >= 8) return 0;
    if (pCreature) {
        if (pCreature->m_kObjectType.Get() != OBJECT_TYPE_CREATURE) {
            pCreature = 0;
        } else {
            if (pCreature->IsActorInstance()) pCreature = ((CreatureInstance*)pCreature)->m_pCreature;
            if (pCreature && pCreature->GetSoundGenCreature()) pCreature = pCreature->GetSoundGenCreature();
        }
    }
    Sound* pDefault = 0;
    for (IteratedList::Node* p = m_pSoundGenerators->GetFirst(); p; p = m_pSoundGenerators->GetNext()) {
        SoundGenerator* pGenerator = (SoundGenerator*)p->m_pData;
        if (pGenerator->m_pCreature && pCreature && pCreature == pGenerator->m_pCreature && pGenerator->m_iType == iType) return pGenerator->m_pSound;
        if (!pGenerator->m_pCreature && pGenerator->m_iType == iType) pDefault = pGenerator->m_pSound;
    }
    return pDefault;
}
