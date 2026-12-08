// Equipment entries while they still hold inventory positions.
#include <game/actor.h>

void Actor::RemoveEquipmentIndex(int iIndex) {
    IteratedList* pList = &m_kEquipment;
    if (pList) {
        for (IteratedList::Node* pNode = pList->GetFirst(); pNode; pNode = pList->GetNext()) {
            EquipmentStack* pStack = (EquipmentStack*)pNode->m_pData;
            if (pStack) {
                if ((int)pStack->m_pObject == iIndex) {
                    delete pStack;
                    pList->RemoveNode(pNode);
                } else if ((int)pStack->m_pObject > iIndex) {
                    pStack->m_pObject = (BaseObject*)((int)pStack->m_pObject - 1);
                }
            }
        }
    }
}
