// MobilePlayer::PayFineThief: what a thief who pays the fine gets for it.
#include <string.h>
#include <game/cell.h>
#include <game/data_handler.h>
#include <game/mobile.h>
#include <game/object.h>
#include <game/object_type.h>
#include <game/reference.h>
#include <game/ui.h>

MobileActor* UI_GetServiceActor();   // 0x005bfea0

static inline bool KeepsOwners(PhysicalObject* pObject) {
    return pObject->m_kObjectType.Get() == OBJECT_TYPE_CLOTHING || pObject->m_kObjectType.Get() == OBJECT_TYPE_LOCKPICK
        || pObject->m_kObjectType.Get() == OBJECT_TYPE_PROBE
        || (pObject->m_kObjectType.Get() == OBJECT_TYPE_MISC_ITEM && strcmp(pObject->GetObjectID(), "gold_001"))
        || pObject->m_kObjectType.Get() == OBJECT_TYPE_REPAIR_TOOL || pObject->m_kObjectType.Get() == OBJECT_TYPE_LIGHT;
}

// Forgets that things of some kinds were stolen from the owner concerned: the
// one of the object offered in the barter menu, or whoever the actor being
// spoken to says was robbed. Weapons, armour, books and the rest stay stolen.
// Original bug: the first case compares the owner with +0x6C of the player's
// mobile, which is part of its last movement. The NPC is at +0x6C of an
// NPCInstance.
void MobilePlayer::PayFineThief() {   // 0x0056b3a0
    EndCombatWithPlayer();
    PhysicalObject* pStolen = (PhysicalObject*)UI_GetBarterStolenObject();
    BaseObject* pOwner = (BaseObject*)UI_GetBarterNpcStolenFrom();
    ReferenceList* pObjects = g_pDataHandler->m_pNonDynamicData->m_pObjects;
    if (pStolen && pOwner && pOwner == *(BaseObject**)&m_afThisFrameDeltaPosition[1]) {
        pStolen->RemoveStolenFlag(pOwner);
        for (PhysicalObject* p = (PhysicalObject*)pObjects->GetHead(); p; p = (PhysicalObject*)pObjects->GetNext((Reference*)p)) {
            if (KeepsOwners(p)) p->RemoveStolenFlag(pOwner);
        }
        UI_ClearBarterNpcStolenFrom();
        UI_ClearBarterStolenObject();
    } else if (UI_GetServiceActor() && UI_GetServiceActor()->m_kActionData.m_pStolenFromFactionOrNPC) {
        UI_GetServiceActor();
        for (PhysicalObject* p = (PhysicalObject*)pObjects->GetHead(); p; p = (PhysicalObject*)pObjects->GetNext((Reference*)p)) {
            if (KeepsOwners(p)) p->RemoveStolenFlag(UI_GetServiceActor()->m_kActionData.m_pStolenFromFactionOrNPC);
        }
    }
}
