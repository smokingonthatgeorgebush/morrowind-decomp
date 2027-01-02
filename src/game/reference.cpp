// TES3::Reference: construction, attachments (action, light, leveled base,
// variables), and the ItemData a variables attachment holds.
#include <string.h>
#include <game/animation_data.h>
#include <game/cell.h>
#include <game/debug.h>
#include <game/item_data.h>
#include <game/misc_item.h>
#include <game/magic.h>
#include <game/light.h>
#include <game/mobile.h>
#include <game/mobile_active.h>
#include <game/reference.h>
#include <game/ui.h>
#include <game/world_controller.h>
#include <ni/NiLight.h>
#include <ni/NiNode.h>
#include <ni/NiPoint3.h>
#include <stdlib.h>
#include <string.h>
#include <game/data_handler.h>
#include <game/creature.h>
#include <game/weapon.h>
#include <stdio.h>
#include <game/activator.h>
#include <game/string_buffer.h>
#include <game/static.h>
#include <game/ni_matrix.h>
#include <game/node_transform.h>
#include <game/race.h>
#include <game/actor.h>
#include <game/armor.h>
#include <game/script.h>
#include <game/ai_planner.h>
#include <game/audio_controller.h>
#include <game/book.h>
#include <game/container.h>
#include <game/crime_event.h>
#include <game/door.h>
#include <game/faction.h>
#include <game/game.h>
#include <game/global_variable.h>
#include <game/inventory_data.h>
#include <game/magic_instance.h>
#include <game/mob_manager.h>
#include <game/npc.h>
#include <game/object_type.h>
#include <game/sound.h>
#include <game/tes3_file.h>
#include <game/vector3.h>
#include <game/keyframe_sequence.h>
#include <game/node_cast.h>
#include <game/skill.h>
#include <list>
#include <math.h>

Reference::Reference() {
    memset(&m_pBaseObject, 0, 0x1C);   // base object, orientation, position
    m_pAttachments = 0;
    m_kObjectType.m_iType = OBJECT_TYPE_REFERENCE;
    m_uiSourceID = 0;
    m_uiTargetID = 0;
    m_spSceneCollisionRoot = 0;
    SetSharedStrings(true);
}

Attachment* Reference::GetAttachment(int iType) {
    for (Attachment* p = m_pAttachments; p; p = p->m_pNext) {
        if (p->m_iType == iType) return p;
    }
    return 0;
}

ItemData::ItemData() {
    m_iCount = 1;
    m_pOwner = 0;
    m_pRequirement = 0;
    m_iCondition = 0;
    m_fCharge = -1.0f;
    m_pScript = 0;
    m_pVariables = 0;
}

ItemData::~ItemData() {
    if (m_pVariables) delete m_pVariables;
    if (g_pWorldController) g_pWorldController->ForgetItemData(this);
}

ItemData* ItemData::ScalarDelete(unsigned int uiFlags) {
    this->~ItemData();
    if (uiFlags & 1) operator delete(this);
    return this;
}

void Reference::AppendAttachment(Attachment* pAttachment) {
    Attachment* pLast = m_pAttachments;
    if (pLast) {
        while (pLast->m_pNext) pLast = pLast->m_pNext;
        pLast->m_pNext = pAttachment;
    } else {
        m_pAttachments = pAttachment;
    }
}

AnimationData* Reference::GetAttachedAnimationData() {
    Attachment* p = GetAttachment(ATTACHMENT_ANIMATION);
    if (p) return (AnimationData*)p->m_pData;
    return 0;
}

void* Reference::GetAttachedBodyPartManager() {
    Attachment* p = GetAttachment(ATTACHMENT_BODY_PART_MANAGER);
    if (p) return (void*)p->m_pData;
    return 0;
}

LightAttachmentData* Reference::GetAttachedLightData() {
    Attachment* p = GetAttachment(ATTACHMENT_LIGHT);
    if (p) return (LightAttachmentData*)p->m_pData;
    return 0;
}

void* Reference::GetAttachedLockData() {
    Attachment* p = GetAttachment(ATTACHMENT_LOCK);
    if (p) return (void*)p->m_pData;
    return 0;
}

void* Reference::GetAttachedTravelDestination() {
    Attachment* p = GetAttachment(ATTACHMENT_TRAVEL_DESTINATION);
    if (p) return (void*)p->m_pData;
    return 0;
}

// Takes the first attachment of pAttachment's type out of the list (the one
// before it, or the head, takes over its link) and deletes pAttachment.
void Reference::RemoveAttachment(Attachment* pAttachment) {
    int iType = pAttachment->m_iType;
    Attachment* pPrev = 0;
    for (Attachment* p = m_pAttachments; p; p = p->m_pNext) {
        if (p->m_iType == iType) {
            if (pPrev) {
                pPrev->m_pNext = pAttachment->m_pNext;
                goto unlinked;
            }
            break;
        }
        pPrev = p;
    }
    m_pAttachments = pAttachment->m_pNext;
unlinked:
    delete pAttachment;
}

void Reference::DeleteDynamicLightAttachment() {
    Attachment* p = GetAttachment(ATTACHMENT_LIGHT);
    if (p) {
        LightAttachmentData* pData = (LightAttachmentData*)p->m_pData;
        if (pData) delete pData;
        RemoveAttachment(p);
    }
}

Reference* Reference::GetActionReference() {
    ActionAttachment* p = (ActionAttachment*)GetAttachment(ATTACHMENT_ACTION);
    if (!p) return 0;
    return p->m_pReference;
}

void Reference::ClearActionFlag(unsigned int uiFlag) {
    ActionAttachment* p = (ActionAttachment*)GetAttachment(ATTACHMENT_ACTION);
    if (!p) p = GetOrAddActionAttachment();
    p->m_uiFlags &= ~uiFlag;
}

void Reference::SetActionFlag(unsigned int uiFlag) {
    ActionAttachment* p = (ActionAttachment*)GetAttachment(ATTACHMENT_ACTION);
    if (!p) p = GetOrAddActionAttachment();
    p->m_uiFlags |= uiFlag;
}

void Reference::SetActionReference(Reference* pReference) {
    ActionAttachment* p = (ActionAttachment*)GetAttachment(ATTACHMENT_ACTION);
    if (!p) p = GetOrAddActionAttachment();
    p->m_pReference = pReference;
}

// Without an action attachment the flags read as 1.
bool Reference::TestActionFlag(unsigned int uiFlag) {
    if (GetActionFlags() & uiFlag) return true;
    return false;
}

// Replaces the variables attachment's ItemData (deleting the old one), or
// adds a variables attachment holding it.
Attachment* Reference::SetAttachedItemData(ItemData* pItemData) {
    Attachment* p = GetAttachment(ATTACHMENT_VARIABLES);
    if (p) {
        ItemData* pOld = (ItemData*)p->m_pData;
        if (pOld) delete pOld;
        p->m_pData = pItemData;
        return p;
    }
    p = new VariablesAttachment(pItemData);
    AppendAttachment(p);
    return p;
}

TravelDestinationAttachment::TravelDestinationAttachment(void* pDestination) {
    m_iType = ATTACHMENT_TRAVEL_DESTINATION;
    m_pNext = 0;
    m_pData = pDestination;
}

unsigned int Reference::GetActionFlags() {
    ActionAttachment* p = (ActionAttachment*)GetAttachment(ATTACHMENT_ACTION);
    if (p) return p->m_uiFlags;
    return 1;
}

void Reference::SetActionFlags(unsigned int uiFlags) {
    ActionAttachment* p = (ActionAttachment*)GetAttachment(ATTACHMENT_ACTION);
    if (!p) p = GetOrAddActionAttachment();
    p->m_uiFlags = uiFlags;
}

MobileObject* Reference::GetAttachedMobileObject() {
    Attachment* p = GetAttachment(ATTACHMENT_ACTOR_DATA);
    if (!p) return 0;
    return (MobileObject*)p->m_pData;
}

// The actor-data attachment, added when missing; a different mobile replaces
// (and deletes) the old one. Only actor-like base objects may carry one.
Attachment* Reference::SetMobileActorAttachment(MobileObject* pMobile) {
    if (m_pBaseObject && pMobile) {
        switch (m_pBaseObject->m_kObjectType.Get()) {
        case OBJECT_TYPE_WEAPON:
        case OBJECT_TYPE_CREATURE:
        case OBJECT_TYPE_AMMO:
        case OBJECT_TYPE_NPC:
            break;
        default:
            ReportWarning("Trying to assign mobile object to non-mobile reference '%s'.", m_pBaseObject->GetObjectID());
            return 0;
        }
    }
    Attachment* p = GetAttachment(ATTACHMENT_ACTOR_DATA);
    if (p) {
        MobileObject* pOld = (MobileObject*)p->m_pData;
        if (pOld != pMobile) {
            if (pOld) delete pOld;
            p->m_pData = pMobile;
        }
        return p;
    }
    p = new ActorDataAttachment(pMobile);
    AppendAttachment(p);
    return p;
}

// Sets (or, with a null mobile, removes) the actor data attachment. Only
// actor-like base objects may carry one; the others report a warning.
MobileObject* Reference::SetMobile(MobileObject* pMobile) {
    if (m_pBaseObject && pMobile) {
        switch (m_pBaseObject->m_kObjectType.Get()) {
        case OBJECT_TYPE_WEAPON:
        case OBJECT_TYPE_CREATURE:
        case OBJECT_TYPE_AMMO:
        case OBJECT_TYPE_NPC:
            break;
        default:
            ReportWarning("Trying to assign mobile object to non-mobile reference '%s'.", m_pBaseObject->GetObjectID());
            return 0;
        }
    }
    if (pMobile) {
        SetMobileActorAttachment(pMobile);
    } else {
        Attachment* pAttachment = GetAttachment(ATTACHMENT_ACTOR_DATA);
        if (pAttachment) RemoveAttachment(pAttachment);
    }
    return pMobile;
}

NiPoint3* Reference::GetPositionFromAttachment() {
    NewOrientationAttachment* p = (NewOrientationAttachment*)GetAttachment(ATTACHMENT_NEW_ORIENTATION);
    if (p) return &p->m_kPosition;
    return 0;
}

NiPoint3* Reference::GetBoundingBoxMin(NiPoint3* pResult) {
    m_pBaseObject->GetBoundingBoxMin(pResult);
    return pResult;
}

NiPoint3* Reference::GetBoundingBoxMax(NiPoint3* pResult) {
    m_pBaseObject->GetBoundingBoxMax(pResult);
    return pResult;
}

NewOrientationAttachment* Reference::GetOrAddNewOrientationAttachment() {
    NewOrientationAttachment* p = (NewOrientationAttachment*)GetAttachment(ATTACHMENT_NEW_ORIENTATION);
    if (p) return p;
    p = new NewOrientationAttachment(m_kPosition, m_kOrientation);
    AppendAttachment((Attachment*)p);
    return p;
}

