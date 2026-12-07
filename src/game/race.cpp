// TES3::Race: body parts and the description, read from the source file on
// demand.
#include <stdlib.h>
#include <string.h>
#include <game/data_handler.h>
#include <game/race.h>
#include <windows.h>
#include <game/magic.h>
#include <game/spell_list.h>
#include <game/tes3_file.h>
#include <game/activator.h>

void Race::ClearBodyParts() {
    memset(m_apBodyParts, 0, sizeof(m_apBodyParts));
}

// Falls back to the non-vampire part, then to the male one.
BodyPart* Race::GetBodyPart(int iFemale, int iVampire, int iPart) {
    BodyPart* p = m_apBodyParts[iFemale][iVampire][iPart];
    if (!p) {
        p = m_apBodyParts[iFemale][0][iPart];
        if (!p) p = m_apBodyParts[0][0][iPart];
    }
    return p;
}

void Race::SetBodyPart(int iFemale, int iVampire, int iPart, BodyPart* pPart) {
    m_apBodyParts[iFemale][iVampire][iPart] = pPart;
}

const char* Race::LoadDescription() {
    if (!g_pDataHandler->m_pNonDynamicData->m_bIsModifyingMasters) ReadDescription();
    return m_pcDescription;
}

void Race::FreeDescription() {
    if (m_pcDescription && GetSourceMod() && m_uiDescriptionFileOffset) {
        free(m_pcDescription);
        m_pcDescription = 0;
    }
}

// Deleted abilities are skipped. The description is written without its
// terminator.
bool Race::SaveRecordSpecific(TES3File* pFile) {
    WriteFileHeader(pFile);
    pFile->WriteChunkData('EMAN', m_szID, lstrlenA(m_szID) + 1);
    pFile->WriteChunkData('MANF', m_szName, lstrlenA(m_szName) + 1);
    pFile->WriteChunkData('TDAR', m_akSkillBonuses, 140);
    SpellList* pAbilities = m_pAbilities;
    for (IteratedList::Node* pNode = pAbilities->m_kList.GetFirst(); pNode; pNode = pAbilities->m_kList.GetNext()) {
        Spell* pSpell = (Spell*)pNode->m_pData;
        if (!pSpell->GetDeleted()) {
            char szID[32];
            memset(szID, 0, sizeof(szID));
            strcpy(szID, pSpell->GetObjectID());
            pFile->WriteChunkData('SCPN', szID, sizeof(szID));
        }
    }
    if (m_pcDescription) pFile->WriteChunkData('CSED', m_pcDescription, strlen(m_pcDescription));
    pFile->EndRecord();
    return true;
}

// The abilities are read as spell ids, to be resolved later.
// NOT MATCHING YET (0x004a7920): the original keeps the address of calloc in
// ebx across the loop; ours calls the import directly (358 bytes vs 359).
// Tried: for, do-while, combined and assigning loop conditions, and an inline
// helper for the spell id.
bool Race::LoadObjectSpecific(TES3File* pFile) {
    if (pFile->GetFirstSubrecord() != 'ECAR') return false;
    m_uiObjectFlags = pFile->m_kCurrentFormHeader.m_uiFlags;
    int iTag = pFile->GetNextSubrecord();
    if (iTag) do {
        switch (iTag) {
        case 'EMAN':
            pFile->ReadChunkData(m_szID, sizeof(m_szID));
            break;
        case 'ELED':
            SetDeleted(true);
            break;
        case 'CSED':
            if (m_pcDescription) free(m_pcDescription);
            if (!g_pDataHandler->m_pNonDynamicData->m_bIsSavingOrLoading) {
                m_uiDescriptionFileOffset = pFile->m_uiFileOffsetNextForm;
                m_pcDescription = 0;
            } else {
                m_pcDescription = (char*)calloc(1, pFile->m_kCurrentChunkHeader.m_uiSize + 1);
                pFile->ReadChunkData(m_pcDescription, 0);
            }
            break;
        case 'MANF':
            pFile->ReadChunkData(m_szName, sizeof(m_szName));
            break;
        case 'TDAR':
            pFile->ReadChunkData(m_akSkillBonuses, 140);
            break;
        case 'SCPN': {
            g_pcAnimGroupListName = "race spell_list_file load";
            char* pcSpellID = new char[32];
            pFile->ReadChunkData(pcSpellID, 0);
            m_pAbilities->m_kList.AddTail(pcSpellID);
            break;
        }
        }
        if (!pFile->HasNextSubrecord()) break;
        iTag = pFile->GetNextSubrecord();
    } while (iTag);
    return true;
}

