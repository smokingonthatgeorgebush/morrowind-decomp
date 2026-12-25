// TES3::Spell: construction, destruction and the school of the effect the
// caster is worst at.
#include <game/npc.h>
#include <float.h>
#include <string.h>
#include <game/data_handler.h>
#include <game/magic.h>
#include <game/util.h>
#include <windows.h>
#include <game/tes3_file.h>
#include <game/debug.h>
#include <stdio.h>
#include <stdlib.h>
#include <game/magic_effect.h>
#include <game/string_buffer.h>
#include <game/object_type.h>

Spell::Spell() {
    m_pcName = 0;
    m_pcObjectID = 0;
    TES3_SetStringSlot(&m_pcName, 0);
    char szEmpty[32];
    strcpy(szEmpty, g_szEmptyString);
    TES3_SetStringSlot(&m_pcObjectID, szEmpty);
    memset(&m_cCastType, 0, 0xC8);   // everything after the name
    m_usSpellFlags |= 1;
    for (int i = 0; i < 8; i++) m_akEffects[i].m_sEffectID = -1;
    m_kObjectType.m_iType = OBJECT_TYPE_SPELL;
}

Spell::~Spell() {
    TES3_SetStringSlot(&m_pcName, 0);
    char szEmpty[32];
    strcpy(szEmpty, g_szEmptyString);
    TES3_SetStringSlot(&m_pcObjectID, szEmpty);
}

int Spell::GetLeastProficientSchool(NPC* pNPC) {
    Effect* pEffect = GetLeastProficientEffect(pNPC);
    if (pEffect && pEffect->m_sEffectID != -1) {
        NonDynamicData* pNonDynamicData = g_pDataHandler->m_pNonDynamicData;
        MagicEffect* pMagicEffect = pNonDynamicData->GetMagicEffect(pEffect->m_sEffectID);
        if (pMagicEffect) return pMagicEffect->m_iSchool;
    }
    return -1;
}

// SPDT widens the cast type, cost and flags to three ints.
bool Spell::SaveRecordSpecific(TES3File* pFile) {
    WriteFileHeader(pFile);
    pFile->WriteChunkData('EMAN', GetObjectID(), lstrlenA(GetObjectID()) + 1);
    if (strlen(GetName())) pFile->WriteChunkData('MANF', GetName(), lstrlenA(GetName()) + 1);
    int aiData[3];
    aiData[0] = m_cCastType;
    aiData[1] = m_usMagickaCost;
    aiData[2] = m_usSpellFlags;
    pFile->WriteChunkData('TDPS', aiData, sizeof(aiData));
    for (int i = 0; i < 8; i++) {
        if (m_akEffects[i].m_sEffectID != -1) pFile->WriteChunkData('MANE', &m_akEffects[i], sizeof(Effect));
    }
    pFile->EndRecord();
    return true;
}

// The 268-byte SPDT of an older layout, effects included.
struct OldSpellData {
    int m_iCastType;
    int m_iCost;
    OldEffect m_akEffects[8];
    int m_iFlags;
};