NiPoint3* Reference::GetOrCreateOrientationFromAttachment() {
    NewOrientationAttachment* p = (NewOrientationAttachment*)GetAttachment(ATTACHMENT_NEW_ORIENTATION);
    if (!p) p = GetOrAddNewOrientationAttachment();
    return &p->m_kOrientation;
}

NiPoint3& Reference::GetAttachedOrientation(NiPoint3& kOut) {
    NewOrientationAttachment* p = (NewOrientationAttachment*)GetAttachment(ATTACHMENT_NEW_ORIENTATION);
    if (!p) p = GetOrAddNewOrientationAttachment();
    return kOut = p->m_kOrientation;
}

NiPoint3& Reference::GetAttachedPosition(NiPoint3& kOut) {
    NewOrientationAttachment* p = (NewOrientationAttachment*)GetAttachment(ATTACHMENT_NEW_ORIENTATION);
    if (!p) p = GetOrAddNewOrientationAttachment();
    return kOut = p->m_kPosition;
}

// Hands the new value back through pResult.
NiPoint3* Reference::SetAttachedOrientation(NiPoint3* pResult, NiPoint3 kOrientation) {
    NewOrientationAttachment* p = (NewOrientationAttachment*)GetAttachment(ATTACHMENT_NEW_ORIENTATION);
    if (!p) p = GetOrAddNewOrientationAttachment();
    p->m_kOrientation = kOrientation;
    *pResult = kOrientation;
    return pResult;
}

NiPoint3* Reference::SetAttachedPosition(NiPoint3* pResult, NiPoint3 kPosition) {
    NewOrientationAttachment* p = (NewOrientationAttachment*)GetAttachment(ATTACHMENT_NEW_ORIENTATION);
    if (!p) p = GetOrAddNewOrientationAttachment();
    p->m_kPosition = kPosition;
    *pResult = kPosition;
    return pResult;
}

const char* Reference::GetBaseObjectID() {
    if (!m_pBaseObject) return g_acEmptyText;
    return m_pBaseObject->GetObjectID();
}

ItemData* Reference::GetAttachedItemData() {
    Attachment* p = GetAttachment(ATTACHMENT_VARIABLES);
    if (p) return (ItemData*)p->m_pData;
    return 0;
}

ActionAttachment* Reference::GetOrAddActionAttachment() {
    ActionAttachment* p = (ActionAttachment*)GetAttachment(ATTACHMENT_ACTION);
    if (p) return p;
    p = new ActionAttachment;
    AppendAttachment((Attachment*)p);
    return p;
}

ScriptVariables* Reference::GetScriptVariables() {
    Attachment* p = GetAttachment(ATTACHMENT_VARIABLES);
    if (p) {
        ItemData* pData = (ItemData*)p->m_pData;
        if (pData) return pData->m_pVariables;
    }
    return 0;
}

Reference* Reference::GetLeveledBaseReference() {
    Attachment* p = GetAttachment(ATTACHMENT_LEVELED_BASE);
    int iType = m_pBaseObject->m_kObjectType.Get();
    if ((iType == OBJECT_TYPE_CREATURE || iType == OBJECT_TYPE_LEVELED_CREATURE || iType == OBJECT_TYPE_NPC) && p) {
        return (Reference*)p->m_pData;
    }
    return 0;
}

void Reference::DetachDynamicLightFromAffectedNodes() {
    Attachment* p = GetAttachment(ATTACHMENT_LIGHT);
    if (p) {
        NiLight* pLight = ((LightAttachmentData*)p->m_pData)->m_spLight;
        if (pLight) DetachAffectedNodes(pLight);
    }
}

void Reference::SetObjectModified(bool bModified) {
    BaseObject::SetObjectModified(bModified);
    if (bModified && m_pOwningCollection && m_pOwningCollection->m_pCell) m_pOwningCollection->m_pCell->SetModified(true);
}

void* Reference::GetItemDataScript() {
    ItemData* pItemData = GetAttachedItemData();
    if (pItemData) return pItemData->m_pScript;
    return 0;
}

// The original goes through the x87 stack for the timing.
static inline float GetLowerBodyTiming(AnimationData* pData) { return pData->m_afTiming[0]; }

AnimationStateAttachment* Reference::GetAttachedAnimationStateAttachment() {
    return (AnimationStateAttachment*)GetAttachment(ATTACHMENT_ANIMATION_STATE);
}

AnimationStateAttachment::AnimationStateAttachment(AnimationData* pData) {
    m_iType = ATTACHMENT_ANIMATION_STATE;
    m_pNext = 0;
    if (pData) {
        m_cAnimGroup = pData->m_acCurrentAnimGroup[0];
        m_fTiming = GetLowerBodyTiming(pData);
    } else {
        m_cAnimGroup = -1;
        m_fTiming = 0;
    }
}

void Reference::RemoveAnimationStateAttachment() {
    Attachment* p = GetAttachment(ATTACHMENT_ANIMATION_STATE);
    if (p) RemoveAttachment(p);
}

AnimationStateAttachment* Reference::AddAnimationStateAttachment() {
    AnimationStateAttachment* p = new AnimationStateAttachment;
    AppendAttachment((Attachment*)p);
    return p;
}

// The animation data an animation attachment holds.
static inline AnimationData* GetAnimationData(Attachment* pAnimation) { return (AnimationData*)pAnimation->m_pData; }

void Reference::UpdateAnimationStateAttachment() {
    Attachment* pAnimation = GetAttachment(ATTACHMENT_ANIMATION);
    if (!pAnimation) return;
    switch (m_pBaseObject->m_kObjectType.Get()) {
    case OBJECT_TYPE_CREATURE:
    case OBJECT_TYPE_NPC:
        {
            Attachment* pActorData = GetAttachment(ATTACHMENT_ACTOR_DATA);
            if (!pActorData || !pActorData->m_pData) return;
        }
        if (!GetAttachedMobileObject()->GetIdleAnimFlag()) {
            if (!((MobileActor*)GetAttachedMobileObject())->IsActiveInline()) return;
            // The original tests only the low byte of the result.
            if (!(unsigned char)((MobileActor*)GetAttachedMobileObject())->IsAttackingOrCasting()) return;
        }
        break;
    case OBJECT_TYPE_ACTIVATOR:
        break;
    default:
        return;
    }
    if ((unsigned char)GetAnimationData(pAnimation)->m_acCurrentAnimGroup[0] > 0) {
        AnimationStateAttachment* p = GetAttachedAnimationStateAttachment();
        if (p) {
            p->m_cAnimGroup = GetAnimationData(pAnimation)->m_acCurrentAnimGroup[0];
            p->m_fTiming = GetLowerBodyTiming(GetAnimationData(pAnimation));
        } else {
            AppendAttachment((Attachment*)new AnimationStateAttachment((AnimationData*)pAnimation->m_pData));
        }
    }
}

Attachment* Reference::SetAttachedBodyPartManager(BodyPartManager* pManager) {
    Attachment* p = GetAttachment(ATTACHMENT_BODY_PART_MANAGER);
    if (p) {
        BodyPartManager* pOld = (BodyPartManager*)p->m_pData;
        if (pOld) delete pOld;
        p->m_pData = pManager;
        return p;
    }
    p = new BodyPartManagerAttachment(pManager);
    AppendAttachment(p);
    return p;
}

Attachment* Reference::SetAttachedLockData(LockData* pLock) {
    Attachment* p = GetAttachment(ATTACHMENT_LOCK);
    if (p) {
        delete (LockData*)p->m_pData;
        p->m_pData = pLock;
        return p;
    }
    p = new LockAttachment(pLock);
    AppendAttachment(p);
    return p;
}

Attachment* Reference::SetLeveledBaseReference(Reference* pReference) {
    Attachment* p = GetAttachment(ATTACHMENT_LEVELED_BASE);
    if (p) {
        p->m_pData = pReference;
        return p;
    }
    p = new LeveledBaseAttachment(pReference);
    AppendAttachment(p);
    return p;
}

void Reference::ClearAttachedItemData() {
    Attachment* p = GetAttachment(ATTACHMENT_VARIABLES);
    if (p) p->m_pData = 0;
}

// Exterior cells are 8192 units square.
bool ResolveTravelDestination(TravelDestination* pDestination) {
    if (pDestination && pDestination->m_pMarker) {
        if (pDestination->m_pcCellName) {
            NonDynamicData* pData = g_pDataHandler->m_pNonDynamicData;
            pDestination->m_pCell = pData->GetCellByName(pDestination->m_pcCellName);
            free(pDestination->m_pcCellName);
            pDestination->m_pcCellName = 0;
        } else {
            float fX = pDestination->m_pMarker->m_kPosition.x;
            float fY = pDestination->m_pMarker->m_kPosition.y;
            NonDynamicData* pData = g_pDataHandler->m_pNonDynamicData;
            pDestination->m_pCell = pData->GetCellByGrid((int)fX >> 13, (int)fY >> 13);
        }
        if (pDestination->m_pCell) {
            pDestination->m_pCell->InsertReference(pDestination->m_pMarker);
            return true;
        }
    }
    return false;
}

LockData* Reference::GetOrAddLockData() {
    Attachment* p = GetAttachment(ATTACHMENT_LOCK);
    if (m_pBaseObject->m_kObjectType.Get() == 'CVEL' || m_pBaseObject->m_kObjectType.Get() == 'AERC' ||
        m_pBaseObject->m_kObjectType.Get() == '_CPN') {
        return 0;
    }
    if (!p) {
        p = SetAttachedLockData(new LockData);
        LockData* pLock = (LockData*)p->m_pData;
        memset(pLock, 0, sizeof(LockData));
    }
    return (LockData*)p->m_pData;
}

bool Reference::CanRespawn() {
    if (!GetLeveledBaseReference()) return m_pBaseObject->IsRespawn();
    return false;
}

void Reference::RunItemScript() {
    Attachment* pItem = GetAttachment(ATTACHMENT_VARIABLES);
    if (!GetDeleted()) {
        switch (m_pBaseObject->m_kObjectType.Get()) {
        case 'AERC':
        case '_CPN': {
            Attachment* pActorData = GetAttachment(ATTACHMENT_ACTOR_DATA);
            if (!pActorData || !pActorData->m_pData) break;
        }
        case 'TNOC':
            ((Actor*)m_pBaseObject)->m_kInventory.RunItemScripts(this);
            break;
        }
        if (pItem) {
            ItemData* pData = (ItemData*)pItem->m_pData;
            if (pData && pData->m_pScript) ((Script*)pData->m_pScript)->Execute(this, pData->m_pVariables, 0, 0);
        }
    }
}

