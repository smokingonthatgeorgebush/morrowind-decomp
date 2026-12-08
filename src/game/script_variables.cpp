// Saving a script's local variables, and the weapon hits they remember.
#include <game/iterated_list.h>
#include <game/script.h>
#include <game/tes3_file.h>

void ScriptVariables::Save(TES3File* pFile, const ScriptHeader* pHeader) {
    struct {
        unsigned int m_uiShortCount;
        unsigned int m_uiLongCount;
        unsigned int m_uiFloatCount;
    } kCounts;
    kCounts.m_uiShortCount = pHeader->m_uiShortCount;
    kCounts.m_uiLongCount = pHeader->m_uiLongCount;
    kCounts.m_uiFloatCount = pHeader->m_uiFloatCount;
    pFile->WriteChunkData('SCLS', &kCounts, sizeof(kCounts));
    if (m_psShortValues) pFile->WriteChunkData('DSLS', m_psShortValues, pHeader->m_uiShortCount * sizeof(short));
    if (m_plLongValues) pFile->WriteChunkData('DLLS', m_plLongValues, pHeader->m_uiLongCount * sizeof(long));
    if (m_pfFloatValues) pFile->WriteChunkData('DFLS', m_pfFloatValues, pHeader->m_uiFloatCount * sizeof(float));
}

void ScriptVariables::SetWeaponHit01(Weapon* pWeapon) {
    if (!pWeapon) return;
    if (!m_pHitWeapons) {
        g_pcAnimGroupListName = "ScriptLocals LinkList";
        m_pHitWeapons = new IteratedList;
    }
    WeaponHitFlags* pFlags = FindHitFlags(pWeapon);
    if (!pFlags) {
        pFlags = new WeaponHitFlags;
        pFlags->m_pWeapon = pWeapon;
        pFlags->m_ucFlags = 0;
        m_pHitWeapons->AddTail(pFlags);
    }
    pFlags->m_ucFlags |= 1;
}

void ScriptVariables::SetWeaponHit04(Weapon* pWeapon) {
    if (!pWeapon) return;
    if (!m_pHitWeapons) {
        g_pcAnimGroupListName = "ScriptLocals LinkList";
        m_pHitWeapons = new IteratedList;
    }
    WeaponHitFlags* pFlags = FindHitFlags(pWeapon);
    if (!pFlags) {
        pFlags = new WeaponHitFlags;
        pFlags->m_pWeapon = pWeapon;
        pFlags->m_ucFlags = 0;
        m_pHitWeapons->AddTail(pFlags);
    }
    pFlags->m_ucFlags |= 4;
}

void ScriptVariables::SetWeaponHit08(Weapon* pWeapon) {
    if (!pWeapon) return;
    if (!m_pHitWeapons) {
        g_pcAnimGroupListName = "ScriptLocals LinkList";
        m_pHitWeapons = new IteratedList;
    }
    WeaponHitFlags* pFlags = FindHitFlags(pWeapon);
    if (!pFlags) {
        pFlags = new WeaponHitFlags;
        pFlags->m_pWeapon = pWeapon;
        pFlags->m_ucFlags = 0;
        m_pHitWeapons->AddTail(pFlags);
    }
    pFlags->m_ucFlags |= 8;
}

void ScriptVariables::CopyHitFlags(const ScriptVariables* pFrom) {
    if (m_pHitWeapons) {
        while (m_pHitWeapons->m_uiCount) {
            WeaponHitFlags* pFlags = (WeaponHitFlags*)m_pHitWeapons->GetFirst()->m_pData;
            m_pHitWeapons->RemoveData(pFlags);
            delete pFlags;
        }
        delete m_pHitWeapons;
        m_pHitWeapons = 0;
    }
    if (pFrom) {
        IteratedList* pList = pFrom->m_pHitWeapons;
        if (pList && pList->m_uiCount) {
            for (IteratedList::Node* pNode = pList->GetFirst(); pNode; pNode = pList->GetNext()) {
                WeaponHitFlags* pSource = (WeaponHitFlags*)pNode->m_pData;
                WeaponHitFlags* pCopy = new WeaponHitFlags;
                pCopy->m_pWeapon = pSource->m_pWeapon;
                pCopy->m_ucFlags = pSource->m_ucFlags;
                if (!m_pHitWeapons) m_pHitWeapons = new IteratedList;
                m_pHitWeapons->AddTail(pCopy);
            }
        }
    }
}

WeaponHitFlags* ScriptVariables::FindHitFlags(Weapon* pWeapon) {
    if (m_pHitWeapons) {
        for (IteratedList::Node* pNode = m_pHitWeapons->GetFirst(); pNode; pNode = m_pHitWeapons->GetNext()) {
            WeaponHitFlags* pFlags = (WeaponHitFlags*)pNode->m_pData;
            if (pFlags->m_pWeapon == pWeapon) return pFlags;
        }
    }
    return 0;
}
