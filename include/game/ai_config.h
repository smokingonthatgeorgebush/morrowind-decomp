// The AI packages an actor record carries (working names), and the helpers for
// them and for the record's travel destinations.
#ifndef GAME_AI_CONFIG_H
#define GAME_AI_CONFIG_H

#include <ni/NiPoint3.h>
#include <mw/common.h>

class BaseObject;
class Cell;
class IteratedList;
class PhysicalObject;
class TES3File;
struct TravelDestination;

enum AIPackageConfigType {
    AI_CONFIG_TRAVEL = 1,
    AI_CONFIG_WANDER = 2,
    AI_CONFIG_ESCORT = 3,
    AI_CONFIG_FOLLOW = 4,
    AI_CONFIG_ACTIVATE = 5
};

struct AIPackageConfig {
    int m_iType;                       // +0x00: AIPackageConfigType
};

struct AITravelConfig : AIPackageConfig {
    NiPoint3 m_kDestination;           // +0x04
    unsigned char m_ucReset;           // +0x10
};
MW_ASSERT_SIZE(AITravelConfig, 0x14);

struct AIWanderConfig : AIPackageConfig {
    short m_sDistance;                 // +0x04
    unsigned char m_ucDuration;        // +0x06
    unsigned char m_ucTimeOfDay;       // +0x07
    unsigned char m_aucIdles[8];       // +0x08
    unsigned char m_ucReset;           // +0x10
};
MW_ASSERT_SIZE(AIWanderConfig, 0x14);

// Escort and follow. The names are replaced by the objects when resolved.
struct AIFollowConfig : AIPackageConfig {
    NiPoint3 m_kDestination;           // +0x04
    unsigned char m_ucDuration;        // +0x10
    union {
        char* m_pcTargetID;
        BaseObject* m_pTarget;
    };                                 // +0x14
    union {
        char* m_pcCellName;
        Cell* m_pCell;
    };                                 // +0x18
    unsigned char m_ucReset;           // +0x1C
};
MW_ASSERT_SIZE(AIFollowConfig, 0x20);

struct AIActivateConfig : AIPackageConfig {
    union {
        char* m_pcTargetID;
        BaseObject* m_pTarget;
    };                                 // +0x04
    unsigned char m_ucReset;           // +0x08
};
MW_ASSERT_SIZE(AIActivateConfig, 0x0C);

TravelDestination* CreateTravelDestination(Cell* pCell, const NiPoint3* pPosition, const NiPoint3* pOrientation);   // 0x004911b0
void FreeTravelDestinations(IteratedList* pDestinations, bool bRemoveFromCell);   // 0x00491420
// A destination with a marker of its own, in no cell.
TravelDestination* CreateTravelMarker(const NiPoint3* pPosition, const NiPoint3* pOrientation);   // 0x00491330: working name
// The record travel markers are placed from, looked up the first time.
extern PhysicalObject* g_pTravelMarkerObject;   // 0x007ce210: working name
IteratedList* CloneTravelDestinations(void* pActor, IteratedList* pFrom);         // 0x004914a0
void ClearAIPackageList(IteratedList* pList, bool bShared);                       // 0x00491680
void SaveAIPackages(IteratedList* pList, TES3File* pFile);                        // 0x00491a60
void SaveAIPackage(AIPackageConfig* pPackage, TES3File* pFile);                   // 0x00491aa0

#endif // GAME_AI_CONFIG_H
