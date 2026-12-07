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
