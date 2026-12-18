// TES3::AIPlanner: removing and replacing packages.
#include <game/ai_package.h>
#include <game/ai_planner.h>
#include <game/mobile.h>

// The done flag is written through the array slot and the call made through the
// pointer already held: written through the same pointer, VC6 loads the vtable
// before the store.
static inline void NotifyDone(AIPackage** ppSlot, AIPackage* pPackage) {
    (*ppSlot)->m_bDone = true;
    pPackage->Finalize();
}

static inline void DeletePackage(AIPackage* pPackage) {
    delete pPackage;
}

// NOT MATCHING YET (0x00564b30): the original stores the done flag before it
// loads the vtable; ours loads first. Tried an inline helper by pointer and by
// reference, a separate interface local, writing through the slot and mixing the
// local with the slot between the store and the call (all longer).
void AIPlanner::RemovePackages(bool bAll) {
    if (!bAll && m_iNextOpenPackageIndex == 1 && m_pMobileActor && m_pMobileActor->GetBaseAIPackageConfig()) return;
    if (m_iNextOpenPackageIndex && m_iCurrentPackageIndex != -1) {
        AIPackage* pPackage = m_apPackages[m_iCurrentPackageIndex];
        if (pPackage) {
            if (!m_pMobileActor) pPackage->SetOwningActor(0);
            NotifyDone(&m_apPackages[m_iCurrentPackageIndex], pPackage);
        }
    }
    for (int i = 0; i < m_iNextOpenPackageIndex; i++) {
        if (m_apPackages[i]) {
            DeletePackage(m_apPackages[i]);
            m_apPackages[i] = 0;
        }
    }
    m_iNextOpenPackageIndex = 0;
}

// NOT MATCHING YET (0x00564bd0): same code with esi and edi swapped. Tried a
// goto out of the search loop, an early return and indexing by iIndex; and
// (maintenance round) the loop counter declared outside the loop and a while
// loop, both 22 bytes off in the same way.
void AIPlanner::RemovePackage(int iIndex) {
    if (m_iNextOpenPackageIndex && m_iCurrentPackageIndex != -1) {
        AIPackage* pPackage = m_apPackages[m_iCurrentPackageIndex];
        if (pPackage && m_apPackages[iIndex] == pPackage) NotifyDone(&m_apPackages[m_iCurrentPackageIndex], pPackage);
    }
    for (int i = 0; i < m_iNextOpenPackageIndex; i++) {
        if (i == iIndex) {
            if (m_apPackages[i]) {
                DeletePackage(m_apPackages[i]);
                m_apPackages[i] = 0;
            }
            break;
        }
    }
    CompactPackages();
}

void AIPlanner::RemoveCurrentPackage() {
    if (m_iCurrentPackageIndex > -1) {
        if (m_iNextOpenPackageIndex) {
            AIPackage* pPackage = m_apPackages[m_iCurrentPackageIndex];
            if (pPackage) NotifyDone(&m_apPackages[m_iCurrentPackageIndex], pPackage);
        }
        DeletePackage(m_apPackages[m_iCurrentPackageIndex]);
        m_apPackages[m_iCurrentPackageIndex] = 0;
        CompactPackages();
    }
}

void AIPlanner::AddPackage(AIPackage* pPackage) {
    if (m_iNextOpenPackageIndex && m_iCurrentPackageIndex != -1) {
        AIPackage* pCurrent = m_apPackages[m_iCurrentPackageIndex];
        if (pCurrent) NotifyDone(&m_apPackages[m_iCurrentPackageIndex], pCurrent);
    }
    m_pMobileActor->m_sGreetDuration = 0;
    if (m_iNextOpenPackageIndex < 32) {
        m_apPackages[m_iNextOpenPackageIndex] = pPackage;
        m_iNextOpenPackageIndex++;
    }
    if (m_iCurrentPackageIndex > m_iNextOpenPackageIndex - 1) m_iCurrentPackageIndex = m_iNextOpenPackageIndex - 1;
    if (m_iCurrentPackageIndex < 0) m_iCurrentPackageIndex = 0;
    m_iCurrentPackageIndex = (short)(m_iNextOpenPackageIndex - 1);
}
