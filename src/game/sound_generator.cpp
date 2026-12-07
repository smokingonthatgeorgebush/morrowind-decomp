// TES3::SoundGenerator: saving.
#include <string.h>
#include <windows.h>
#include <game/debug.h>
#include <game/sound.h>
#include <game/sound_generator.h>
#include <game/tes3_file.h>
#include <game/data_handler.h>
#include <game/string_buffer.h>

// A generator without a sound is only written to record its deletion.
bool SoundGenerator::SaveRecordSpecific(TES3File* pFile) {
    if (!m_pSound && !GetDeleted()) {
        ReportWarning("SoundGen '%s' has no TES3Sound!", m_szID);
        return false;
    }
    WriteFileHeader(pFile);
    pFile->WriteChunkData('EMAN', m_szID, lstrlenA(m_szID) + 1);
    pFile->WriteChunkData('ATAD', &m_iType, 4);
    if (m_pCreature) pFile->WriteChunkData('MANC', m_pCreature->GetObjectID(), strlen(m_pCreature->GetObjectID()) + 1);
    if (m_pSound) pFile->WriteChunkData('MANS', m_pSound->m_szID, strlen(m_pSound->m_szID) + 1);
    if (GetDeleted()) {
        int iDeleted = 0;
        pFile->WriteChunkData('ELED', &iDeleted, 4);
    }
    pFile->EndRecord();
    return true;
}

// NOT MATCHING YET (0x005115f0): `this` and the string buffer swap ebx and ebp.
// Tried: declaration order, a function-scope object pointer, for, do-while and
// combined loop conditions.
bool SoundGenerator::LoadObjectSpecific(TES3File* pFile) {
    if (pFile->GetFirstSubrecord() != 'GDNS') return false;
    char* pcBuffer = g_kThreadSafeStringBuffer.Get();
    m_uiObjectFlags = pFile->m_kCurrentFormHeader.m_uiFlags;
    int iTag = pFile->GetNextSubrecord();
    while (iTag) {
        switch (iTag) {
        case 'ELED':
            SetDeleted(true);
            break;
        case 'ATAD':
            pFile->ReadChunkData(&m_iType, 4);
            break;
        case 'EMAN':
            pFile->ReadChunkData(m_szID, sizeof(m_szID));
            break;
        case 'MANS':
            pFile->ReadChunkData(pcBuffer, 0);
            m_pSound = g_pDataHandler->m_pNonDynamicData->FindSound(pcBuffer);
            break;
        case 'MANC': {
            pFile->ReadChunkData(pcBuffer, 0);
            BaseObject* pObject = g_pDataHandler->m_pNonDynamicData->ResolveObject(pcBuffer);
            if (pObject && pObject->m_kObjectType.m_iType == 'AERC') m_pCreature = pObject;
            break;
        }
        }
        if (!pFile->HasNextSubrecord()) break;
        iTag = pFile->GetNextSubrecord();
    }
    return true;
}

SoundGenerator::SoundGenerator() {
    memset(m_szID, 0, sizeof(m_szID));
    m_pCreature = 0;
    m_pSound = 0;
    m_iType = 0;
    m_kObjectType.m_iType = 'GDNS';
}

void SoundGenerator::Copy(SoundGenerator* pFrom) {
    if (pFrom) {
        strcpy(m_szID, pFrom->m_szID);
        m_pCreature = pFrom->m_pCreature;
        m_pSound = pFrom->m_pSound;
        m_iType = pFrom->m_iType;
    }
}
