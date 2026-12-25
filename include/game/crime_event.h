// TES3::CrimeEvent: a crime and who saw it (MWSE layout).
#ifndef GAME_CRIME_EVENT_H
#define GAME_CRIME_EVENT_H

#include <list>
#include <string>
#include <game/iterated_list.h>

class Actor;
class Faction;
class MobileActor;

// Values of m_iType (MWSE CrimeType).
enum CrimeType {
    CRIME_TYPE_ATTACK = 1,
    CRIME_TYPE_KILLING = 2,
    CRIME_TYPE_WITNESS_REACTION = 3,   // how the victim itself reacts
    CRIME_TYPE_PICKPOCKET = 4,
    CRIME_TYPE_THEFT = 5,
    CRIME_TYPE_TRESPASS = 6,
    CRIME_TYPE_WEREWOLF = 7
};

class CrimeEvent {
public:
    CrimeEvent();                      // 0x0051f250
    CrimeEvent(const CrimeEvent& kOther);   // 0x0051f3a0
    ~CrimeEvent();                     // 0x0051f580
    bool operator==(const CrimeEvent& kOther) const;
    bool operator!=(const CrimeEvent& kOther) const;
    bool operator<(const CrimeEvent& kOther) const;
    bool operator>(const CrimeEvent& kOther) const;

    int m_iType;                       // +0x00: MWSE CrimeType
    float m_fTimestamp;                // +0x04
    std::string m_strBountyKey;        // +0x08
    float m_afPosition[3];             // +0x18
    int m_iStolenValue;                // +0x24
    MobileActor* m_pCriminal;          // +0x28
    MobileActor* m_pVictim;            // +0x2C
    Faction* m_pVictimFaction;         // +0x30
    IteratedList* m_pWitnesses;        // +0x34: AIPlanner*
    Actor* m_pStolenFrom;              // +0x38
};
MW_ASSERT_OFFSET(CrimeEvent, m_pWitnesses, 0x34);

// MobileActor's lists of crimes, which mobile.h declares without <list>.
class CrimeEventList;
inline std::list<CrimeEvent>& AsStdList(CrimeEventList& rkList) { return (std::list<CrimeEvent>&)rkList; }

#endif // GAME_CRIME_EVENT_H
