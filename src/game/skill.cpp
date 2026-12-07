// TES3::Skill: the description, read from the source file on demand.
#include <stdlib.h>
#include <string.h>
#include <game/data_handler.h>
#include <game/skill.h>
#include <game/tes3_file.h>

static inline void CopyFloat(float& fTo, float fFrom) {
    fTo = fFrom;
}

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

Skill::~Skill() {
    if (m_pcDescription) free(m_pcDescription);
}

void Skill::Clear() {
    m_iSkill = -1;
    m_iSpecialization = 0;
    m_iGoverningAttribute = 0;
    if (m_pcDescription) free(m_pcDescription);
    m_pcDescription = 0;
    m_uiDescriptionFileOffset = 0;
    for (int i = 0; i < 4; i++) m_afProgressActions[i] = 1.0f;
    m_kObjectType.m_iType = 'LIKS';
    SetObjectModified(false);
    SetFlag01(false);
    SetSourceMod(0);
    SetDeleted(true);
}

bool Skill::LoadObjectSpecific(TES3File* pFile) {
    if (pFile->GetFirstSubrecord() != 'LIKS') return false;
    m_uiObjectFlags = pFile->m_kCurrentFormHeader.m_uiFlags;
    int iTag = pFile->GetNextSubrecord();
    while (iTag) {
        switch (iTag) {
        case 'TDKS': {
            SkillData kData;
            pFile->ReadChunkData(&kData, 0);
            m_afProgressActions[0] = kData.m_afProgressActions[0];
            m_afProgressActions[1] = kData.m_afProgressActions[1];
            m_afProgressActions[2] = kData.m_afProgressActions[2];
            m_afProgressActions[3] = kData.m_afProgressActions[3];
            m_iGoverningAttribute = kData.m_iGoverningAttribute;
            m_iSpecialization = kData.m_iSpecialization;
            break;
        }
        case 'ELED':
            SetDeleted(true);
            break;
        case 'CSED':
            if (m_pcDescription) free(m_pcDescription);
            if (!g_pDataHandler->m_pNonDynamicData->m_bIsSavingOrLoading) {
                m_uiDescriptionFileOffset = pFile->m_uiFileOffsetNextForm;
                m_pcDescription = 0;
            } else {
                unsigned int uiSize = pFile->m_kCurrentChunkHeader.m_uiSize + 1;
                m_pcDescription = (char*)calloc(1, uiSize);
                pFile->ReadChunkData(m_pcDescription, 0);
            }
            break;
        }
        if (!pFile->HasNextSubrecord()) break;
        iTag = pFile->GetNextSubrecord();
    }
    return true;
}

// Like Class::Copy, with a copy of the description and its place on disk.
void Skill::Copy(BaseObject* pFrom) {
    Skill* pSkill = (Skill*)pFrom;
    m_iGoverningAttribute = pSkill->m_iGoverningAttribute;
    m_iSpecialization = pSkill->m_iSpecialization;
    for (int i = 0; i < 4; i++) CopyFloat(m_afProgressActions[i], pSkill->m_afProgressActions[i]);
    if (!g_pDataHandler->m_pNonDynamicData->m_bIsModifyingMasters) pSkill->ReadDescription();
    char* pcDescription = pSkill->m_pcDescription;
    if (m_pcDescription) free(m_pcDescription);
    m_pcDescription = 0;
    if (pcDescription) {
        int iLength = strlen(pcDescription);
        if (iLength) {
            m_pcDescription = (char*)calloc(1, iLength + 1);
            strcpy(m_pcDescription, pcDescription);
        }
    }
    SetSourceMod(pSkill->GetSourceMod());
    m_uiDescriptionFileOffset = pSkill->m_uiDescriptionFileOffset;
}

static inline bool SeekTo(TES3File& kFile, unsigned int uiOffset) {
    return kFile.SetFilePointer(uiOffset);
}

// LoadDescription calls this.
void Skill::ReadDescription() {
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
    if (kFile.GetFirstSubrecord() != 'LIKS') {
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