ItemData* Reference::GetOrAddAttachedItemData() {
    Attachment* p = GetAttachment(ATTACHMENT_VARIABLES);
    if (!p) p = SetAttachedItemData(new ItemData);
    return (ItemData*)p->m_pData;
}

void Reference::ReplaceAttachedItemData(ItemData* pItemData) {
    if (GetAttachment(ATTACHMENT_VARIABLES)) {
        Attachment* p = GetAttachment(ATTACHMENT_VARIABLES);
        if (p) {
            ItemData* pOld = (ItemData*)p->m_pData;
            if (pOld) delete pOld;
            RemoveAttachment(p);
        }
    }
    SetAttachedItemData(pItemData);
}

void Reference::DeleteAttachedTravelDestination() {
    Attachment* p = GetAttachment(ATTACHMENT_TRAVEL_DESTINATION);
    if (p) {
        TravelDestination* pDestination = (TravelDestination*)p->m_pData;
        if (pDestination->m_pCell) pDestination->m_pCell->m_kPersistentRefs.Remove(pDestination->m_pMarker);
        if (((TravelDestination*)p->m_pData)->m_pcCellName) free(((TravelDestination*)p->m_pData)->m_pcCellName);
        delete ((TravelDestination*)p->m_pData)->m_pMarker;
        RemoveTravelDestinationAttachment();
    }
}

// The door marker record, looked up on first use.
static inline Static* GetDoorMarker() {
    if (!g_pDoorMarker) g_pDoorMarker = (Static*)g_pDataHandler->m_pNonDynamicData->ResolveObject("DoorMarker");
    return g_pDoorMarker;
}

inline Attachment* Reference::SetAttachedTravelDestination(TravelDestination* pDestination) {
    Attachment* p = GetAttachment(ATTACHMENT_TRAVEL_DESTINATION);
    if (p) {
        delete (TravelDestination*)p->m_pData;
        p->m_pData = pDestination;
        return p;
    }
    p = new TravelDestinationAttachment(pDestination);
    AppendAttachment(p);
    return p;
}

TravelDestination* Reference::SetTravelDestination(const NiPoint3& kPosition, const NiPoint3& kOrientation) {
    Attachment* p = SetAttachedTravelDestination(new TravelDestination);
    memset(p->m_pData, 0, sizeof(TravelDestination));
    Static* pDoorMarker = GetDoorMarker();
    if (pDoorMarker) {
        ((TravelDestination*)p->m_pData)->m_pCell = 0;
        char* pcBuffer = g_kThreadSafeStringBuffer.Get();
        sprintf(pcBuffer, "%s for %s", "DoorMarker", GetBaseObject()->GetObjectID());
        g_pcAnimGroupListName = pcBuffer;
        ((TravelDestination*)p->m_pData)->m_pMarker = new Reference;
        ReferencePlacement* pPlacement = ((TravelDestination*)p->m_pData)->m_pMarker->GetPlacement();
        pPlacement->m_kPosition = kPosition;
        pPlacement->m_kOrientation = kOrientation;
        pPlacement->m_pBaseObject = pDoorMarker;
        sprintf(pcBuffer, "DoorMarker for %s", GetBaseObject()->GetObjectID());
        ((TravelDestination*)p->m_pData)->m_pMarker->SetID(pcBuffer);
    }
    return (TravelDestination*)p->m_pData;
}

ItemData* CreateItemData(BaseObject* pObject) {
    if (!pObject) return 0;
    ItemData* pItemData = new ItemData;
    int iKind = 1;
    Enchantment* pEnchantment = pObject->GetEnchantment();
    switch (pObject->m_kObjectType.Get()) {
    case 'APER':
    case 'BORP':
    case 'KCOL':
        iKind = 3;
        break;
    case 'HGIL':
        iKind = 4;
        break;
    case 'OMRA':
        iKind = 2;
        break;
    case 'PAEW':
        iKind = ((Object*)pObject)->IsProjectile() ? 1 : 2;
        break;
    }
    switch (iKind) {
    case 1:
        pItemData->m_iCount = Misc_GetGoldStackCount((Misc*)pObject);
        break;
    case 2:
        pItemData->m_iCondition = pObject->GetDurability();
        break;
    case 3:
        pItemData->m_iCondition = pObject->GetUses();
        break;
    case 4:
        pItemData->m_fTimeLeft = (float)((Light*)pObject)->m_iTime;
        break;
    }
    if (pEnchantment) pItemData->m_fCharge = pEnchantment->m_usMaxCharge;
    return pItemData;
}

void Reference::RemoveAnimationDataAttachment() {
    Attachment* p = GetAttachment(ATTACHMENT_ANIMATION);
    if (p) {
        delete (AnimationData*)p->m_pData;
        RemoveAttachment(p);
    }
}

void Reference::RemoveBodyPartManagerAttachment() {
    Attachment* p = GetAttachment(ATTACHMENT_BODY_PART_MANAGER);
    if (p) {
        delete (BodyPartManager*)p->m_pData;
        RemoveAttachment(p);
    }
}

inline void Reference::RemoveNewOrientationAttachment() {
    Attachment* p = GetAttachment(ATTACHMENT_NEW_ORIENTATION);
    if (p) {
        RemoveAttachment(p);
    }
}

inline void Reference::RemoveActorDataAttachment() {
    Attachment* p = GetAttachment(ATTACHMENT_ACTOR_DATA);
    if (p) {
        MobileObject* pMobile = (MobileObject*)p->m_pData;
        if (pMobile) delete pMobile;
        RemoveAttachment(p);
    }
}

inline void Reference::RemoveActionAttachment() {
    Attachment* p = GetAttachment(ATTACHMENT_ACTION);
    if (p) {
        RemoveAttachment(p);
    }
}

inline void Reference::RemoveType7Attachment() {
    Attachment* p = GetAttachment(ATTACHMENT_TYPE_7);
    if (p) {
        RemoveAttachment(p);
    }
}

inline void Reference::RemoveVariablesAttachment() {
    Attachment* p = GetAttachment(ATTACHMENT_VARIABLES);
    if (p) {
        ItemData* pItemData = (ItemData*)p->m_pData;
        if (pItemData) delete pItemData;
        RemoveAttachment(p);
    }
}

inline void Reference::RemoveLeveledBaseAttachment() {
    Attachment* p = GetAttachment(ATTACHMENT_LEVELED_BASE);
    if (p) {
        if (p->m_pData) {
            if (m_pBaseObject->m_kObjectType.Get() == OBJECT_TYPE_LEVELED_CREATURE) ((Reference*)p->m_pData)->SetLeveledBaseReference(0, true);
            else ((Reference*)p->m_pData)->SetLeveledBaseReference(0, false);
        }
        RemoveAttachment(p);
    }
}

inline void Reference::RemoveLockAttachment() {
    Attachment* p = GetAttachment(ATTACHMENT_LOCK);
    if (p) {
        delete (LockData*)p->m_pData;
        RemoveAttachment(p);
    }
}

void Reference::RemoveLightAttachment() {   // 0x004eba30 (also inlined)
    Attachment* p = GetAttachment(ATTACHMENT_LIGHT);
    if (p) {
        if (((LightAttachmentData*)p->m_pData)->m_spLight) {
            DetachAffectedNodes(((LightAttachmentData*)p->m_pData)->m_spLight);
            ((LightAttachmentData*)p->m_pData)->m_spLight = 0;
        }
        DeleteDynamicLightAttachment();
    }
}


// The getters matter: with 14 inline sites, the mobile lookup's own
// GetAttachment call gets too small a share and stays a call, as in the
// original.
void Reference::UpdateEquippedModel() {
    MobileActor* pMobile = (MobileActor*)GetAttachedMobileObject();
    Attachment* pBodyParts = GetAttachment(ATTACHMENT_BODY_PART_MANAGER);
    if (!pMobile) return;
    PhysicalObject* pBase = GetBaseObject();
    if (pMobile == g_pWorldController->GetMobilePlayer()) pBase = ((MobileNPC*)g_pWorldController->GetMobilePlayer())->m_pNPCInstance;
    switch (m_pBaseObject->m_kObjectType.Get()) {
    case OBJECT_TYPE_CREATURE:
        if (pMobile->m_pReadiedShield) {
            ((CreatureInstance*)pBase)->AttachShield(this);
        } else if (pMobile->m_pTorchSlot) {
            ((CreatureInstance*)pBase)->AttachLight(this);
            if (pMobile->GetReference()->GetAttachedLightData()) {
                pMobile->GetReference()->GetAttachedAnimationData()->UpdatePose(false);
                g_pDataHandler->SetDynamicLightingForReference(pMobile->GetReference());
            }
        }
        break;
    case OBJECT_TYPE_NPC:
        if (pMobile->m_cActorType == ACTOR_TYPE_PLAYER && this == pMobile->GetReference()) ((MobilePlayer*)pMobile)->m_pFirstPersonReference->UpdateEquippedModel();
        if (pBodyParts) {
            EquipmentStack* pShield = pMobile->m_pReadiedShield;
            if (pShield) {
                ((BodyPartManager*)pBodyParts->m_pData)->ShowShield(pShield->m_pObject, ((Armor*)pShield->m_pObject)->GetPartBodyPart(pBase->IsFemale(), 0));
            } else if (pMobile->m_pTorchSlot) {
                ((BodyPartManager*)pBodyParts->m_pData)->ShowLight(pMobile->m_pTorchSlot->m_pObject);
                if (pMobile->GetReference()->GetAttachedLightData()) {
                    pMobile->GetReference()->GetAttachedAnimationData()->UpdatePose(false);
                    g_pDataHandler->SetDynamicLightingForReference(pMobile->GetReference());
                }
            }
        }
        break;
    }
    pMobile->ResolveArrowBone();
}

// Stops the sound a carried light plays on pReference.
static inline void StopLightSound(EquipmentStack* pLight, Reference* pReference) {
    g_pDataHandler->RemoveSound(pLight->m_pObject->GetSound(), pReference);
}

