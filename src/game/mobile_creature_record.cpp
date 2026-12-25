// MobileCreature: construction, destruction and its saved record.
#include <game/mobile.h>
#include <game/reference.h>
#include <game/tes3_file.h>

MobileCreature::MobileCreature(Reference* pReference) : MobileActor(pReference) {
    m_kObjectType.m_iType = 'RCAM';
    m_pCreatureInstance = 0;
    SetReference((BaseObject*)pReference);
}

MobileCreature::~MobileCreature() {}

// The three skill groups, as current and base.
void MobileCreature::Save(TES3File* pFile) {
    if (!pFile) return;
    MobileActor::Save(pFile);
    struct SkillRecord {
        int m_iCurrent;
        int m_iBase;
    } akSkills[3];
    for (int i = 0; i < 3; ++i) {
        akSkills[i].m_iCurrent = (int)m_akSkillGroups[i].GetCurrentDirect();
        akSkills[i].m_iBase = (int)m_akSkillGroups[i].GetBase();
    }
    pFile->WriteChunkData('DERC', akSkills, sizeof(akSkills));
}
