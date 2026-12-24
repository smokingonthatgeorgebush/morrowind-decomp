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
#include <game/race.h>
#include <game/actor.h>
#include <game/armor.h>
#include <game/script.h>

Reference::Reference() {
    memset(&m_pBaseObject, 0, 0x1C);   // base object, orientation, position
    m_pAttachments = 0;
    m_kObjectType.m_iType = 0x52464552;   // REFR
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
    ActionAttachment* p = (ActionAttachment*)GetAttachment(ATTACHMENT_ACTION);
    unsigned int uiFlags = p ? p->m_uiFlags : 1;
    return (uiFlags & uiFlag) ? true : false;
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
        case 0x50414557:  // WEAP
        case 0x41455243:  // CREA
        case 0x4f4d4d41:  // AMMO
        case 0x5f43504e:  // NPC_
            break;
        default:
            ReportWarning(DAT_007a874c, m_pBaseObject->GetObjectID());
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

// NOT MATCHING YET (0x004e5770): identical body except the inlined
// RemoveAttachment; the original pushes esi at the inline and loads the
// attachment type before the search's null test, ours pushes esi in the
// prologue. Fixing RemoveAttachment's register shape may fix this too.
// Sets (or, with a null mobile, removes) the actor data attachment. Only
// actor-like base objects may carry one; the others report a warning.
MobileObject* Reference::SetMobile(MobileObject* pMobile) {
    if (m_pBaseObject && pMobile) {
        switch (m_pBaseObject->m_kObjectType.Get()) {
        case 0x50414557:  // WEAP
        case 0x41455243:  // CREA
        case 0x4f4d4d41:  // AMMO
        case 0x5f43504e:  // NPC_
            break;
        default:
            ReportWarning(DAT_007a874c, m_pBaseObject->GetObjectID());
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
    if ((iType == 0x41455243 /* CREA */ || iType == 0x4356454C /* LEVC */ || iType == 0x5F43504E /* NPC_ */) && p) {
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

// NOT MATCHING YET (0x004e4da0): only the inlined IsActiveInline differs. The
// original keeps the active flag in cl and tests it again after the disabled
// check; VC6 here jumps straight to the return and spills the flag (the
// early-return "is active" spill family). The inlining already matches: the
// first lookup is a direct GetAttachment, and the four GetAnimationData sites
// leave the second lookup's GetAttachment a call. Tried: a bool local, one
// combined condition, nested ifs with a goto.
void Reference::UpdateAnimationStateAttachment() {
    Attachment* pAnimation = GetAttachment(ATTACHMENT_ANIMATION);
    if (!pAnimation) return;
    switch (m_pBaseObject->m_kObjectType.Get()) {
    case 0x41455243:   // CREA
    case 0x5F43504E:   // NPC_
        {
            Attachment* pActorData = GetAttachment(ATTACHMENT_ACTOR_DATA);
            if (!pActorData || !pActorData->m_pData) return;
        }
        if (!GetAttachedMobileObject()->GetFlagBit28()) {
            if (!((MobileActor*)GetAttachedMobileObject())->IsActiveInline()) return;
            // The original tests only the low byte of the result.
            if (!(unsigned char)((MobileActor*)GetAttachedMobileObject())->IsAttackingOrCasting()) return;
        }
        break;
    case 0x49544341:   // ACTI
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
            ((Actor*)m_pBaseObject)->m_kInventory.FUN_0049a4c0(this);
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
            if (m_pBaseObject->m_kObjectType.Get() == 0x4356454C /* LEVC */) ((Reference*)p->m_pData)->SetLeveledBaseReference(0, true);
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
    case 0x41455243:   // CREA
        if (pMobile->m_pReadiedShield) {
            ((CreatureInstance*)pBase)->FUN_0049eb30(this);
        } else if (pMobile->m_pTorchSlot) {
            ((CreatureInstance*)pBase)->FUN_0049ec70(this);
            if (pMobile->GetReference()->GetAttachedLightData()) {
                pMobile->GetReference()->GetAttachedAnimationData()->UpdateTextKeys(0);
                g_pDataHandler->SetDynamicLightingForReference(pMobile->GetReference());
            }
        }
        break;
    case 0x5F43504E:   // NPC_
        if (pMobile->m_cActorType == 2 && this == pMobile->GetReference()) ((MobilePlayer*)pMobile)->m_pFirstPersonReference->UpdateEquippedModel();
        if (pBodyParts) {
            EquipmentStack* pShield = pMobile->m_pReadiedShield;
            if (pShield) {
                ((BodyPartManager*)pBodyParts->m_pData)->FUN_00473650(pShield->m_pObject, ((Armor*)pShield->m_pObject)->GetPartBodyPart(pBase->IsFemale(), 0));
            } else if (pMobile->m_pTorchSlot) {
                ((BodyPartManager*)pBodyParts->m_pData)->FUN_00473970(pMobile->m_pTorchSlot->m_pObject);
                if (pMobile->GetReference()->GetAttachedLightData()) {
                    pMobile->GetReference()->GetAttachedAnimationData()->UpdateTextKeys(0);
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
    case 0x41455243:   // CREA
        if (!((Actor*)m_pBaseObject)->GetCloneShared()) {
            ((CreatureInstance*)m_pBaseObject)->DetachEffectNode(this);
            ((CreatureInstance*)m_pBaseObject)->FUN_0049eed0(this);
        }
        break;
    case 0x5F43504E: { // NPC_
        Attachment* p = GetAttachment(ATTACHMENT_BODY_PART_MANAGER);
        if (p) ((BodyPartManager*)p->m_pData)->RemoveActiveBodyPart(2, 10, true, 0);
        if (pMobile && pMobile->m_cActorType == 2 && this == pMobile->m_pReference) ((MobilePlayer*)pMobile)->m_pFirstPersonReference->UpdateShield();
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
    case 0x41455243:   // CREA
        if (!((Actor*)m_pBaseObject)->GetCloneShared()) ((CreatureInstance*)m_pBaseObject)->DetachSoundNode(this);
        break;
    case 0x5F43504E: { // NPC_
        Attachment* p = GetAttachment(ATTACHMENT_BODY_PART_MANAGER);
        if (p) ((BodyPartManager*)p->m_pData)->RemoveThrownWeapon();
        if (pMobile->m_cActorType == 2 && this == pMobile->m_pReference) ((MobilePlayer*)pMobile)->m_pFirstPersonReference->DetachWeaponNodes(true);
        break;
    }
    default:
        return;
    }
    pMobile->SetArrowBone(0);
    if (g_pDataHandler && !g_pDataHandler->m_pNonDynamicData->m_bUnknownB379 && bUpdateOffhand && !GetDeleted()) pMobile->UpdateOffhand();
}

// Sets a creature's ranged-weapon node from the animation timing (working name).
void FUN_004735c0(NiRefObject* pNode, float fTiming);   // 0x004735c0

void Reference::AttachWeaponNodes() {
    MobileActor* pMobile = (MobileActor*)GetAttachedMobileObject();
    Attachment* pBodyParts = GetAttachment(ATTACHMENT_BODY_PART_MANAGER);
    if (!pMobile) return;
    switch (m_pBaseObject->m_kObjectType.Get()) {
    case 0x41455243:   // CREA
        ((CreatureInstance*)m_pBaseObject)->FUN_0049ea60(this);
        if (pMobile->m_pReadiedWeapon && pMobile->m_pReadiedWeapon->m_pObject) {
            int iType = ((Weapon*)pMobile->m_pReadiedWeapon->m_pObject)->m_cWeaponType;
            Attachment* pAnimation = GetAttachment(ATTACHMENT_ANIMATION);
            if (pAnimation && g_aiWeaponTypeSkills[iType] == 23) {   // Marksman
                float fTiming = ((AnimationData*)pAnimation->m_pData)->GetActionTiming(g_aucWeaponTypeAnimationGroups[iType], 0);
                FUN_004735c0(((CreatureInstance*)m_pBaseObject)->m_sp74, fTiming);
            }
        }
        break;
    case 0x5F43504E:   // NPC_
        if (pMobile->m_cActorType == 2 && this == pMobile->m_pReference) ((MobilePlayer*)pMobile)->m_pFirstPersonReference->AttachWeaponNodes();
        if (pBodyParts && pMobile->m_pReadiedWeapon && pMobile->GetFlagWeaponDrawn()) ((BodyPartManager*)pBodyParts->m_pData)->FUN_00473170(pMobile->m_pReadiedWeapon->m_pObject);
        break;
    }
    pMobile->ResolveArrowBone();
    pMobile->UpdateOffhand();
}

// NOT MATCHING YET (0x004e8450): one x87 store is scheduled differently. The
// original stores entry [1][1] (fstp) before pushing iFemale for GetHeight;
// VC6 here pushes first. The height local already puts the [2][2] store after
// the operator* pushes, as in the original. Tried: both chain orders, a weight
// local (chained and separate), [1][1] copied from [0][0], both values in
// locals (spills), and a second IsFemale call. GetAdjustedRotation has the
// same pattern.
NiMatrix3 Reference::GetRotationMatrix(bool bReverse) {
    NiMatrix3 kResult(g_kIdentityMatrix);
    NiMatrix3 kRotation;
    NiPoint3* pPosition = GetPositionFromAttachment();
    if (pPosition && m_pBaseObject->m_kObjectType.Get() != 0x5F43504E /* NPC_ */
        && m_pBaseObject->m_kObjectType.Get() != 0x41455243 /* CREA */) {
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
    if (m_pBaseObject->m_kObjectType.Get() == 0x5F43504E /* NPC_ */
        && (!g_pWorldController->GetMobilePlayer() || this != g_pWorldController->GetMobilePlayer()->m_pFirstPersonReference)) {
        NiMatrix3 kScale(g_kDefaultOrientation);
        Race* pRace = m_pBaseObject->GetRace();
        int iFemale = m_pBaseObject->IsFemale();
        kScale.m_pEntry[1][1] = kScale.m_pEntry[0][0] = pRace->GetWeightScale(iFemale);
        float fHeight = pRace->GetHeight(iFemale);
        kScale.m_pEntry[2][2] = fHeight;
        kResult = kResult * kScale;
    }
    return kResult;
}

// NOT MATCHING YET (0x004e86b0): same instructions, but the original keeps this
// in esi (reused for iFemale) and the race in edi; ours swaps the two, and the
// height's fstp lands before the first argument push. Tried: ternaries on
// bInverse, float locals, the locals declared first (either order), a nested
// if with an early return, GetBaseObject(), and a base-object local (right
// registers, but it caches the base pointer the original reloads).
NiMatrix3 Reference::GetAdjustedRotation(const NiMatrix3& kRotation, bool bInverse) {
    NiMatrix3 kResult(kRotation);
    if (m_pBaseObject->m_kObjectType.Get() == 0x5F43504E /* NPC_ */
        && (!g_pWorldController->GetMobilePlayer() || this != g_pWorldController->GetMobilePlayer()->m_pFirstPersonReference)) {
        NiMatrix3 kScale(g_kDefaultOrientation);
        Race* pRace = m_pBaseObject->GetRace();
        int iFemale = m_pBaseObject->IsFemale();
        float fHeight;
        if (bInverse) {
            kScale.m_pEntry[1][1] = kScale.m_pEntry[0][0] = 1.0f / pRace->GetWeightScale(iFemale);
            fHeight = 1.0f / pRace->GetHeight(iFemale);
        } else {
            kScale.m_pEntry[1][1] = kScale.m_pEntry[0][0] = pRace->GetWeightScale(iFemale);
            fHeight = pRace->GetHeight(iFemale);
        }
        kScale.m_pEntry[2][2] = fHeight;
        kResult = kResult * kScale;
    }
    return kResult;
}

void Reference::ReleaseClone(int iUnused) {
    DetachWeaponNodes(true);
    UpdateShield();
    RemoveBodyPartManagerAttachment();
    Object::ReleaseClone(iUnused);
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
    if (m_pBaseObject && m_pBaseObject->m_kObjectType.Get() == 0x4353494D) {   // 'MISC'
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
    ResetVisualNode(false);
    ClearAttachedItemData();
}

// NOT MATCHING YET (0x004e5410): the scalar deleting destructor of ItemData
// (frees the script variables, forgets the item data, deletes this when bit 0
// of the flags is set). Everything matches except that ours keeps `this` in
// esi and the variables pointer in edi, the original the other way round.
// Tried: calling ~ItemData(), spelling its body out, and copying `this` into a
// local first.

// Sets the record, orientation and position from a placement (or clears the
// record when none is given), telling the old and new record about it.
void Reference::SetPlacement(ReferencePlacement* pPlacement) {
    ReferencePlacement* pOwn = GetPlacement();
    if (pOwn != pPlacement) {
        if (m_pBaseObject) {
            m_pBaseObject->VirtualSlot12C();
            if (m_spSceneNode) ResetVisualNode(false);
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
