// TES3::SpellList: the spells an actor or birthsign has.
#include <game/magic.h>
#include <game/spell_list.h>
#include <string.h>
#include <game/tes3_file.h>
#include <game/activator.h>

bool SpellList::AddByObject(Spell* pSpell) {
    if (pSpell->m_kObjectType.Get() != 0x4C455053 /* SPEL */) return false;
    m_bHasSpells = true;
    for (IteratedList::Node* p = m_kList.GetFirst(); p; p = m_kList.GetNext()) {
        if (p->m_pData == pSpell) return false;
    }
    m_kList.AddTail(pSpell);
    return true;
}

Spell* SpellList::GetCheapest() {
    if (!m_bHasSpells) return 0;
    Spell* pCheapest = 0;
    int iMinCost = 0x7FFFFFFF;
    for (IteratedList::Node* p = m_kList.GetFirst(); p; p = m_kList.GetNext()) {
        Spell* pSpell = (Spell*)p->m_pData;
        if (pSpell->m_cCastType == 0) {
            int iCost = pSpell->m_usMagickaCost;
            if (iCost < iMinCost) {
                pCheapest = pSpell;
                iMinCost = iCost;
            }
        }
    }
    return pCheapest;
}

bool SpellList::ContainsObject(Spell* pSpell) {
    if (m_bHasSpells) {
        for (IteratedList::Node* p = m_kList.GetFirst(); p; p = m_kList.GetNext()) {
            if (p->m_pData == pSpell) return true;
        }
    }
    return false;
}

void SpellList::RemoveByObject(Spell* pSpell) {
    for (IteratedList::Node* p = m_kList.GetFirst(); p; p = m_kList.GetNext()) {
        if (p->m_pData == pSpell) {
            m_kList.RemoveNode(p);
            return;
        }
    }
}

// Each spell's id is padded to 32 bytes; deleted spells are skipped.
void SpellList::Save(TES3File* pFile) {
    for (IteratedList::Node* pNode = m_kList.GetFirst(); pNode; pNode = m_kList.GetNext()) {
        Spell* pSpell = (Spell*)pNode->m_pData;
        if (!pSpell->GetDeleted()) {
            char szID[32];
            memset(szID, 0, sizeof(szID));
            strcpy(szID, pSpell->GetObjectID());
            pFile->WriteChunkData('SCPN', szID, sizeof(szID));
        }
    }
}

// After loading, the list holds spell ids; replace each with its spell.
// NOT MATCHING YET (0x004ac980): the original stores m_bHasSpells before
// loading the count; ours loads first (9 bytes). Tried: count in a local, early
// return, reference and pointer forms, and joining the store to the condition.
void SpellList::ResolveIDs(NonDynamicData* pData, int iUnused) {
    m_bHasSpells = true;
    if (m_kList.m_uiCount) {
        IteratedList* pIDs = new IteratedList();
        pIDs->AddList(&m_kList);
        g_pcAnimGroupListName = "spellList object List";
        m_kList.Clear();
        for (IteratedList::Node* pNode = pIDs->GetFirst(); pNode; pNode = pIDs->GetNext()) {
            char* pcID = (char*)pNode->m_pData;
            AddByID(pcID);
            operator delete(pcID);
        }
        delete pIDs;
    }
}
