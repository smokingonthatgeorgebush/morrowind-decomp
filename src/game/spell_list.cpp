// TES3::SpellList: the spells an actor or birthsign has.
#include <game/magic.h>
#include <game/spell_list.h>
#include <string.h>
#include <game/tes3_file.h>
#include <game/activator.h>
#include <game/data_handler.h>
#include <game/object_type.h>
#include <stdlib.h>

bool SpellList::AddByObject(Spell* pSpell) {
    if (pSpell->m_kObjectType.Get() != OBJECT_TYPE_SPELL) return false;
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

bool SpellList::AddByID(const char* pcID) {
    if (!strlen(pcID)) return false;
    if (m_bHasSpells) {
        BaseObject* pObject = g_pDataHandler->m_pNonDynamicData->ResolveObject(pcID);
        if (!pObject || pObject->m_kObjectType.Get() != OBJECT_TYPE_SPELL) return false;
        return AddByObject((Spell*)pObject);
    }
    for (IteratedList::Node* pNode = m_kList.GetFirst(); pNode; pNode = m_kList.GetNext()) {
        const char* pcName = (const char*)pNode->m_pData;
        if (!_stricmp(pcName, pcID)) return false;
    }
    g_pcAnimGroupListName = "spelllist addspell FILE";
    char* pcCopy = new char[32];
    strcpy(pcCopy, pcID);
    m_kList.AddTail(pcCopy);
    return true;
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
// return, reference and pointer forms, joining the store to the condition and a
// volatile store.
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

// Original quirk: the memset runs after the list's constructor and wipes it,
// vtable included.
SpellList::SpellList() {
    memset(this, 0, sizeof(SpellList));
    g_pcAnimGroupListName = "spellList object List";
}

SpellList::~SpellList() {
    RemoveAll();
    m_kList.Clear();
}

// While the list is unresolved (m_bHasSpells clear) it owns the id strings.
void SpellList::RemoveAll() {
    while (m_kList.m_uiCount) {
        if (m_bHasSpells) {
            m_kList.RemoveData(m_kList.GetFirst()->m_pData);
        } else {
            void* pcID = m_kList.GetFirst()->m_pData;
            m_kList.RemoveData(pcID);
            operator delete(pcID);
        }
    }
}

struct SpellListID {
    char m_szID[32];
};

// NOT MATCHING YET (0x004aca60): same size, 9 bytes of register choice (the
// original keeps eax and cl where we get ecx and dl). Tried: a local for this
// list, the source list declared after RemoveAll, and copying the id inline.
void SpellList::CopyFrom(SpellList* pFrom) {
    IteratedList* pList = &pFrom->m_kList;
    RemoveAll();
    m_bHasSpells = pFrom->m_bHasSpells;
    for (IteratedList::Node* pNode = pList->GetFirst(); pNode; pNode = pList->GetNext()) {
        if (m_bHasSpells) {
            AddByObject((Spell*)pNode->m_pData);
        } else {
            SpellListID* pID = (SpellListID*)pNode->m_pData;
            g_pcAnimGroupListName = "spelllist copy FILE";
            SpellListID* pCopy = new SpellListID;
            *pCopy = *pID;
            m_kList.AddTail(pCopy);
        }
    }
}
