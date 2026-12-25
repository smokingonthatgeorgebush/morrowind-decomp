// Whether a reference passes one of the detection filters. Function names are
// working names.
#include <game/actor.h>
#include <game/mobile.h>
#include <game/object.h>
#include <game/reference.h>

static inline bool UI_Bit(unsigned int uiValue, int iBit) {
    return (uiValue >> iBit) & 1;
}

static inline bool UI_ObjectFlag(Reference* pReference, int iBit) {
    return (pReference->m_uiObjectFlags >> iBit) & 1;
}

static inline MobileActor* UI_MobileActorOf(Reference* pReference) {
    return (MobileActor*)pReference->GetAttachedMobileObject();
}

// NOT MATCHING YET (0x005ecff0): the original reads the inventory flag byte into
// ebx and shifts all 32 bits; every form tried shifts the byte (408 bytes against
// 413).
bool __cdecl UI_ReferenceMatchesDetect(Reference* pReference, int iFilter) {   // 0x005ecff0
    if (UI_ObjectFlag(pReference, 11) || UI_ObjectFlag(pReference, 5)) return false;
    bool bMatch = false;
    {
        switch (iFilter) {
        case 'HCNE':
            bMatch = ((Object*)pReference->m_pBaseObject)->GetEnchantment() != 0;
            if (!bMatch) {
                Actor* pActor;
                if ((pReference->m_pBaseObject->m_kObjectType.Get() == 'AERC'
                        || pReference->m_pBaseObject->m_kObjectType.Get() == '_CPN')
                    && UI_MobileActorOf(pReference)) {
                    pActor = UI_MobileActorOf(pReference)->GetActorBase();
                } else if (pReference->m_pBaseObject->m_kObjectType.Get() == 'TNOC') {
                    pActor = (Actor*)pReference->m_pBaseObject;
                } else {
                    break;
                }
                Inventory* pInventory = &pActor->m_kInventory;
                if (pInventory) bMatch = UI_Bit(pInventory->m_ucFlags, 1);
            }
            break;
        case 'KCOL':
            bMatch = pReference->IsKeyReference();
            if (!bMatch) {
                Actor* pActor;
                if ((pReference->m_pBaseObject->m_kObjectType.Get() == 'AERC'
                        || pReference->m_pBaseObject->m_kObjectType.Get() == '_CPN')
                    && UI_MobileActorOf(pReference)) {
                    pActor = UI_MobileActorOf(pReference)->GetActorBase();
                } else if (pReference->m_pBaseObject->m_kObjectType.Get() == 'TNOC') {
                    pActor = (Actor*)pReference->m_pBaseObject;
                } else {
                    break;
                }
                Inventory* pInventory = &pActor->m_kInventory;
                if (pInventory) bMatch = UI_Bit(pInventory->m_ucFlags, 2);
            }
            break;
        case 'AERC':
        case '_CPN':
            bMatch = pReference->m_pBaseObject->m_kObjectType.Get() == iFilter;
            if (bMatch && UI_MobileActorOf(pReference)) {
                if (UI_MobileActorOf(pReference)->m_kActionData.m_ucAnimStateAttack == ATTACK_STATE_DEAD) bMatch = false;
            }
            break;
        }
    }
    return bMatch;
}
