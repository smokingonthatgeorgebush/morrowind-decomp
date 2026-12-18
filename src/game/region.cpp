// TES3::Region: picking the weather from the region's chances.
#include <stdlib.h>
#include <string.h>
#include <windows.h>
#include <game/data_handler.h>
#include <game/debug.h>
#include <game/util.h>
#include <game/region.h>
#include <game/tes3_file.h>

inline void Region::ClearSounds() {
    IteratedList::Node* pNode;
    while ((pNode = m_kSounds.GetFirst()) != 0) {
        delete (RegionSound*)pNode->m_pData;
        m_kSounds.RemoveNode(pNode);
    }
}

inline RegionSound* Region::FindRegionSound(Sound* pSound) {
    for (IteratedList::Node* pNode = m_kSounds.GetFirst(); pNode; pNode = m_kSounds.GetNext()) {
        RegionSound* pEntry = (RegionSound*)pNode->m_pData;
        if (pEntry->m_pSound == pSound) return pEntry;
    }
    return 0;
}

Region::Region() {
    m_kObjectType.m_iType = 'NGER';
    memset(m_szID, 0, 32);
    memset(m_szName, 0, 32);
    m_acWeatherChances[0] = 5;
    m_acWeatherChances[1] = 25;
    m_acWeatherChances[2] = 35;
    m_acWeatherChances[3] = 20;
    m_acWeatherChances[4] = 10;
    m_acWeatherChances[5] = 5;
    m_acWeatherChances[6] = 0;
    m_acWeatherChances[7] = 0;
    m_acWeatherChances[8] = 0;
    m_acWeatherChances[9] = 0;
    m_pSleepCreature = 0;
    m_iCurrentWeatherIndex = -1;
    SetSharedStrings(true);
}

Region::~Region() {
    if (!GetSharedStrings()) free(m_pcSleepCreatureName);
    ClearSounds();
}

void Region::ResolveSleepCreature(NonDynamicData* pData) {
    char* pcName = m_pcSleepCreatureName;
    if (pcName) {
        m_pSleepCreature = (LeveledCreature*)g_pDataHandler->m_pNonDynamicData->ResolveObject(pcName);
        if (!m_pSleepCreature) ReportWarning("Unable to find sleep creature '%s' on object '%s'.", pcName, GetObjectID());
        free(pcName);
    }
    SetSharedStrings(true);
}

void Region::CopyFrom(Region* pFrom) {
    strcpy(m_szID, pFrom->GetObjectID());
    strcpy(m_szName, pFrom->m_szName);
    for (int i = 0; i < 10; i++) m_acWeatherChances[i] = pFrom->m_acWeatherChances[i];
    if (!GetSharedStrings()) free(m_pcSleepCreatureName);
    if (!pFrom->GetSharedStrings()) {
        char* pcName = pFrom->m_pcSleepCreatureName;
        if (pcName && strlen(pcName)) {
            char* pcCopy = (char*)malloc(strlen(pcName) + 1);
            strcpy(pcCopy, pcName);
            m_pcSleepCreatureName = pcCopy;
        } else {
            m_pcSleepCreatureName = 0;
        }
    } else {
        m_pSleepCreature = pFrom->m_pSleepCreature;
    }
    if (!g_pDataHandler->m_pNonDynamicData->m_bIsSavingOrLoading) {
        ClearSounds();
        for (IteratedList::Node* pNode = pFrom->m_kSounds.GetFirst(); pNode; pNode = pFrom->m_kSounds.GetNext()) {
            RegionSound* pEntry = (RegionSound*)pNode->m_pData;
            if (pEntry) {
                RegionSound* pCopy = new RegionSound;
                pCopy->m_ucChance = pEntry->m_ucChance;
                pCopy->m_pSound = pEntry->m_pSound;
                m_kSounds.AddTail(pCopy);
            }
        }
    }
    SetCurrentWeather(pFrom->m_iCurrentWeatherIndex);
    if (!g_pDataHandler->m_pNonDynamicData->m_bIsModifyingMasters) SetObjectModified(true);
}

bool Region::SetWeatherChance(int iWeather, signed char cChance) {
    if (m_acWeatherChances[iWeather] != cChance) {
        m_acWeatherChances[iWeather] = cChance;
        return true;
    }
    return false;
}

