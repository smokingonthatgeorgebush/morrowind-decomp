// Giving an actor something.
#include <game/actor.h>
#include <game/reference.h>

// NOT MATCHING YET (0x004957f0): ours loads the reference into ecx after the
// arguments in the count branches, where the original loads it first (3 bytes
// longer). A local for the reference and an inline getter did not match.
int Actor::AddToInventory(BaseObject* pObject, int iCount, int iUnknown) {
    int iAdded = 0;
    if (IsActorInstance()) {
        if (m_pReferenceToThis) {
            if (pObject->m_kObjectType.Get() == 'RFER') {
                m_kInventory.AddItemByReference((MobileActor*)((Reference*)m_pReferenceToThis)->GetAttachedMobileObject(),
                                                (Reference*)pObject, &iCount);
                iAdded = iCount;
            } else {
                iAdded = m_kInventory.AddItemCount((MobileActor*)((Reference*)m_pReferenceToThis)->GetAttachedMobileObject(),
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
