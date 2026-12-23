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
        case 0x5F43504E /* NPC_ */:
        case 0x41455243 /* CREA */:
        case 0x544E4F43 /* CONT */:
            if (HasActorFlag8(pObject)) break;
        case 0x4343504E /* NPCC */:
        case 0x43455243 /* CREC */:
        case 0x43544E43 /* CNTC */: {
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
        case 0x50414557 /* WEAP */:
        case 0x4F4D5241 /* ARMO */:
        case 0x544F4C43 /* CLOT */:
            pObject->GetEnchantment();
            break;
        case 0x4B4F4F42 /* BOOK */:
        case 0x48434E45 /* ENCH */:
        case 0x48434C41 /* ALCH */:
        case 0x4C455053 /* SPEL */:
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
    case 0x54415453 /* STAT */:
        if (!_stricmp(pObject->GetObjectID(), "DoorMarker")) return true;
        if (!_stricmp(pObject->GetObjectID(), "TempleMarker")) return true;
        if (!_stricmp(pObject->GetObjectID(), "DivineMarker")) return true;
        if (!_stricmp(pObject->GetObjectID(), "NorthMarker")) return true;
        if (!_stricmp(pObject->GetObjectID(), "TravelMarker")) return true;
        if (!_stricmp(pObject->GetObjectID(), "VFX_DefaultCast")) return true;
        if (!_stricmp(pObject->GetObjectID(), "VFX_DefaultHit")) return true;
        if (!_stricmp(pObject->GetObjectID(), "VFX_DefaultArea")) return true;
        break;
    case 0x544E4F43 /* CONT */:
        if (!_stricmp(pObject->GetObjectID(), "LootBag")) return true;
        break;
    case 0x524F4F44 /* DOOR */:
        if (!_stricmp(pObject->GetObjectID(), "PrisonMarker")) return true;
        break;
    case 0x50414557 /* WEAP */:
        if (!_stricmp(pObject->GetObjectID(), "VFX_DefaultBolt")) return true;
        break;
    case 0x4353494D /* MISC */:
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
        if (pCreature->m_kObjectType.Get() != 0x41455243 /* CREA */) {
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
