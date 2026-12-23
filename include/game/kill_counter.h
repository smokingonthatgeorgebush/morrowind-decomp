// TES3::KillCounter: how many of each actor the player has killed (MWSE
// layout).
#ifndef GAME_KILL_COUNTER_H
#define GAME_KILL_COUNTER_H

#include <game/iterated_list.h>

class Actor;

class TES3File;
class MobileActor;

struct KillCounterNode {
    int m_iCount;                      // +0x00
    Actor* m_pActor;                   // +0x04
};

class KillCounter {
public:
    KillCounter();                     // 0x0055d750
    ~KillCounter();                    // 0x0055d7d0
    void Clear();                      // 0x0055dbd0
    void RecordKill(MobileActor* pVictim);   // 0x0055d820: working name
    int GetKillCount(Actor* pActor);   // 0x0055d900
    unsigned int GetWerewolfKills();   // 0x00431170 (folded): m_iWerewolfKills
    void Save(TES3File* pFile);        // 0x0055d950
    void Load(TES3File* pFile);        // 0x0055da90

    int m_iWerewolfKills;              // +0x00
    int m_iTotalKills;                 // +0x04
    IteratedList* m_pKilledActors;     // +0x08: KillCounterNode*
};
MW_ASSERT_SIZE(KillCounter, 0x0C);

#endif // GAME_KILL_COUNTER_H