void Reference::UpdateShield() {
    MobileActor* pMobile = (MobileActor*)GetAttachedMobileObject();
    if (pMobile) {
        EquipmentStack* pTorch = pMobile->m_pTorchSlot;
        if (pTorch) {
            pMobile->m_uiActorFlags &= ~0x80000;
            if (pMobile == g_pWorldController->GetMobilePlayer()) {
                StopLightSound(pTorch, g_pWorldController->GetMobilePlayer()->m_pReference);
                StopLightSound(pTorch, g_pWorldController->GetMobilePlayer()->m_pFirstPersonReference);
            } else {
                StopLightSound(pTorch, pMobile->m_pReference);
            }
        }
        pMobile->m_pReadiedShield = 0;
        pMobile->SetTorchSlot(0);
    }
    switch (m_pBaseObject->m_kObjectType.Get()) {
    case OBJECT_TYPE_CREATURE:
        if (!((Actor*)m_pBaseObject)->GetCloneShared()) {
            ((CreatureInstance*)m_pBaseObject)->DetachShield(this);
            ((CreatureInstance*)m_pBaseObject)->DetachLight(this);
        }
        break;
    case OBJECT_TYPE_NPC: {
        Attachment* p = GetAttachment(ATTACHMENT_BODY_PART_MANAGER);
        if (p) ((BodyPartManager*)p->m_pData)->RemoveActiveBodyPart(2, 10, true, 0);
        if (pMobile && pMobile->m_cActorType == ACTOR_TYPE_PLAYER && this == pMobile->m_pReference) ((MobilePlayer*)pMobile)->m_pFirstPersonReference->UpdateShield();
        break;
    }
    }
    RemoveLightAttachment();
}

void Reference::RemoveAllAttachments() {
    RemoveNewOrientationAttachment();
    RemoveActorDataAttachment();
    RemoveActionAttachment();
    RemoveType7Attachment();
    RemoveVariablesAttachment();
    RemoveLeveledBaseAttachment();
    RemoveLockAttachment();
    RemoveLightAttachment();
    DeleteAttachedTravelDestination();
    RemoveAnimationDataAttachment();
    RemoveAnimationStateAttachment();
    RemoveBodyPartManagerAttachment();
}

void Reference::DetachWeaponNodes(bool bUpdateOffhand) {
    MobileActor* pMobile = (MobileActor*)GetAttachedMobileObject();
    if (!pMobile) return;
    switch (m_pBaseObject->m_kObjectType.Get()) {
    case OBJECT_TYPE_CREATURE:
        if (!((Actor*)m_pBaseObject)->GetCloneShared()) ((CreatureInstance*)m_pBaseObject)->DetachWeapon(this);
        break;
    case OBJECT_TYPE_NPC: {
        Attachment* p = GetAttachment(ATTACHMENT_BODY_PART_MANAGER);
        if (p) ((BodyPartManager*)p->m_pData)->RemoveThrownWeapon();
        if (pMobile->m_cActorType == ACTOR_TYPE_PLAYER && this == pMobile->m_pReference) ((MobilePlayer*)pMobile)->m_pFirstPersonReference->DetachWeaponNodes(true);
        break;
    }
    default:
        return;
    }
    pMobile->SetArrowBone(0);
    if (g_pDataHandler && !g_pDataHandler->m_pNonDynamicData->m_bUnknownB379 && bUpdateOffhand && !GetDeleted()) pMobile->UpdateOffhand();
}

// Sets the phase of every controller below pNode. Working name.
void SetControllerPhase(NiNode* pNode, float fPhase);   // 0x004735c0

void Reference::AttachWeaponNodes() {
    MobileActor* pMobile = (MobileActor*)GetAttachedMobileObject();
    Attachment* pBodyParts = GetAttachment(ATTACHMENT_BODY_PART_MANAGER);
    if (!pMobile) return;
    switch (m_pBaseObject->m_kObjectType.Get()) {
    case OBJECT_TYPE_CREATURE:
        ((CreatureInstance*)m_pBaseObject)->AttachWeapon(this);
        if (pMobile->m_pReadiedWeapon && pMobile->m_pReadiedWeapon->m_pObject) {
            int iType = ((Weapon*)pMobile->m_pReadiedWeapon->m_pObject)->m_cWeaponType;
            Attachment* pAnimation = GetAttachment(ATTACHMENT_ANIMATION);
            if (pAnimation && g_aiWeaponTypeSkills[iType] == 23) {   // Marksman
                float fTiming = ((AnimationData*)pAnimation->m_pData)->GetActionTiming(g_aucWeaponTypeAnimationGroups[iType], 0);
                SetControllerPhase(((CreatureInstance*)m_pBaseObject)->m_spWeaponNode, fTiming);
            }
        }
        break;
    case OBJECT_TYPE_NPC:
        if (pMobile->m_cActorType == ACTOR_TYPE_PLAYER && this == pMobile->m_pReference) ((MobilePlayer*)pMobile)->m_pFirstPersonReference->AttachWeaponNodes();
        if (pBodyParts && pMobile->m_pReadiedWeapon && pMobile->GetFlagWeaponDrawn()) ((BodyPartManager*)pBodyParts->m_pData)->ShowWeapon(pMobile->m_pReadiedWeapon->m_pObject);
        break;
    }
    pMobile->ResolveArrowBone();
    pMobile->UpdateOffhand();
}

// The local rotation from the orientation, or from the attached one, which can
// also be applied the other way round; an NPC's race scales it.
NiMatrix3 Reference::GetRotationMatrix(bool bReverse) {
    NiMatrix3 kResult(g_kIdentityMatrix);
    NiMatrix3 kRotation;
    NiPoint3* pPosition = GetPositionFromAttachment();
    if (pPosition && m_pBaseObject->m_kObjectType.Get() != OBJECT_TYPE_NPC
        && m_pBaseObject->m_kObjectType.Get() != OBJECT_TYPE_CREATURE) {
        // The attachment's orientation follows its position.
        kRotation.MakeXRotation(pPosition[1].x);
        if (bReverse) kResult = kRotation * kResult;
        else kResult = kResult * kRotation;
        kRotation.MakeYRotation(pPosition[1].y);
        if (bReverse) kResult = kRotation * kResult;
        else kResult = kResult * kRotation;
        kRotation.MakeZRotation(pPosition[1].z);
        if (bReverse) kResult = kRotation * kResult;
        else kResult = kResult * kRotation;
    } else {
        kRotation.MakeXRotation(m_kOrientation.x);
        kResult = kResult * kRotation;
        kRotation.MakeYRotation(m_kOrientation.y);
        kResult = kResult * kRotation;
        kRotation.MakeZRotation(m_kOrientation.z);
        kResult = kResult * kRotation;
    }
    if (m_pBaseObject->m_kObjectType.Get() == OBJECT_TYPE_NPC
        && (!g_pWorldController->GetMobilePlayer() || this != g_pWorldController->GetMobilePlayer()->m_pFirstPersonReference)) {
        NiMatrix3 kScale(g_kDefaultOrientation);
        Race* pRace = m_pBaseObject->GetRace();
        int iFemale = m_pBaseObject->IsFemale();
        // The parentheses decide when the second store happens.
        kScale.m_pEntry[1][1] = (kScale.m_pEntry[0][0] = pRace->GetWeightScale(iFemale));
        float fHeight = pRace->GetHeight(iFemale);
        kScale.m_pEntry[2][2] = fHeight;
        kResult = kResult * kScale;
    }
    return kResult;
}

NiMatrix3 Reference::GetAdjustedRotation(const NiMatrix3& kRotation, bool bInverse) {   // 0x004e86b0
    NiMatrix3 kResult(kRotation);
    ObjectTypeTag& kType = m_pBaseObject->m_kObjectType;
    if (kType.Get() == OBJECT_TYPE_NPC
        && (!g_pWorldController->GetMobilePlayer() || this != g_pWorldController->GetMobilePlayer()->m_pFirstPersonReference)) {
        NiMatrix3 kScale(g_kDefaultOrientation);
        Race* pRace = m_pBaseObject->GetRace();
        int iFemale = m_pBaseObject->IsFemale();
        float fHeight;
        // Both float casts keep VC6's height store within the multiply's argument setup.
        if (bInverse) {
            kScale.m_pEntry[1][1] = kScale.m_pEntry[0][0] = 1.0f / pRace->GetWeightScale(iFemale);
            fHeight = (float)(1.0f / pRace->GetHeight(iFemale));
        } else {
            kScale.m_pEntry[1][1] = (kScale.m_pEntry[0][0] = pRace->GetWeightScale(iFemale));
            fHeight = (float)(pRace->GetHeight(iFemale));
        }
        kScale.m_pEntry[2][2] = fHeight;
        kResult = kResult * kScale;
    }
    return kResult;
}

void Reference::ReleaseClone(Reference* pReference) {
    DetachWeaponNodes(true);
    UpdateShield();
    RemoveBodyPartManagerAttachment();
    Object::ReleaseClone(pReference);
}

// Shows another model where the present one is. With none, what belongs to the
// model goes too: the animations, what is carried and the lights.
void Reference::ResetVisualNode(NiNode* pNode) {   // 0x004e8810
    NiPoint3 kPosition;
    NiMatrix3 kRotation;
    kPosition = NiPoint3::ZERO;
    NiNode* pParent = 0;
    Attachment* pAnimation = GetAttachment(ATTACHMENT_ANIMATION);
    if (m_spSceneNode) {
        m_spSceneNode->DestroyWorldVertices();
        pParent = NODE_TRANSFORM(m_spSceneNode)->GetParent();
        if (pParent) {
            pParent->DetachChild(m_spSceneNode);
            kPosition = NODE_TRANSFORM(m_spSceneNode)->GetLocalPosition();
            kRotation = NODE_TRANSFORM(m_spSceneNode)->GetLocalRotation();
        }
        if (!pNode) {
            if (pAnimation) {
                if (!g_pDataHandler->m_pNonDynamicData->IsSavingOrLoading()) UpdateAnimationStateAttachment();
                if (GetAttachedMobileObject() && g_pWorldController->m_pMobManager) g_pWorldController->m_pMobManager->RemoveMob(this);
                DetachWeaponNodes(true);
                UpdateShield();
                RemoveAnimationDataAttachment();
                RemoveBodyPartManagerAttachment();
                m_kPosition = NODE_TRANSFORM(m_spSceneNode)->GetLocalPosition();
            }
            if (m_pBaseObject) m_pBaseObject->ReleaseClone(this);
        }
        m_spSceneNode = 0;
        Attachment* pLight = GetAttachment(ATTACHMENT_LIGHT);
        if (pLight) ((LightAttachmentData*)pLight->m_pData)->m_spLight = 0;
    }
    m_spSceneNode = pNode;
    if (!pNode) {
        m_spSceneCollisionRoot = 0;
        UI_RefreshConsoleForReference(this);
    }
    if (pNode) {
        if (!pParent) return;
        NODE_TRANSFORM(pNode)->SetLocalPosition(kPosition);
        NODE_TRANSFORM(pNode)->SetLocalRotation(kRotation);
        pParent->AttachChild(pNode, true);
        pNode->UpdateProperties();
        pNode->UpdateEffects();
        pNode->Update(0.0f, false, true);
        return;
    }
    // Only removing a model stops its sound. Keeping this check after the
    // replacement returns makes VC6 share the first exit with the parent check.
    if (g_pDataHandler && m_pBaseObject->GetSound()) g_pDataHandler->RemoveSound(m_pBaseObject->GetSound(), this);
}

