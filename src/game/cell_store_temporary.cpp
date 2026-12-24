// Cell::StoreTemporaryRefs: what was put down in a cell goes to the list that is
// saved. Working name.
#include <game/actor.h>
#include <game/cell.h>
#include <game/container.h>
#include <game/item_data.h>
#include <game/reference.h>
#include <game/static.h>

// How many loose objects a cell keeps; the rest goes into one loot bag.
static const int MAX_LOOSE_OBJECTS = 2048;

void Cell::StoreTemporaryRefs() {
    Reference* pReference = m_kPersistentRefs.GetHead();
    Actor* pLootBag = 0;
    int iLooseObjects = 0;
    for (; pReference && !pLootBag; pReference = pReference->GetNextInList()) {
        if (pReference->GetSourceMod()) continue;
        PhysicalObject* pBase = pReference->m_pBaseObject;
        switch (pBase->m_kObjectType.Get()) {
        case 'TATS':
        case 'CVEL':
        case 'ITCA':
        case 'ROOD':
        case 'YDOB':
            break;
        case 'TNOC':
            if (pBase->IsActorInstance()) {
                if (((Actor*)pBase)->GetBaseActor() == g_pLootBag) pLootBag = (Actor*)pBase;
            } else if (pBase == g_pLootBag) {
                ((Actor*)pBase)->InitializeReference(pReference);
                pLootBag = (Actor*)pReference->m_pBaseObject;
            }
            break;
        default:
            iLooseObjects++;
            break;
        }
    }
    if (m_kTemporaryRefs.GetCount()) {
        pReference = m_kTemporaryRefs.GetHead();
        while (pReference) {
            Reference* pNext = pReference->GetNextInList();
            if (pReference->GetModified()) {
                bool bInBag = false;
                if (!pReference->GetDeleted()) {
                    switch (pReference->m_pBaseObject->m_kObjectType.Get()) {
                    case 'TATS':
                    case 'CVEL':
                    case 'ITCA':
                    case 'ROOD':
                    case 'TNOC':
                    case 'YDOB':
                        break;
                    default:
                        if (!pLootBag) {
                            iLooseObjects++;
                            if (iLooseObjects <= MAX_LOOSE_OBJECTS) break;
                            pLootBag = (Actor*)CreateLootBag(pReference)->m_pBaseObject;
                        }
                        int iCount = 1;
                        if (pReference->GetAttachedItemData()) iCount = pReference->GetAttachedItemData()->m_iCount;
                        pLootBag->GetInventory()->AddItemByReference(0, pReference, &iCount);
                        pReference->ClearAttachedItemData();
                        bInBag = true;
                        break;
                    }
                }
                if (!bInBag) {
                    pReference->SetSourceMod(0);
                    m_kTemporaryRefs.Remove(pReference);
                    m_kPersistentRefs.PushBack(pReference);
                }
            }
            pReference = pNext;
        }
    }
    m_kTemporaryRefs.Clear();
    *(unsigned char*)&m_uiCellFlags &= ~0x10;   // SetFlag10(false)
}
