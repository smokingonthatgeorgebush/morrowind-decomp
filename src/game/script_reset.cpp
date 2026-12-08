// Allocating a script's variables and pointing at their names.
#include <stdlib.h>
#include <string.h>
#include <game/iterated_list.h>
#include <game/script.h>

static inline void ClearHitFlags(ScriptVariables& kVariables) {
    if (kVariables.m_pHitWeapons) {
        while (kVariables.m_pHitWeapons->m_uiCount) {
            WeaponHitFlags* pFlags = (WeaponHitFlags*)kVariables.m_pHitWeapons->GetFirst()->m_pData;
            kVariables.m_pHitWeapons->RemoveData(pFlags);
            delete pFlags;
        }
        delete kVariables.m_pHitWeapons;
        kVariables.m_pHitWeapons = 0;
    }
}

void Script::ResetEventsAndVars() {
    unsigned int uiOffset = 0;
    free(m_kVarValues.m_psShortValues);
    free(m_ppcShortVarNames);
    free(m_kVarValues.m_plLongValues);
    free(m_ppcLongVarNames);
    free(m_kVarValues.m_pfFloatValues);
    free(m_ppcFloatVarNames);
    if (m_kVarValues.m_pHitWeapons) ClearHitFlags(m_kVarValues);
    m_ppcShortVarNames = 0;
    m_ppcLongVarNames = 0;
    m_ppcFloatVarNames = 0;
    m_kVarValues.m_psShortValues = 0;
    m_kVarValues.m_plLongValues = 0;
    m_kVarValues.m_pfFloatValues = 0;
    unsigned int i;
    if (m_kHeader.m_uiShortCount) {
        m_kVarValues.m_psShortValues = (short*)calloc(sizeof(short), m_kHeader.m_uiShortCount);
        m_ppcShortVarNames = (char**)calloc(sizeof(char*), m_kHeader.m_uiShortCount);
        for (i = 0; i < m_kHeader.m_uiShortCount; i++) {
            char* pcName;
            if (uiOffset < m_kHeader.m_uiLocalVarNameSize) {
                pcName = m_pcVarNames + uiOffset;
                uiOffset += strlen(pcName) + 1;
            } else {
                pcName = 0;
            }
            m_ppcShortVarNames[i] = pcName;
        }
    }
    if (m_kHeader.m_uiLongCount) {
        m_kVarValues.m_plLongValues = (long*)calloc(sizeof(long), m_kHeader.m_uiLongCount);
        m_ppcLongVarNames = (char**)calloc(sizeof(char*), m_kHeader.m_uiLongCount);
        for (i = 0; i < m_kHeader.m_uiLongCount; i++) {
            char* pcName;
            if (uiOffset < m_kHeader.m_uiLocalVarNameSize) {
                pcName = m_pcVarNames + uiOffset;
                uiOffset += strlen(pcName) + 1;
            } else {
                pcName = 0;
            }
            m_ppcLongVarNames[i] = pcName;
        }
    }
    if (m_kHeader.m_uiFloatCount) {
        m_kVarValues.m_pfFloatValues = (float*)calloc(sizeof(float), m_kHeader.m_uiFloatCount);
        m_ppcFloatVarNames = (char**)calloc(sizeof(char*), m_kHeader.m_uiFloatCount);
        for (i = 0; i < m_kHeader.m_uiFloatCount; i++) {
            char* pcName;
            if (uiOffset < m_kHeader.m_uiLocalVarNameSize) {
                pcName = m_pcVarNames + uiOffset;
                uiOffset += strlen(pcName) + 1;
            } else {
                pcName = 0;
            }
            m_ppcFloatVarNames[i] = pcName;
        }
    }
}
