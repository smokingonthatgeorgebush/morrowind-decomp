// Writing one AI package of an actor record.
#include <float.h>
#include <stdio.h>
#include <string.h>
#include <game/ai_config.h>
#include <game/cell.h>
#include <game/object.h>
#include <game/string_buffer.h>
#include <game/tes3_file.h>

struct TravelRecord {
    NiPoint3 m_kDestination;
    unsigned char m_ucReset;
};

#pragma pack(push, 1)
struct WanderRecord {
    short m_sDistance;
    short m_sDuration;
    unsigned char m_ucTimeOfDay;
    unsigned char m_aucIdles[8];
    unsigned char m_ucReset;
};
#pragma pack(pop)

struct FollowRecord {
    NiPoint3 m_kDestination;
    short m_sDuration;
    char m_acTargetID[32];
    unsigned char m_ucReset;
};

struct ActivateRecord {
    char m_acTargetID[32];
    unsigned char m_ucReset;
};

void SaveAIPackage(AIPackageConfig* pPackage, TES3File* pFile) {
    if (!pPackage || !pFile) return;
    char* pcName = g_kThreadSafeStringBuffer.Get();
    switch (pPackage->m_iType) {
    case AI_CONFIG_TRAVEL: {
        TravelRecord kRecord;
        kRecord.m_kDestination = ((AITravelConfig*)pPackage)->m_kDestination;
        kRecord.m_ucReset = ((AITravelConfig*)pPackage)->m_ucReset;
        pFile->WriteChunkData('T_IA', &kRecord, sizeof(kRecord));
        break;
    }
    case AI_CONFIG_WANDER: {
        AIWanderConfig* pWander = (AIWanderConfig*)pPackage;
        WanderRecord kRecord;
        kRecord.m_sDistance = pWander->m_sDistance;
        kRecord.m_sDuration = pWander->m_ucDuration;
        kRecord.m_ucTimeOfDay = pWander->m_ucTimeOfDay;
        kRecord.m_ucReset = pWander->m_ucReset;
        memcpy(kRecord.m_aucIdles, pWander->m_aucIdles, sizeof(kRecord.m_aucIdles));
        pFile->WriteChunkData('W_IA', &kRecord, sizeof(kRecord));
        break;
    }
    case AI_CONFIG_ESCORT: {
        AIFollowConfig* pFollow = (AIFollowConfig*)pPackage;
        FollowRecord kRecord;
        kRecord.m_sDuration = pFollow->m_ucDuration;
        if (pFollow->m_kDestination.x == FLT_MAX) {
            kRecord.m_kDestination.x = FLT_MAX;
            kRecord.m_kDestination.y = FLT_MAX;
            kRecord.m_kDestination.z = FLT_MAX;
        } else {
            kRecord.m_kDestination = pFollow->m_kDestination;
        }
        kRecord.m_ucReset = pFollow->m_ucReset;
        sprintf(kRecord.m_acTargetID, "%s", pFollow->m_pTarget->GetObjectID());
        pFile->WriteChunkData('E_IA', &kRecord, sizeof(kRecord));
        if (pFollow->m_pCell && pFollow->m_pCell->IsInterior()) {
            strcpy(pcName, pFollow->m_pCell->GetObjectID());
            pFile->WriteChunkData('TDNC', pcName, strlen(pcName) + 1);
        }
        break;
    }
    case AI_CONFIG_FOLLOW: {
        AIFollowConfig* pFollow = (AIFollowConfig*)pPackage;
        FollowRecord kRecord;
        kRecord.m_sDuration = pFollow->m_ucDuration;
        if (pFollow->m_kDestination.x == FLT_MAX) {
            kRecord.m_kDestination.x = FLT_MAX;
            kRecord.m_kDestination.y = FLT_MAX;
            kRecord.m_kDestination.z = FLT_MAX;
        } else {
            kRecord.m_kDestination = pFollow->m_kDestination;
        }
        kRecord.m_ucReset = pFollow->m_ucReset;
        sprintf(kRecord.m_acTargetID, "%s", pFollow->m_pTarget->GetObjectID());
        pFile->WriteChunkData('F_IA', &kRecord, sizeof(kRecord));
        if (pFollow->m_pCell && pFollow->m_pCell->IsInterior()) {
            strcpy(pcName, pFollow->m_pCell->GetObjectID());
            pFile->WriteChunkData('TDNC', pcName, strlen(pcName) + 1);
        }
        break;
    }
    case AI_CONFIG_ACTIVATE: {
        ActivateRecord kRecord;
        kRecord.m_ucReset = ((AIActivateConfig*)pPackage)->m_ucReset;
        sprintf(kRecord.m_acTargetID, "%s", ((AIActivateConfig*)pPackage)->m_pTarget->GetObjectID());
        pFile->WriteChunkData('A_IA', &kRecord, sizeof(kRecord));
        break;
    }
    }
}
