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
#include <game/reference.h>
#include <game/ui.h>
#include <game/world_controller.h>
#include <ni/NiNode.h>
#include <ni/NiPoint3.h>
#include <stdlib.h>
#include <string.h>
#include <game/data_handler.h>
#include <game/actor.h>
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

// NOT MATCHING YET (0x004e4c10): right shape; the original keeps the
// attachment in edi and its type in esi (ours swaps them). The local for the
// type does not change this here, but the inlined copies need it.
void Reference::RemoveAttachment(Attachment* pAttachment) {
    int iType = pAttachment->m_iType;
    Attachment* pPrev = 0;
    for (Attachment* p = m_pAttachments; p; p = p->m_pNext) {
        if (p->m_iType == iType) {
            if (pPrev) {
                pPrev->m_pNext = pAttachment->m_pNext;
                delete pAttachment;
                return;
            }
            break;
        }
        pPrev = p;
    }
    m_pAttachments = pAttachment->m_pNext;
    delete pAttachment;
}

// NOT MATCHING YET (0x004e50f0): inlines RemoveAttachment; the original saves
// edi only on the found path and loads the type before the loop. Also tried
// `#include <new>` (the exception-state idiom): 121 bytes against 120, no
// closer.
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
        NiLight* pLight = ((LightAttachmentData*)p->m_pData)->m_pLight;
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

// NOT MATCHING YET (0x004e4f50): inlines RemoveAttachment; the original
// pushes edi only once the attachment is found (ours on entry), like
// DeleteDynamicLightAttachment.
void Reference::RemoveAnimationStateAttachment() {
    Attachment* p = GetAttachment(ATTACHMENT_ANIMATION_STATE);
    if (p) RemoveAttachment(p);
}

AnimationStateAttachment* Reference::AddAnimationStateAttachment() {
    AnimationStateAttachment* p = new AnimationStateAttachment;
    AppendAttachment((Attachment*)p);
    return p;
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
// NOT MATCHING YET (0x004e7d70): the original loads x then y onto the FPU stack
// before fetching the data handler. Tried: a marker local and inline helpers
// taking floats, float references or the point.
bool ResolveTravelDestination(TravelDestination* pDestination) {
    if (pDestination && pDestination->m_pMarker) {
        if (pDestination->m_pcCellName) {
            pDestination->m_pCell = g_pDataHandler->m_pNonDynamicData->GetCellByName(pDestination->m_pcCellName);
            free(pDestination->m_pcCellName);
            pDestination->m_pcCellName = 0;
        } else {
            pDestination->m_pCell = g_pDataHandler->m_pNonDynamicData->GetCellByGrid(
                (int)pDestination->m_pMarker->m_kPosition.x >> 13, (int)pDestination->m_pMarker->m_kPosition.y >> 13);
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

// NOT MATCHING YET (0x004e7890): ours saves edi in the prologue; the original
// only on the found path (2 bytes longer).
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
        Attachment* pAttachment = GetAttachment(ATTACHMENT_TRAVEL_DESTINATION);
        if (pAttachment) {
            delete (TravelDestination*)pAttachment->m_pData;
            RemoveAttachment(pAttachment);
        }
    }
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

// NOT MATCHING YET (0x004e4c60): ours saves edi in the prologue; the original
// only on the found path (1 byte longer).
void Reference::RemoveAnimationDataAttachment() {
    Attachment* p = GetAttachment(ATTACHMENT_ANIMATION);
    if (p) {
        delete (AnimationData*)p->m_pData;
        RemoveAttachment(p);
    }
}

// NOT MATCHING YET (0x004e5040): as 0x004e4c60.
void Reference::RemoveBodyPartManagerAttachment() {
    Attachment* p = GetAttachment(ATTACHMENT_BODY_PART_MANAGER);
    if (p) {
        delete (BodyPartManager*)p->m_pData;
        RemoveAttachment(p);
    }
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