void Reference::RemoveTravelDestinationAttachment() {
    Attachment* p = GetAttachment(ATTACHMENT_TRAVEL_DESTINATION);
    if (p) {
        delete (TravelDestination*)p->m_pData;
        RemoveAttachment(p);
    }
}

// The cell whose reference list holds this reference, or 0.
Cell* Reference::GetCell() {
    if (m_pOwningCollection) {
        Cell* pCell = m_pOwningCollection->m_pCell;
        if (pCell) return pCell;
    }
    return 0;
}

bool Reference::IsKeyReference() {
    if (m_pBaseObject && m_pBaseObject->m_kObjectType.Get() == OBJECT_TYPE_MISC_ITEM) {
        return ((Misc*)m_pBaseObject)->IsKey();
    }
    return false;
}

// Asks the base object for its model path and reloads the model from it.
bool Reference::ReloadModelFromBase() {
    return ReloadBaseModel(GetModelPath());
}

// Marks the reference modified and deleted, drops its visual node and clears
// its item data (working name).
void Reference::Delete() {
    SetObjectModified(true);
    SetDeleted(true);
    ResetVisualNode(0);
    ClearAttachedItemData();
}

// Sets the record, orientation and position from a placement (or clears the
// record when none is given), telling the old and new record about it.
void Reference::SetPlacement(ReferencePlacement* pPlacement) {
    ReferencePlacement* pOwn = GetPlacement();
    if (pOwn != pPlacement) {
        if (m_pBaseObject) {
            m_pBaseObject->VirtualSlot12C();
            if (m_spSceneNode) ResetVisualNode(0);
        }
        if (pPlacement) {
            m_pBaseObject = pPlacement->m_pBaseObject;
            m_kOrientation = pPlacement->m_kOrientation;
            m_kPosition = pPlacement->m_kPosition;
        } else {
            m_pBaseObject = 0;
        }
    }
    if (m_pBaseObject) {
        bool bDeleted = (m_uiObjectFlags >> 5) & 1;
        if (!bDeleted) m_pBaseObject->VirtualSlot128();
    }
}

// ---------------------------------------------------------------------------
// Reference::Activate and what it needs.

extern Game* g_pGame;
extern UI_ID g_idMenuInventory_count;                // 0x007d3966
extern UI_ID g_idMenuInventory_extra;                // 0x007d396c
extern UI_ID g_idMenuInventory_Object;               // 0x007d39c8
extern UI_ID g_idMenuInventory_Thing;                // 0x007d3a70
void UI_InventoryAddTile(int iUnknown, InventoryTile* pTile);   // 0x005cbcc0 (MWSE)
// Shows a tile's icon at the cursor, to be dropped somewhere. Working name.
void UI_AttachTileToCursor(InventoryTile* pTile, int iUnknown);   // 0x005d14f0
extern Reference* g_pBookReference;                  // 0x007d2b24: the book being read
extern Reference* g_pScrollReference;                // 0x007d5ef4: the scroll being read (working name)
// The marker the player last arrived at through a door. Working name.
extern NiPoint3 g_kLastTravelMarkerPosition;         // 0x007d1580
extern "C" __declspec(dllimport) unsigned long __stdcall timeGetTime();

void CellChange(Vector3 kPosition, Vector3 kOrientation, Cell* pCell, int iUnknown);   // 0x0045cef0
// The same, bringing the actors that follow the player along. Working name.
void CellChangeWithFollowers(Vector3 kPosition, Vector3 kOrientation, Cell* pCell);    // 0x0045c9b0
// Gives pVictim (0: the player) a chance to catch each disease pCarrier has.
// Working name, after its console line "Check Disease Transfer".
void CheckDiseaseTransfer(MobileActor* pCarrier, MobileActor* pVictim);                // 0x0056be30

// Functions whose original declarations differ from the shared headers'.
struct PlacementSource {
    ReferencePlacement* GetPlacement();              // 0x0045e5c0: Reference::GetPlacement, not inlined here
};
struct ActorTeleporter {
    void Teleport(Vector3 kPosition, float fDegrees, Cell* pCell, bool bUnknown);      // 0x0052bfc0: MobileActor::Teleport
};
class UI_MenuState {
public:
    bool IsInventoryMenuUsable();                    // 0x00596810: MenuController's
};
// Small getters. The original has them as functions too: they count towards
// the compiler's inlining budget, which decides what else is inlined.
static inline AudioController* GetAudioController() { return g_pWorldController->m_pAudioController; }
static inline unsigned char GetEffectsVolume() {
    return GetAudioController()->m_ucVolumeMaster * GetAudioController()->m_ucVolumeEffects / 250;
}
static inline bool IsPlayer(MobileActor* pMobile) {
    return (MobileActor*)g_pWorldController->GetMobilePlayer() == pMobile;
}
static inline int GetOwnerType(ItemData* pItemData) { return ((BaseObject*)pItemData->m_pOwner)->m_kObjectType.Get(); }
static inline Actor* GetPlayerNPC() { return g_pWorldController->GetMobilePlayer()->m_pNPCInstance; }
static inline LockData* GetLockData(Attachment* pLock) { return (LockData*)pLock->m_pData; }
static inline ProcessManager* GetProcessManager(MobManager* pMobManager) { return pMobManager->m_pProcessManager; }
static inline BaseObject* GetBaseNPC(NPCInstance* pInstance) { return (BaseObject*)pInstance->m_pNPC; }
static inline PropertyValue MakePropertyValue(int iValue) {
    PropertyValue kValue;
    kValue.m_iInteger = iValue;
    return kValue;
}

static inline Script* GetAttachedScript(Reference* pReference) {
    Attachment* p = pReference->GetAttachment(ATTACHMENT_VARIABLES);
    if (p) {
        ItemData* pItemData = (ItemData*)p->m_pData;
        if (pItemData) return (Script*)pItemData->m_pScript;
    }
    return 0;
}

static inline Vector3 GetNewOrientation(Reference* pReference) {
    NewOrientationAttachment* p = (NewOrientationAttachment*)pReference->GetAttachment(ATTACHMENT_NEW_ORIENTATION);
    if (!p) p = pReference->GetOrAddNewOrientationAttachment();
    return p->m_kOrientation;
}

#define GAME_SETTING_STRING(ID) ((const char*)g_pWorldController->GetGameSettingValue(ID))

#define PLAY_SOUND_AT(SOUND_ID, REFERENCE) \
    g_pDataHandler->AddSoundById(SOUND_ID, REFERENCE, 0, GetEffectsVolume(), 1.0f, 0)

#define PLAY_PLAYER_SOUND(SOUND_ID) PLAY_SOUND_AT(SOUND_ID, g_pWorldController->GetMobilePlayer()->GetReference())

// "You cannot do this as a werewolf."
#define SHOW_WEREWOLF_REFUSAL() { \
    const char* pcRefusal = GAME_SETTING_STRING(GMST_sWerewolfRefusal); \
    sprintf(pcBuffer, "%s", pcRefusal); \
    UI_ShowMessageBox(pcBuffer, 0, true); \
}

// One of three sounds, and the refusal.
#define REFUSE_WEREWOLF(SOUND_1, SOUND_2, SOUND_3) { \
    int iSound = rand() % 3; \
    if (iSound == 0) { \
        PLAY_PLAYER_SOUND(SOUND_1); \
    } else { \
        if (iSound == 1) { \
            PLAY_PLAYER_SOUND(SOUND_2); \
        } else { \
            PLAY_PLAYER_SOUND(SOUND_3); \
        } \
    } \
    SHOW_WEREWOLF_REFUSAL(); \
}

// Unlocks pLock when the activating NPC carries its key; the player is told.
#define TRY_KEY() \
    if (GetLockData(pLock) && (GetLockData(pLock)->m_iLocked & 1) && GetLockData(pLock)->m_pKey && pActivatorNPC && \
        pActivatorNPC->m_kInventory.Contains(((LockData*)pLock->m_pData)->m_pKey)) { \
        GetLockData(pLock)->m_iLocked &= ~1; \
        bUsedKey = true; \
        SetObjectModified(true); \
        g_pGame->ClearTarget(); \
        if (GetPlayerNPC() == pActivatorNPC) { \
            Object* pKey = GetLockData(pLock)->m_pKey; \
            sprintf(pcBuffer, "%s %s", pKey->GetName(), GAME_SETTING_STRING(GMST_sKeyUsed)); \
            UI_ShowMessageBox(pcBuffer, 0, true); \
        } \
    }

// Casts the trap's spell, with a 100% chance, on whoever set it off.
#define SPRING_TRAP(TRAP) \
    g_pWorldController->m_pMagicInstanceController->CastSpellByID(this, (TRAP)->GetObjectID(), 100.0f, pActivator)

// Using the key also disarms the trap.
#define DISARM_TRAP() { \
    pLockData->m_pTrap = 0; \
    SetObjectModified(true); \
    g_pGame->ClearTarget(); \
    PLAY_SOUND_AT("Disarm Trap", this); \
}