// Reads the current layouts and two older ones.
// NOT MATCHING YET (0x004aa360): the original keeps the effect index in edi and
// zero in ebx, so the 268-byte branch spills the index (788 bytes vs 768).
// Tried: field-by-field and pointer forms of the conversion loop, reusing the
// index as its counter, declaration order, index type, and five loop shapes.
bool Spell::LoadObjectSpecific(TES3File* pFile) {
    if (pFile->GetFirstSubrecord() != 'LEPS') return false;
    m_uiObjectFlags = pFile->m_kCurrentFormHeader.m_uiFlags;
    int iEffect = -1;
    char szID[32];
    int iTag = pFile->GetNextSubrecord();
    while (iTag) {
        switch (iTag) {
        case 'EMAN':
            pFile->ReadChunkData(szID, sizeof(szID));
            SetID(szID);
            break;
        case 'ELED':
            SetDeleted(true);
            break;
        case 'MANE':
            if (iEffect >= 0 && iEffect < 8) {
                if (pFile->m_kCurrentChunkHeader.m_uiSize == 32) {
                    OldEffect kOld;
                    pFile->ReadChunkData(&kOld, 32);
                    m_akEffects[iEffect].Set(kOld);
                    iEffect++;
                } else if (pFile->m_kCurrentChunkHeader.m_uiSize == sizeof(Effect)) {
                    pFile->ReadChunkData(&m_akEffects[iEffect], pFile->m_kCurrentChunkHeader.m_uiSize);
                    iEffect++;
                } else {
                    ReportWarning("Unrecognized data format ENAM_ID in spellmaking '%s'.", GetObjectID());
                    iEffect++;
                }
            }
            break;
        case 'TDPS':
            if (pFile->m_kCurrentChunkHeader.m_uiSize == 268) {
                OldSpellData kData;
                pFile->ReadChunkData(&kData, 268);
                m_cCastType = kData.m_iCastType;
                m_usMagickaCost = kData.m_iCost;
                for (int i = 0; i < 8; i++) m_akEffects[i].Set(kData.m_akEffects[i]);
                m_usSpellFlags = kData.m_iFlags;
            } else if (pFile->m_kCurrentChunkHeader.m_uiSize == 12) {
                int aiData[3];
                pFile->ReadChunkData(aiData, pFile->m_kCurrentChunkHeader.m_uiSize);
                m_cCastType = aiData[0];
                m_usMagickaCost = aiData[1];
                m_usSpellFlags = aiData[2];
                iEffect = 0;
            } else if (pFile->m_kCurrentChunkHeader.m_uiSize == 200) {
                pFile->ReadChunkData(&m_cCastType, pFile->m_kCurrentChunkHeader.m_uiSize);
            } else {
                ReportWarning("Unrecognized data format in spellmaking '%s'.", GetObjectID());
            }
            if (m_cCastType && m_cCastType != 5) {
                m_usSpellFlags &= ~1;
            } else if (g_pDataHandler->m_pNonDynamicData->m_bIsSavingOrLoading) {
                SetAutoCalc(false);
            }
            break;
        case 'MANF':
            pFile->ReadChunkData(szID, sizeof(szID));
            SetName(szID);
            break;
        }
        if (!pFile->HasNextSubrecord()) break;
        iTag = pFile->GetNextSubrecord();
    }
    return true;
}

bool Spell::HasOnlyUnflaggedTouchEffects() {
    bool bResult = false;
    for (int i = 0; i < 8; i++) {
        if (m_akEffects[i].m_sEffectID != -1) {
            bResult = true;
            if (m_akEffects[i].m_cRangeType != 1) return false;
            if (g_auiEffectFlags[m_akEffects[i].m_sEffectID] & 0x20000) return false;
        }
    }
    return bResult;
}

// The id is cut to 31 characters.
void Spell::SetID(const char* pcID) {
    char szID[32];
    if (pcID && strlen(pcID)) {
        strncpy(szID, pcID, sizeof(szID) - 1);
        szID[sizeof(szID) - 1] = 0;
    } else {
        strcpy(szID, g_szEmptyString);
    }
    TES3_SetStringSlot(&m_pcObjectID, szID);
}

// With auto-calculation on, the cost is the sum of the effects' costs,
// rounded by way of a string.
void Spell::CalculateAutoCost(int iUnused) {
    if (m_usSpellFlags & 1) {
        float fCost = 0.0f;
        for (int i = 0; i < 8; i++) {
            if (m_akEffects[i].m_sEffectID != -1) fCost += Effect::CalculateCost(&m_akEffects[i]);
        }
        char* pcBuffer = g_kThreadSafeStringBuffer.Get();
        sprintf(pcBuffer, "%.0f", fCost);
        m_usMagickaCost = atoi(pcBuffer);
    }
}

void Spell::Copy(BaseObject* pFrom, int iUnused) {
    *(SpellData*)&m_cCastType = *(SpellData*)&((Spell*)pFrom)->m_cCastType;
    SetName(pFrom->GetName());
}

// The skill of each magic school.
extern int g_aiSchoolSkills[];   // 0x007926b8

// The effect the NPC is least likely to cast: twice the school's skill less
// the effect's cost.
Effect* Spell::GetLeastProficientEffect(NPC* pNPC) {
    Effect* pResult = 0;
    if (pNPC) {
        float fLowest = FLT_MAX;
    for (int i = 0; i < 8; i++) {
        int iEffectID = m_akEffects[i].m_sEffectID;
        if (iEffectID != -1) {
            float fCost = Effect::CalculateCost(&m_akEffects[i]);
            MagicEffect* pMagicEffect = g_pDataHandler->m_pNonDynamicData->GetMagicEffect(iEffectID);
            float fChance = (float)pNPC->m_aucSkills[g_aiSchoolSkills[pMagicEffect->m_iSchool]] * 2.0f - fCost;
            if (fChance < fLowest) {
                fLowest = fChance;
                pResult = &m_akEffects[i];
            }
        }
    }
    }
    return pResult;
}
