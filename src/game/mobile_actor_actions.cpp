// MobileActor: the animation controller, equipping and the death script hook.
#include <game/mobile.h>
#include <game/actor.h>
#include <game/reference.h>
#include <game/ui.h>

void MobileActor::SetAnimationController(ActorAnimationController* pController) {
    if (m_pActorAnimationController) {
        delete m_pActorAnimationController;
        m_pActorAnimationController = 0;
    }
    m_pActorAnimationController = pController;
}

static inline Actor* ActorOf(MobileActor* pMobile) {
    if (!pMobile->m_pReference) return 0;
    return (Actor*)pMobile->m_pReference->m_pBaseObject;
}

EquipmentStack* MobileActor::AddAndEquipItem(BaseObject* pObject, ItemData* pItemData, int iCount) {
    ActorOf(this)->m_kInventory.AddItem(this, pObject, iCount, false, &pItemData);
    EquipmentStack* pStack = 0;
    ActorOf(this)->EquipItem(pObject, pItemData, &pStack, this);
    if (m_cActorType == 2) UI_AddInventoryTile(pObject, pItemData, iCount);
    return pStack;
}

void MobileActor::FUN_0052d360(int iUnknown) {
    if (!m_pReference) return;
    Actor* pActor = (Actor*)m_pReference->m_pBaseObject;
    if (pActor && pActor->IsActorInstance()) pActor->VirtualSlot17C(iUnknown, m_pReference);
}
