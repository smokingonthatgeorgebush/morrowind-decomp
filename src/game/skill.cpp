// TES3::Skill: the description, read from the source file on demand.
#include <stdlib.h>
#include <string.h>
#include <game/data_handler.h>
#include <game/skill.h>
#include <game/tes3_file.h>

const char* Skill::LoadDescription() {
    if (!g_pDataHandler->m_pNonDynamicData->m_bIsModifyingMasters) ReadDescription();
    return m_pcDescription;
}

void Skill::FreeDescription() {
    if (m_pcDescription && GetSourceMod() && m_uiDescriptionFileOffset) {
        free(m_pcDescription);
        m_pcDescription = 0;
    }
}

bool Skill::SaveRecordSpecific(TES3File* pFile) {
    WriteFileHeader(pFile);
    pFile->WriteChunkData('XDNI', &m_iSkill, 4);
    SkillData kData;
    kData.m_iGoverningAttribute = m_iGoverningAttribute;
    kData.m_iSpecialization = m_iSpecialization;
    kData.m_afProgressActions[0] = m_afProgressActions[0];
    kData.m_afProgressActions[1] = m_afProgressActions[1];
    kData.m_afProgressActions[2] = m_afProgressActions[2];
    kData.m_afProgressActions[3] = m_afProgressActions[3];
    pFile->WriteChunkData('TDKS', &kData, sizeof(kData));
    if (m_pcDescription) pFile->WriteChunkData('CSED', m_pcDescription, strlen(m_pcDescription));
    pFile->EndRecord();
    return true;
}

// NOT MATCHING YET (0x004a8680): the original calls SetObjectModified through
// the vtable; VC6 devirtualizes it here, also through a BaseObject pointer.
Skill::Skill() {
    m_iSkill = -1;
    m_iSpecialization = 0;
    m_iGoverningAttribute = 0;
    m_pcDescription = 0;
    m_uiDescriptionFileOffset = 0;
    m_afProgressActions[0] = 1.0f;
    m_afProgressActions[1] = 1.0f;
    m_afProgressActions[2] = 1.0f;
    m_afProgressActions[3] = 1.0f;
    m_kObjectType.m_iType = 'LIKS';
    SetObjectModified(false);
    SetFlag01(false);
    SetSourceMod(0);
    SetDeleted(true);
}
