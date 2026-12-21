// TES3::CrimeEvent: copying, which duplicates the list of witnesses.
#include <game/crime_event.h>

// NOT MATCHING YET (0x0051f3a0): 515 bytes against 478. The original calls the
// string's _Tidy out of line where ours inlines it. Tried the member
// initializer, assign with and without the range, and the string copied first or
// last (456 to 516 bytes). An inline copy helper (=, assign, ranged assign)
// changes nothing.
CrimeEvent::CrimeEvent(const CrimeEvent& kOther) {
    m_afPosition[0] = kOther.m_afPosition[0];
    m_afPosition[1] = kOther.m_afPosition[1];
    m_afPosition[2] = kOther.m_afPosition[2];
    m_iType = kOther.m_iType;
    m_pCriminal = kOther.m_pCriminal;
    m_pVictim = kOther.m_pVictim;
    m_pVictimFaction = kOther.m_pVictimFaction;
    m_fTimestamp = kOther.m_fTimestamp;
    m_strBountyKey = kOther.m_strBountyKey;
    m_iStolenValue = kOther.m_iStolenValue;
    m_pStolenFrom = kOther.m_pStolenFrom;
    m_pWitnesses = new IteratedList;
    m_pWitnesses->AddList(kOther.m_pWitnesses);
}
