// Giving an actor something.
#include <game/actor.h>
#include <game/reference.h>

static inline Reference* GetReference(Actor* pActor) { return (Reference*)pActor->m_pReferenceToThis; }

int Actor::AddToInventory(BaseObject* pObject, int iCount, int iUnknown) {   // 0x004957f0
    int iAdded = 0;
    if (IsActorInstance()) {
        if (GetReference(this)) {
            if (pObject->m_kObjectType.Get() == 'RFER') {
                m_kInventory.AddItemByReference((MobileActor*)GetReference(this)->GetAttachedMobileObject(),
                                                (Reference*)pObject, &iCount);
                iAdded = iCount;
            } else {
                iAdded = m_kInventory.AddItemCount((MobileActor*)GetReference(this)->GetAttachedMobileObject(),
                                                   pObject, iCount, iUnknown);
            }
        }
    } else if (pObject->m_kObjectType.Get() == 'RFER') {
        m_kInventory.AddItemByReference(0, (Reference*)pObject, &iCount);
        iAdded = iCount;
    } else {
        iAdded = m_kInventory.AddItemCount(0, pObject, iCount, iUnknown);
    }
    if (iAdded) SetObjectModified(true);
    return iAdded;
}