// What happens when pActivator uses this reference: books open, doors swing
// or lead somewhere, containers and corpses show their contents, people talk
// and items are picked up. A script that handles OnActivate takes the default
// action away (ACTION_FLAG_USE_ENABLED); then the activation is only noted
// for it. bUse is false when a book or scroll being read is taken instead.
//
// Original bug: the activator's animation state is read before the check that
// it has a mobile actor at all.
void Reference::Activate(Reference* pActivator, bool bUse) {
    if (!pActivator) return;
    Actor* pActivatorNPC = 0;
    MobileActor* pMobile = (MobileActor*)GetAttachedMobileObject();
    MobileActor* pActivatorMobile = (MobileActor*)pActivator->GetAttachedMobileObject();
    Attachment* pLock = GetAttachment(ATTACHMENT_LOCK);
    Attachment* pTravel = GetAttachment(ATTACHMENT_TRAVEL_DESTINATION);
    char* pcBuffer = g_kThreadSafeStringBuffer.Get();
    if (pActivatorMobile->IsDyingOrDeadAnim()) return;
    if (pActivatorMobile) {
        pActivatorMobile->RemoveInvisibility();
        if (pActivatorMobile->m_aiEffectAttributes[EFFECT_ATTRIBUTE_PARALYZE] > 0) return;
    }
    if (pActivator->m_pBaseObject->m_kObjectType.Get() == OBJECT_TYPE_NPC) {
        pActivatorNPC = (Actor*)pActivator->m_pBaseObject;
    }

    if (TestActionFlag(ACTION_FLAG_USE_ENABLED)) {
        bool bUsedKey = false;
        // The order of the cases is the original's: it shows in what the
        // compiler still inlined by the time it reached each of them.
        switch (m_pBaseObject->m_kObjectType.Get()) {
        case OBJECT_TYPE_CONTAINER:
            if (pActivatorMobile && pActivatorMobile->GetFlagWerewolf()) {
                if (!IsPlayer(pActivatorMobile)) return;
                if (rand() % 2 == 0) PLAY_PLAYER_SOUND("WolfContainer1");
                else PLAY_PLAYER_SOUND("WolfContainer2");
                SHOW_WEREWOLF_REFUSAL();
                return;
            }
            if (pLock) {
                TRY_KEY();
                if (GetLockData(pLock)->m_iLocked & 1) {
                    PLAY_SOUND_AT("LockedChest", this);
                    return;
                }
                LockData* pLockData = (LockData*)pLock->m_pData;
                if (pLockData && pLockData->m_pTrap) {
                    if (!bUsedKey) {
                        SPRING_TRAP(pLockData->m_pTrap);
                        GetLockData(pLock)->m_pTrap = 0;
                        SetObjectModified(true);
                        g_pGame->ClearTarget();
                        PLAY_SOUND_AT("Open Lock Fail", this);
                        return;
                    }
                    DISARM_TRAP();
                }
            }
            if (GetPlayerNPC() != pActivatorNPC) return;
            if (!((UI_MenuState*)g_pWorldController->m_pMenuController)->IsInventoryMenuUsable()) return;
            ((Actor*)m_pBaseObject)->InitializeReference(this);
            UI_RequestMenuModeOn(g_idMenuContents);
            UI_ShowContentsMenu(m_pBaseObject, this, 0, 0);
            return;

        case OBJECT_TYPE_DOOR: {
            if (pLock) {
                TRY_KEY();
                if (GetLockData(pLock)->m_iLocked & 1) {
                    PLAY_SOUND_AT("LockedDoor", this);
                    return;
                }
                LockData* pLockData = (LockData*)pLock->m_pData;
                if (pLockData && pLockData->m_pTrap) {
                    if (!bUsedKey) {
                        SPRING_TRAP(pLockData->m_pTrap);
                        GetLockData(pLock)->m_pTrap = 0;
                        g_pGame->ClearTarget();
                        PLAY_SOUND_AT("Open Lock Fail", this);
                        SetObjectModified(true);
                        return;
                    }
                    DISARM_TRAP();
                }
            }
            Sound* pOpenSound = ((Door*)m_pBaseObject)->m_pOpenSound;
            Sound* pCloseSound = ((Door*)m_pBaseObject)->m_pCloseSound;
            if (pTravel) {
                #define DESTINATION ((TravelDestination*)pTravel->m_pData)
                #define DESTINATION_PLACEMENT() ((PlacementSource*)DESTINATION->m_pMarker)->GetPlacement()
                g_pDataHandler->AddSound(pOpenSound, g_pWorldController->GetMobilePlayer()->GetReference(), 0,
                                         GetEffectsVolume(), 1.0f, false, 0);
                if (pActivatorMobile == (MobileActor*)g_pWorldController->GetMobilePlayer()) {
                    g_kLastTravelMarkerPosition = DESTINATION->m_pMarker->m_kPosition;
                    // The list holds the player too.
                    if (pActivatorMobile->GetFriendlyActorList()->m_uiCount > 1) {
                        CellChangeWithFollowers(DESTINATION_PLACEMENT()->m_kPosition,
                                                DESTINATION_PLACEMENT()->m_kOrientation, DESTINATION->m_pCell);
                    } else {
                        CellChange(DESTINATION_PLACEMENT()->m_kPosition, DESTINATION_PLACEMENT()->m_kOrientation,
                                   DESTINATION->m_pCell, 1);
                    }
                } else {
                    ((ActorTeleporter*)pActivatorMobile)->Teleport(
                        DESTINATION_PLACEMENT()->m_kPosition, DESTINATION->m_pMarker->m_kOrientation.z * 57.295776f,
                        DESTINATION->m_pCell, true);
                }
                #undef DESTINATION_PLACEMENT
                #undef DESTINATION
                return;
            }

            // A jammed door starts moving again, the way it was going.
            if (TestActionFlag(ACTION_FLAG_DOOR_JAMMED_CLOSING)) {
                ClearActionFlag(ACTION_FLAG_DOOR_JAMMED_CLOSING);
                SetActionFlag(ACTION_FLAG_DOOR_CLOSING);
            } else if (TestActionFlag(ACTION_FLAG_DOOR_JAMMED_OPENING)) {
                ClearActionFlag(ACTION_FLAG_DOOR_JAMMED_OPENING);
                SetActionFlag(ACTION_FLAG_DOOR_OPENING);
            }
            if (TestActionFlag(ACTION_FLAG_DOOR_JAMMED_CLOSING)) return;
            if (TestActionFlag(ACTION_FLAG_DOOR_JAMMED_OPENING)) return;
            // Turned away from where it was placed means it is open.
            if (!TestActionFlag(ACTION_FLAG_DOOR_CLOSING) &&
                (TestActionFlag(ACTION_FLAG_DOOR_OPENING) ||
                 fabs(m_kOrientation.z - GetNewOrientation(this).z) > (double)0.01f)) {
                if (pOpenSound) pOpenSound->Stop();
                g_pDataHandler->AddSound(pCloseSound, this, 0, GetEffectsVolume(), 1.0f, false, 0);
                ClearActionFlag(ACTION_FLAG_DOOR_OPENING);
                SetActionFlag(ACTION_FLAG_DOOR_CLOSING);
            } else {
                if (pCloseSound) pCloseSound->Stop();
                g_pDataHandler->AddSound(pOpenSound, this, 0, GetEffectsVolume(), 1.0f, false, 0);
                SetActionFlag(ACTION_FLAG_DOOR_OPENING);
                ClearActionFlag(ACTION_FLAG_DOOR_CLOSING);
                SetObjectModified(true);
            }
            return;
        }

        case OBJECT_TYPE_NPC:
            if (pActivatorMobile && pActivatorMobile->GetFlagWerewolf()) {
                if (!IsPlayer(pActivatorMobile)) return;
                REFUSE_WEREWOLF("WolfNPC1", "WolfNPC2", "WolfNPC3");
                return;
            }
            if (GetPlayerNPC() != pActivatorNPC) return;
            if (pMobile->IsDyingOrDeadAnim()) {
                CheckDiseaseTransfer(pMobile, 0);
                UI_RequestMenuModeOn(g_idMenuContents);
                UI_ShowContentsMenu(m_pBaseObject, this, pMobile, 0);
                return;
            }
            if (pMobile->m_kActionData.m_cAIBehaviorState == AI_BEHAVIOR_ATTACK && !pMobile->IsKnockedOut()) {
                UI_ShowMessageBox(GAME_SETTING_STRING(GMST_sActorInCombat), 0, true);
                return;
            }
            if (pMobile->GetActionWeightFight((MobileActor*)g_pWorldController->GetMobilePlayer()) != 0.0f) {
                UI_ShowMessageBox(GAME_SETTING_STRING(GMST_sActorInCombat), 0, true);
                return;
            }
            if (!((MobileActor*)g_pWorldController->GetMobilePlayer())->GetMovementBit(MOVEMENT_BIT_SNEAKING) && !pMobile->IsKnockedOut()) {
                pMobile->StartDialogue();
                return;
            }
            // Sneaking, or the victim is out cold: pick the pockets.
            CheckDiseaseTransfer(pMobile, 0);
            UI_RequestMenuModeOn(g_idMenuContents);
            UI_ShowContentsMenu(m_pBaseObject, this, pMobile, 1);
            return;

        case OBJECT_TYPE_CREATURE:
            if (pActivatorMobile && pActivatorMobile->GetFlagWerewolf()) {
                if (!IsPlayer(pActivatorMobile)) return;
                REFUSE_WEREWOLF("WolfCreature1", "WolfCreature2", "WolfCreature3");
                return;
            }
            if (GetPlayerNPC() != pActivatorNPC) return;
            if (pMobile->IsDyingOrDeadAnim()) {
                CheckDiseaseTransfer(pMobile, 0);
                UI_RequestMenuModeOn(g_idMenuContents);
                UI_ShowContentsMenu(m_pBaseObject, this, pMobile, 0);
                return;
            }
            if (pMobile->m_kActionData.m_cAIBehaviorState == AI_BEHAVIOR_ATTACK) {
                UI_ShowMessageBox(GAME_SETTING_STRING(GMST_sActorInCombat), 0, true);
                return;
            }
            pMobile->StartDialogue();
            // A companion with nothing to say shares its inventory.
            if (!UI_WasDialogMenuVisible() && GetAttachedScript(this)) {
                int iVariable;
                if (GetAttachedScript(this)->GetLocalVarIndexAndType("Companion", &iVariable) == 's' &&
                    GetScriptVariables()->m_psShortValues[iVariable] > 0) {
                    UI_ShowContentsMenu(m_pBaseObject, this, pMobile, 0);
                }
            }
            return;

        case OBJECT_TYPE_ACTIVATOR:
            if (pActivatorMobile && pActivatorMobile->GetFlagWerewolf()) {
                if (!IsPlayer(pActivatorMobile)) return;
                PLAY_PLAYER_SOUND("WolfActivator1");
                SHOW_WEREWOLF_REFUSAL();
                return;
            }
            // Using what belongs to someone else, such as a bed, is trespassing.
            if (GetPlayerNPC() == pActivatorNPC && GetAttachedItemData() && GetAttachedItemData()->m_pOwner) {
                NPCInstance* pPlayerBase = (NPCInstance*)((MobileActor*)g_pWorldController->GetMobilePlayer())->GetActorBase();
                ItemData* pItemData = GetAttachedItemData();
                bool bTrespass = false;
                if (GetOwnerType(pItemData) == OBJECT_TYPE_NPC &&
                    pItemData->m_pOwner != GetBaseNPC(pPlayerBase)) {
                    // An NPC's property may be used while its global variable is set.
                    GlobalVariable* pPermission = (GlobalVariable*)pItemData->m_pRequirement;
                    if (!pPermission || pPermission->m_fValue == 0.0f) bTrespass = true;
                } else if (GetOwnerType(pItemData) == OBJECT_TYPE_FACTION) {
                    // A faction's, by members of a high enough rank.
                    Faction* pFaction = (Faction*)pItemData->m_pOwner;
                    if (!pFaction || !pFaction->GetPlayerJoined() ||
                        (int)pItemData->m_pRequirement > pFaction->GetEffectivePlayerRank()) {
                        bTrespass = true;
                    }
                }
                if (bTrespass) {
                    ItemData* pOwned = GetAttachedItemData();
                    MobileActor* pPlayer = (MobileActor*)g_pWorldController->GetMobilePlayer();
                    CrimeEvent kCrime;
                    kCrime.m_pCriminal = pPlayer;
                    kCrime.m_fTimestamp = (float)timeGetTime();
                    kCrime.m_iType = CRIME_TYPE_TRESPASS;
                    *(NiPoint3*)kCrime.m_afPosition = *pPlayer->GetReferencePosition();
                    kCrime.m_strBountyKey = "trespass";
                    kCrime.m_pVictim = pPlayer;
                    if (GetOwnerType(pOwned) == OBJECT_TYPE_FACTION) {
                        kCrime.m_pVictimFaction = (Faction*)pOwned->m_pOwner;
                    } else if (pOwned->m_pOwner) {
                        kCrime.m_pVictimFaction = ((Object*)pOwned->m_pOwner)->GetFaction();
                    }
                    if (GetProcessManager(g_pWorldController->m_pMobManager)->DetectPresence(kCrime.m_pCriminal, true)) {
                        GetProcessManager(g_pWorldController->m_pMobManager)->CheckAlarmRadius(kCrime.m_pVictim, kCrime.m_pWitnesses);
                    }
                    if (kCrime.m_pWitnesses->m_uiCount) {
                        ((std::list<CrimeEvent>*)&pPlayer->m_kCommittedCrimes)->push_back(kCrime);
                    }
                }
            }
            m_pBaseObject->VirtualSlotF0();
            return;

        case OBJECT_TYPE_BOOK:
            if (pActivatorMobile && pActivatorMobile->GetFlagWerewolf()) {
                if (!IsPlayer(pActivatorMobile)) return;
                REFUSE_WEREWOLF("WolfItem1", "WolfItem2", "WolfItem3");
                return;
            }
            if (bUse == true) {
                if (!g_pWorldController->m_bFlagMenuMode) {
                    if (((Book*)m_pBaseObject)->m_iBookType) g_pScrollReference = this;
                    else g_pBookReference = this;
                }
                ((Book*)m_pBaseObject)->TeachSkill((MobilePlayer*)pActivatorMobile);
                return;
            }
            // Taken: the same as any other item.

        default: {
            if (!pActivatorMobile) return;
            if (pActivatorMobile->GetFlagWerewolf()) {
                if (!IsPlayer(pActivatorMobile)) return;
                REFUSE_WEREWOLF("WolfItem1", "WolfItem2", "WolfItem3");
                return;
            }
            int iCount = 1;
            if (GetPlayerNPC() == pActivatorNPC) {
                if (!((UI_MenuState*)g_pWorldController->m_pMenuController)->IsInventoryMenuUsable()) return;
                pActivatorMobile->PickUpItem(this, &iCount);
                g_pWorldController->PlayItemUpDownSound(m_pBaseObject, 0, 0);
                InventoryTile* pTile = new InventoryTile;
                pTile->SetFromReference(this, TILE_TYPE_INVENTORY, 0, iCount);
                pTile->m_uiFlags = 0;
                pTile->m_uiFlags ^= 1;
                g_pWorldController->m_pInventoryData->m_vecTiles.push_back(pTile);
                ClearAttachedItemData();
                if (pTile->GetItemData() && pTile->GetItemData()->m_pScript) {
                    int iVariable;
                    if (((Script*)pTile->GetItemData()->m_pScript)->GetLocalVarIndexAndType("OnPCAdd", &iVariable) == 's') {
                        pTile->GetItemData()->m_pVariables->m_psShortValues[iVariable] = 1;
                    }
                }
                if (g_pWorldController->m_bFlagMenuMode && bUse) {
                    // Picked up from the world with the inventory open.
                    UI_AttachTileToCursor(pTile, 0);
                    UI_UpdateInventoryWindowTitle();
                } else {
                    // AddTile hands back an older tile when the item joined its stack.
                    InventoryTile* pListed = g_pWorldController->m_pInventoryData->AddTile(pTile);
                    if (pListed && pListed == pTile) {
                        UI_InventoryAddTile(1, pTile);
                        UI_UpdateInventoryWindowTitle();
                    } else {
                        pTile = pListed;
                        Element* pElement = pListed->m_pElement;
                        Element* pMenu = UI_FindMenu(g_idMenuInventory);
                        pMenu->TimingUpdate();
                        if (pElement) {
                            Element* pCount = pElement->FindChild(g_idMenuInventory_count);
                            sprintf(pcBuffer, "%d", pTile->m_iCount);
                            if (pTile->m_iCount > 1 && pCount) {
                                pCount->SetTextString(std::string(pcBuffer));
                            } else if (pTile->m_iCount > 1) {
                                Element* pLabel = pElement->CreateLabel(g_idMenuInventory_count, pcBuffer, false, false);
                                pLabel->m_fAbsolutePositionAlignX = 1.0f;
                                pLabel->m_fAbsolutePositionAlignY = 1.0f;
                                // The label passes clicks and the tile's own properties on to its parent.
                                pLabel->SetProperty(UI_PROPERTY_CLICK, MakePropertyValue(UI_PROPERTY_INHERIT), UI_PROPERTY_TYPE_PROPERTY);
                                pLabel->SetProperty(UI_PROPERTY_HELP, MakePropertyValue(UI_PROPERTY_INHERIT), UI_PROPERTY_TYPE_PROPERTY);
                                pLabel->SetProperty((Property)(unsigned short)g_idMenuInventory_Thing, MakePropertyValue(UI_PROPERTY_INHERIT), UI_PROPERTY_TYPE_PROPERTY);
                                pLabel->SetProperty((Property)(unsigned short)g_idMenuInventory_extra, MakePropertyValue(UI_PROPERTY_INHERIT), UI_PROPERTY_TYPE_PROPERTY);
                                pLabel->SetProperty((Property)(unsigned short)g_idMenuInventory_Object, MakePropertyValue(UI_PROPERTY_INHERIT), UI_PROPERTY_TYPE_PROPERTY);
                                pLabel->SetProperty((Property)(unsigned short)g_idMenuInventory_count, MakePropertyValue(UI_PROPERTY_INHERIT), UI_PROPERTY_TYPE_PROPERTY);
                                pLabel->SetPaletteColour((UI_ID)UI_PROPERTY_COUNT_COLOR);
                            }
                            pMenu->PerformLayout(1);
                        }
                        UI_UpdateInventoryWindowTitle();
                    }
                }
            } else {
                pActivatorMobile->PickUpItem(this, &iCount);
            }

            // What a master or plugin file placed is only marked as deleted.
            // Anything else is freed, unless an activation is noted on it.
            if (!(m_uiObjectFlags & 1) && (!GetSourceMod() || GetSourceMod()->GetFlag20())) {
                if (TestActionFlag(ACTION_FLAG_ON_ACTIVATE)) SetDeleted(true);
                else delete this;
            } else {
                SetObjectModified(true);
                SetDeleted(true);
                ResetVisualNode(0);
                ClearAttachedItemData();
            }
            return;
        }
        }
    } else {
        if (pActivatorMobile && pActivatorMobile->GetFlagWerewolf() &&
            m_pBaseObject->m_kObjectType.Get() != OBJECT_TYPE_DOOR) {
            if (!IsPlayer(pActivatorMobile)) return;
            SHOW_WEREWOLF_REFUSAL();
            return;
        }
        SetActionFlag(ACTION_FLAG_ON_ACTIVATE);
        SetActionReference(pActivator);
    }
}