// Resolving the abilities does not count as modifying the race.
void Race::ResolveInternalIDs(NonDynamicData* pData) {
    bool bModified = GetModified();
    m_pAbilities->ResolveIDs(pData, (int)this);
    for (IteratedList::Node* p = m_pAbilities->m_kList.GetFirst(); p; p = m_pAbilities->m_kList.GetNext()) {
        Spell* pSpell = (Spell*)p->m_pData;
        if (pSpell) pSpell->VirtualSlot128();
    }
    SetObjectModified(bModified);
}

float Race::GetHeight(int iFemale) {
    if (iFemale == 0 || iFemale == 1) return (&m_kHeight.m_fMale)[iFemale];
    return 1.0f;
}

float Race::GetWeightScale(int iFemale) {
    if (iFemale == 0 || iFemale == 1) return (&m_kWeight.m_fMale)[iFemale];
    return 1.0f;
}

static inline void CopyFloat(float& fTo, float fFrom) { fTo = fFrom; }

// The name gets the other race's id, not its name, as in the original.
void Race::CopyFrom(Race* pFrom) {
    memcpy(m_szName, pFrom->GetObjectID(), sizeof(m_szName));
    int i;
    for (i = 0; i < 7; i++) {
        m_akSkillBonuses[i].m_iSkill = pFrom->m_akSkillBonuses[i].m_iSkill;
        m_akSkillBonuses[i].m_uiBonus = pFrom->m_akSkillBonuses[i].m_uiBonus;
    }
    for (i = 0; i < 8; i++) {
        m_akBaseAttributes[i].m_uiMale = pFrom->m_akBaseAttributes[i].m_uiMale;
        m_akBaseAttributes[i].m_uiFemale = pFrom->m_akBaseAttributes[i].m_uiFemale;
    }
    CopyFloat(m_kHeight.m_fMale, pFrom->m_kHeight.m_fMale);
    CopyFloat(m_kWeight.m_fMale, pFrom->m_kWeight.m_fMale);
    CopyFloat(m_kHeight.m_fFemale, pFrom->m_kHeight.m_fFemale);
    CopyFloat(m_kWeight.m_fFemale, pFrom->m_kWeight.m_fFemale);
    m_uiFlags = pFrom->m_uiFlags;
    if (!g_pDataHandler->m_pNonDynamicData->m_bIsModifyingMasters) pFrom->ReadDescription();
    const char* pcDescription = pFrom->m_pcDescription;
    m_pAbilities->CopyFrom(pFrom->m_pAbilities);
    if (m_pcDescription) free(m_pcDescription);
    m_pcDescription = 0;
    unsigned int uiLength;
    if (pcDescription && (uiLength = strlen(pcDescription)) != 0) {
        m_pcDescription = (char*)calloc(1, uiLength + 1);
        strcpy(m_pcDescription, pcDescription);
    }
    SetSourceMod(pFrom->GetSourceMod());
    m_uiDescriptionFileOffset = pFrom->m_uiDescriptionFileOffset;
}

static inline bool SeekTo(TES3File& kFile, unsigned int uiOffset) {
    return kFile.SetFilePointer(uiOffset);
}

// LoadDescription and CopyFrom call this.
void Race::ReadDescription() {
    if (m_pcDescription) return;
    TES3File* pSource = GetSourceMod();
    if (!pSource || !m_uiDescriptionFileOffset) return;
    TES3File kFile(pSource->m_szPath, pSource->m_szFileName, 0);
    StlList* pFiles = g_pDataHandler->m_pNonDynamicData->m_pGameFiles;
    kFile.CollectActiveMods2(pFiles, false);
    if (!kFile.Reopen(0, false)) return;
    if (!SeekTo(kFile, m_uiDescriptionFileOffset)) {
        kFile.Close();
        return;
    }
    if (kFile.GetFirstSubrecord() != 'ECAR') {
        kFile.Close();
        return;
    }
    do {
        if (kFile.GetNextSubrecord() == 'CSED') {
            m_pcDescription = (char*)calloc(1, kFile.m_kCurrentChunkHeader.m_uiSize + 1);
            kFile.ReadChunkData(m_pcDescription, 0);
            kFile.Close();
        }
    } while (!m_pcDescription && kFile.HasNextSubrecord());
}
