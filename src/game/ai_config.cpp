// An actor record's AI settings and package list as a whole.
#include <game/actor.h>
#include <game/ai_config.h>
#include <game/iterated_list.h>
#include <game/npc.h>

void CopyAIConfig(Actor* pActor, AIConfig* pTo, AIConfig* pFrom) {
    if (pTo && pFrom && pActor) {
        pTo->m_ucAlarm = pFrom->m_ucAlarm;
        pTo->m_ucFight = pFrom->m_ucFight;
        pTo->m_ucFlee = pFrom->m_ucFlee;
        pTo->m_sHello = pFrom->m_sHello;
        pTo->m_uiMerchantFlags = pFrom->m_uiMerchantFlags;
        IteratedList* pOld = pTo->m_pTravelDestinations;
        if (pOld) {
            FreeTravelDestinations(pOld, true);
            delete pOld;
        }
        if (pFrom->m_pTravelDestinations) {
            pTo->m_pTravelDestinations = CloneTravelDestinations(pActor, pFrom->m_pTravelDestinations);
        } else {
            pTo->m_pTravelDestinations = 0;
        }
    }
}

void FreeAIPackageList(IteratedList* pList, bool bShared) {
    if (pList) {
        ClearAIPackageList(pList, bShared);
        delete pList;
    }
}

void SaveAIPackages(IteratedList* pList, TES3File* pFile) {
    if (pList && pFile) {
        for (IteratedList::Node* pNode = pList->GetFirst(); pNode; pNode = pList->GetNext()) {
            SaveAIPackage((AIPackageConfig*)pNode->m_pData, pFile);
        }
    }
}

void ResolvePackages(IteratedList* pPackages) {
    if (pPackages) {
        for (IteratedList::Node* pNode = pPackages->GetFirst(); pNode; pNode = pPackages->GetNext()) {
            ResolvePackage(pNode->m_pData, pNode);
            if (!pNode->m_pData) pPackages->RemoveNode(pNode);
        }
    }
}