// The shared animations belong to the records.
static inline NonDynamicData* GetSharedRecords() { return g_pDataHandler->GetNonDynamicData(); }

struct AnimationAttachment : public Attachment {
    AnimationAttachment(AnimationData* pAnimation) throw() {
        m_iType = ATTACHMENT_ANIMATION;
        m_pNext = 0;
        m_pData = pAnimation;
    }
};

// Attaches pAnimation in place of the animation data the reference has.
static inline Attachment* SetAttachedAnimationData(Reference* pReference, AnimationData* pAnimation) {
    Attachment* p = pReference->GetAttachment(ATTACHMENT_ANIMATION);
    if (p) {
        delete (AnimationData*)p->m_pData;
        p->m_pData = pAnimation;
        return p;
    }
    p = new AnimationAttachment(pAnimation);
    pReference->AppendAttachment(p);
    return p;
}

#define ANIMATION_DATA(pAttachment) ((AnimationData*)(pAttachment)->m_pData)

static inline KeyframeDefinition* GetKeyframes(SceneObject* pObject) { return pObject->m_pKeyframes; }

static inline int GetGroupCount(SceneObject* pObject) {
    return pObject->m_pKeyframes ? pObject->m_pKeyframes->m_sGroupCount : 0;
}

static inline AnimationGroup* GetAnimationGroups(SceneObject* pObject) {
    return pObject->m_pKeyframes ? pObject->m_pKeyframes->m_pAnimationGroups : 0;
}

static inline bool GetFemale(Actor* pActor) { return pActor->m_uiActorFlags & 1; }

