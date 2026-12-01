// TES3::Region: picking the weather from the region's chances.
#include <stdlib.h>
#include <windows.h>
#include <game/region.h>
#include <game/tes3_file.h>

// NOT MATCHING YET (0x004812a0): only this/esi and the chance/edi registers
// are swapped.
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
