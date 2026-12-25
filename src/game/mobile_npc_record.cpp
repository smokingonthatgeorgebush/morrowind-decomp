// MobileNPC: construction, destruction and its saved record.
#include <game/actor.h>
#include <game/mobile.h>
#include <game/reference.h>
#include <game/tes3_file.h>

MobileNPC::MobileNPC(Reference* pReference) : MobileActor(pReference) {
    m_cActorType = 1;
    m_pNPCInstance = 0;
    m_pReadiedWeapon = 0;
    m_pReadiedAmmo = 0;
    m_pReadiedShield = 0;
    m_cUnknown564 = 0;
    m_bFlagForceSneak = false;
    m_bFlagForceRun = false;
    m_bFlagForceJump = false;
    m_bFlagForceMoveJump = false;
    m_kObjectType.m_iType = 'HCAM';
    if (pReference) {
        MobileActor::SetReference((BaseObject*)pReference);
        if (((BaseObject*)pReference)->m_kObjectType.Get() == 'RFER') m_pNPCInstance = (Actor*)pReference->m_pBaseObject;
        else m_pNPCInstance = (Actor*)pReference;
        InitializeFromInstance();
    }
}

MobileNPC::~MobileNPC() {
    m_pNPCInstance = 0;
    m_pReadiedWeapon = 0;
    m_pReadiedAmmo = 0;
    m_pReadiedShield = 0;
    m_cUnknown564 = 0;
    m_bFlagForceSneak = false;
    m_bFlagForceRun = false;
    m_bFlagForceJump = false;
    m_bFlagForceMoveJump = false;
    m_cActorType = 1;
}

// Every skill, as current and base.
void MobileNPC::Save(TES3File* pFile) {
    if (!pFile) return;
    MobileActor::Save(pFile);
    struct SkillRecord {
        int m_iCurrent;
        int m_iBase;
    } akSkills[27];
    for (int i = 0; i < 27; ++i) {
        akSkills[i].m_iCurrent = (int)m_akSkills[i].GetCurrentDirect();
        akSkills[i].m_iBase = (int)m_akSkills[i].GetBase();
    }
    pFile->WriteChunkData('DRHC', akSkills, sizeof(akSkills));
}