Sound* Region::GetRandomSound() {
    for (IteratedList::Node* pNode = m_kSounds.GetFirst(); pNode; pNode = m_kSounds.GetNext()) {
        RegionSound* pEntry = (RegionSound*)pNode->m_pData;
        if (TES3_Rand(0) % 100 < (signed char)pEntry->m_ucChance) return pEntry->m_pSound;
    }
    return 0;
}

// NOT MATCHING YET (0x004812a0): only this/esi and the chance/edi registers
// are swapped. Tried: sum declared first, the index outside the loop, int
// locals, a char pointer to the chances, greater-than, and reordered addition.
// Retried with the sum in the for statement and in the test (9 bytes at best).
void Region::RandomizeWeather() {
    unsigned int uiRoll = rand() % 100;
    unsigned int uiSum = 0;
    for (unsigned int i = 0; i < 10; i++) {
        uiSum += m_acWeatherChances[i];
        if (uiRoll < uiSum) {
            SetCurrentWeather(i);
            break;
        }
    }
    SetObjectModified(true);
}

// A deleted region saves a DELE marker first.
bool Region::SaveRecordSpecific(TES3File* pFile) {
    WriteFileHeader(pFile);
    bool bDeleted = (m_uiObjectFlags >> 5) & 1;
    if (bDeleted) {
        int iDeleted = 0;
        pFile->WriteChunkData('ELED', &iDeleted, 4);
    }
    pFile->WriteChunkData('EMAN', m_szID, lstrlenA(m_szID) + 1);
    pFile->WriteChunkData('MANF', m_szName, lstrlenA(m_szName) + 1);
    pFile->WriteChunkData('TAEW', m_acWeatherChances, 10);
    if (m_pSleepCreature) pFile->WriteChunkData('MANB', ((BaseObject*)m_pSleepCreature)->GetObjectID(), lstrlenA(((BaseObject*)m_pSleepCreature)->GetObjectID()) + 1);
    pFile->WriteChunkData('MANW', &m_iCurrentWeatherIndex, 4);
    pFile->EndRecord();
    return true;
}

bool Region::LoadObjectSpecific(TES3File* pFile) {
    if (pFile->GetFirstSubrecord() != 'NGER') return false;
    m_uiObjectFlags = pFile->m_kCurrentFormHeader.m_uiFlags;
    SetSharedStrings(false);
    do {
        switch ((int)pFile->GetNextSubrecord()) {
        case 'MANB': {
            int iSize = pFile->m_kCurrentChunkHeader.m_uiSize;
            if (iSize) {
                if (m_pcSleepCreatureName) {
                    free(m_pcSleepCreatureName);
                    m_pcSleepCreatureName = 0;
                }
                char* pcName = (char*)malloc(iSize + 1);
                pFile->ReadChunkData(pcName, iSize);
                pcName[iSize] = 0;
                m_pcSleepCreatureName = pcName;
            }
            break;
        }
        case 'EMAN':
            pFile->ReadChunkData(m_szID, 32);
            break;
        case 'ELED':
            SetDeleted(true);
            break;
        case 'MANF':
            pFile->ReadChunkData(m_szName, 32);
            break;
        case 'TAEW':
            pFile->ReadChunkData(m_acWeatherChances, 10);
            break;
        case 'MANW':
            pFile->ReadChunkData(&m_iCurrentWeatherIndex, 4);
            break;
        case 'MANS': {
            char acSound[33];
            memset(acSound, 0, 33);
            pFile->ReadChunkData(acSound, 33);
            NonDynamicData* pData = g_pDataHandler->m_pNonDynamicData;
            Sound* pSound = pData->FindSound(acSound);
            if (pSound) {
                unsigned char ucChance = acSound[32];
                RegionSound* pEntry = FindRegionSound(pSound);
                if (!pEntry) {
                    pEntry = new RegionSound;
                    pEntry->m_pSound = pSound;
                    pEntry->m_ucChance = ucChance;
                    m_kSounds.AddTail(pEntry);
                } else {
                    pEntry->m_ucChance = ucChance;
                }
            } else {
                ReportWarning("Could not find sound '%s' in load for region '%s'.", acSound, m_szID);
            }
            break;
        }
        }
    } while (pFile->HasNextSubrecord());
    if (!strlen(m_szName)) strcpy(m_szName, m_szID);
    char cTotal = 0;
    for (int i = 0; i < 10; i++) cTotal += m_acWeatherChances[i];
    if ((char)(100 - cTotal)) ReportWarning("Region '%s' Weather Chances do not total 100 percent.", m_szID);
    if (m_iCurrentWeatherIndex == -1) RandomizeWeather();
    return true;
}