// Gives the reference new animation data: the keyframes of its own record, or
// those that people and the beast races share. The jumps and getters in the
// branch of the NPCs matter, see "Lessons from setting up animations" in docs/vc6-idioms.md.
void Reference::SetupAnimation() {
    RemoveAnimationDataAttachment();
    NiNode* pModel = AsNode(GetSceneGraphNode());
    Attachment* pAttachment = 0;
    int iFirstPerson = 0;
    Attachment* pBodyParts = GetAttachment(ATTACHMENT_BODY_PART_MANAGER);
    if (!pModel || GetDeleted()) return;

    NPCInstance* pNPC = (NPCInstance*)m_pBaseObject;
    CreatureInstance* pCreature = (CreatureInstance*)m_pBaseObject;
    MobileObject* pMobile = GetAttachedMobileObject();
    MobileActor* pActor = 0;
    if (pMobile && pMobile->IsActor()) pActor = (MobileActor*)pMobile;
    switch (m_pBaseObject->m_kObjectType.Get()) {
    case OBJECT_TYPE_ACTIVATOR:
    case OBJECT_TYPE_CONTAINER:
    case OBJECT_TYPE_DOOR:
    case OBJECT_TYPE_LIGHT: {
        SceneObject* pObject = (SceneObject*)m_pBaseObject;
        if (GetGroupCount(pObject)) {
            pAttachment = SetAttachedAnimationData(this, new AnimationData);
            if (ANIMATION_DATA(pAttachment)->SetActorNode(GetKeyframes(pObject), pModel, false, ANIM_LAYER_SPECIAL)) {
                ANIMATION_DATA(pAttachment)->MergeAnimGroups(GetAnimationGroups(pObject), ANIM_LAYER_SPECIAL);
            }
        }
        break;
    }
    case OBJECT_TYPE_CREATURE: {
        if (pCreature->m_uiActorFlags & CREATURE_FLAG_BIPED) {
            pAttachment = SetAttachedAnimationData(this, new AnimationData);
            if (ANIMATION_DATA(pAttachment)->SetActorNode(GetKeyframes(pCreature), pModel, true, ANIM_LAYER_SPECIAL)) {
                if (GetSharedRecords()->GetBaseSkeleton(0, 0)) {
                    if (ANIMATION_DATA(pAttachment)->SetLayerKeyframes(GetSharedRecords()->GetBaseAnimation(0, 0), ANIM_LAYER_MALE_BASE, true)) {
                        ANIMATION_DATA(pAttachment)->MergeAnimGroups(GetSharedRecords()->GetBaseAnimationGroups(0, 0), ANIM_LAYER_MALE_BASE);
                    }
                }
                ANIMATION_DATA(pAttachment)->MergeAnimGroups(GetAnimationGroups(pCreature), ANIM_LAYER_SPECIAL);
            }
            pCreature->AttachShield(this);
            pCreature->AttachWeapon(this);
            if (pActor) pActor->UpdateOffhand();
        } else if (GetGroupCount(pCreature)) {
            pAttachment = SetAttachedAnimationData(this, new AnimationData);
            if (ANIMATION_DATA(pAttachment)->SetActorNode(GetKeyframes(pCreature), pModel, false, ANIM_LAYER_SPECIAL)) {
                ANIMATION_DATA(pAttachment)->MergeAnimGroups(GetAnimationGroups(pCreature), ANIM_LAYER_SPECIAL);
            }
            pCreature->AttachShield(this);
            pCreature->AttachWeapon(this);
        } else {
            ReportWarning("Creature \"%s\" has no animation groups.\r\nMorrowind will crash!\r\n", m_pBaseObject->GetObjectID());
        }
        // A bow or crossbow stands still at the start of its animation.
        EquipmentStack* pStack = pCreature->GetEquippedWeapon();
        if (pStack) {
            int iWeaponType = ((Weapon*)pStack->m_pObject)->m_cWeaponType;
            if (pAttachment && g_aiWeaponTypeSkills[iWeaponType] == SKILL_MARKSMAN
                && ANIMATION_DATA(pAttachment)->HasAnimGroupLayer(g_aucWeaponTypeAnimationGroups[iWeaponType])) {
                float fPhase = ANIMATION_DATA(pAttachment)->GetActionTiming(g_aucWeaponTypeAnimationGroups[iWeaponType], 0);
                SetControllerPhase(pCreature->m_spWeaponNode, fPhase);
            }
        }
        break;
    }
    case OBJECT_TYPE_NPC: {
        if (!pBodyParts) break;
        bool bBeast = pNPC->GetRace()->GetBeast();
        if (pActor && pActor->GetFlagWerewolf()) bBeast = true;
        if (!_stricmp(pNPC->GetObjectID(), "Player1stPerson")) iFirstPerson = 1;
        if (pNPC->m_pKeyframes || GetSharedRecords()->GetBaseAnimation(0, iFirstPerson)) {
            const char* pcModel = pNPC->GetModelPath();
            const char* pcMale = GetSharedRecords()->GetBaseAnimationFile(0, iFirstPerson);
            const char* pcFemale = GetSharedRecords()->GetBaseAnimationFile(1, iFirstPerson);
            // Those whose body is not one of the shared models have keyframes of their own.
            if (iFirstPerson == 1) {
                if (pActor->GetFlagWerewolf()) goto own_keyframes;
                goto shared_keyframes;
            }
            if ((pcMale && pcModel && !_stricmp(pcMale, pcModel)) ||
                (pcFemale && pcModel && !_stricmp(pcFemale, pcModel)) ||
                (pcModel && !_stricmp(pcModel, "base_animKnA.nif"))) goto shared_keyframes;
            else goto own_keyframes;

        own_keyframes:
            ((BodyPartManager*)pBodyParts->m_pData)->RemoveAllLayers();
            pAttachment = SetAttachedAnimationData(this, new AnimationData);
            if (ANIMATION_DATA(pAttachment)->SetActorNode(GetKeyframes(pNPC), pModel, true, ANIM_LAYER_SPECIAL)) {
                if (bBeast) {
                    if (GetSharedRecords()->GetBaseBeastSkeleton(0)) {
                        if (ANIMATION_DATA(pAttachment)->SetLayerKeyframes(GetSharedRecords()->GetBaseBeastAnimation(0), ANIM_LAYER_MALE_BASE, true)) {
                            ANIMATION_DATA(pAttachment)->MergeAnimGroups(GetSharedRecords()->GetBaseBeastAnimationGroups(0), ANIM_LAYER_MALE_BASE);
                        }
                    }
                    if (!_stricmp("Argonian", pNPC->GetRace()->GetObjectID())) {
                        if (ANIMATION_DATA(pAttachment)->SetLayerKeyframes(GetSharedRecords()->GetBaseBeastAnimation(2), ANIM_LAYER_FEMALE_BASE, true)) {
                            ANIMATION_DATA(pAttachment)->MergeAnimGroups(GetSharedRecords()->GetBaseBeastAnimationGroups(2), ANIM_LAYER_FEMALE_BASE);
                        }
                    }
                } else {
                    if (GetSharedRecords()->GetBaseSkeleton(0, iFirstPerson)) {
                        if (ANIMATION_DATA(pAttachment)->SetLayerKeyframes(GetSharedRecords()->GetBaseAnimation(0, iFirstPerson), ANIM_LAYER_MALE_BASE, true)) {
                            ANIMATION_DATA(pAttachment)->MergeAnimGroups(GetSharedRecords()->GetBaseAnimationGroups(0, iFirstPerson), ANIM_LAYER_MALE_BASE);
                        }
                    }
                    if (GetSharedRecords()->GetBaseSkeleton(1, iFirstPerson) && GetFemale(pNPC)) {
                        if (ANIMATION_DATA(pAttachment)->SetLayerKeyframes(GetSharedRecords()->GetBaseAnimation(1, iFirstPerson), ANIM_LAYER_FEMALE_BASE, true)) {
                            ANIMATION_DATA(pAttachment)->MergeAnimGroups(GetSharedRecords()->GetBaseAnimationGroups(1, iFirstPerson), ANIM_LAYER_FEMALE_BASE);
                        }
                    }
                }
                ANIMATION_DATA(pAttachment)->MergeAnimGroups(GetAnimationGroups(pNPC), ANIM_LAYER_SPECIAL);
            }
            goto done;

        shared_keyframes:
            ((BodyPartManager*)pBodyParts->m_pData)->RemoveAllLayers();
            pAttachment = SetAttachedAnimationData(this, new AnimationData);
            if (bBeast) {
                if (iFirstPerson == 1) {
                    if (ANIMATION_DATA(pAttachment)->SetActorNode(GetSharedRecords()->GetBaseBeastAnimation(1), pModel, true, ANIM_LAYER_FEMALE_BASE)) {
                        if (ANIMATION_DATA(pAttachment)->SetLayerKeyframes(GetSharedRecords()->GetBaseAnimation(0, 1), ANIM_LAYER_MALE_BASE, true)) {
                            ANIMATION_DATA(pAttachment)->MergeAnimGroups(GetSharedRecords()->GetBaseAnimationGroups(0, 1), ANIM_LAYER_MALE_BASE);
                        }
                        ANIMATION_DATA(pAttachment)->MergeAnimGroups(GetSharedRecords()->GetBaseBeastAnimationGroups(1), ANIM_LAYER_FEMALE_BASE);
                    }
                } else {
                    if (GetSharedRecords()->GetBaseBeastSkeleton(0)) {
                        if (ANIMATION_DATA(pAttachment)->SetActorNode(GetSharedRecords()->GetBaseBeastAnimation(0), pModel, true, ANIM_LAYER_MALE_BASE)) {
                            ANIMATION_DATA(pAttachment)->MergeAnimGroups(GetSharedRecords()->GetBaseBeastAnimationGroups(0), ANIM_LAYER_MALE_BASE);
                        }
                    }
                    if (!_stricmp("Argonian", pNPC->GetRace()->GetObjectID())) {
                        if (ANIMATION_DATA(pAttachment)->SetLayerKeyframes(GetSharedRecords()->GetBaseBeastAnimation(2), ANIM_LAYER_FEMALE_BASE, true)) {
                            ANIMATION_DATA(pAttachment)->MergeAnimGroups(GetSharedRecords()->GetBaseBeastAnimationGroups(2), ANIM_LAYER_FEMALE_BASE);
                        }
                    }
                }
            } else {
                if (ANIMATION_DATA(pAttachment)->SetActorNode(GetSharedRecords()->GetBaseAnimation(0, iFirstPerson), pModel, true, ANIM_LAYER_MALE_BASE)) {
                    ANIMATION_DATA(pAttachment)->MergeAnimGroups(GetSharedRecords()->GetBaseAnimationGroups(0, iFirstPerson), ANIM_LAYER_MALE_BASE);
                    if (GetSharedRecords()->GetBaseSkeleton(1, iFirstPerson) && GetFemale(pNPC)) {
                        if (ANIMATION_DATA(pAttachment)->SetLayerKeyframes(GetSharedRecords()->GetBaseAnimation(1, iFirstPerson), ANIM_LAYER_FEMALE_BASE, true)) {
                            ANIMATION_DATA(pAttachment)->MergeAnimGroups(GetSharedRecords()->GetBaseAnimationGroups(1, iFirstPerson), ANIM_LAYER_FEMALE_BASE);
                        }
                    }
                }
            }
        done: ;
        }
        if (pAttachment) {
            ANIMATION_DATA(pAttachment)->Update(this, 0.0f, -1.0f, 0.0f, true);
            UpdateBipedParts();
        } else {
            ReportWarning("Animation problem with npc \"%s\".\r\nMorrowind will crash!\r\n", m_pBaseObject->GetObjectID());
        }
        break;
    }
    }

    AnimationStateAttachment* pState = (AnimationStateAttachment*)GetAttachment(ATTACHMENT_ANIMATION_STATE);
    if (pState && pAttachment) {
        ANIMATION_DATA(pAttachment)->m_ucNextAnimGroup = 0xFF;
        ANIMATION_DATA(pAttachment)->StartGroupAt(pState->m_cAnimGroup, -1, pState->m_fTiming, ANIM_PART_LOWER_BODY);
        ANIMATION_DATA(pAttachment)->StartGroupAt(pState->m_cAnimGroup, -1, pState->m_fTiming, ANIM_PART_UPPER_BODY);
        ANIMATION_DATA(pAttachment)->StartGroupAt(pState->m_cAnimGroup, -1, pState->m_fTiming, ANIM_PART_LEFT_ARM);
        m_spSceneNode->Update(pState->m_fTiming, true, true);
        RemoveAnimationStateAttachment();
    }
}
