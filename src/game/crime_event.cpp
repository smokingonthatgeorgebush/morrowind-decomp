// TES3::CrimeEvent: construction and copying.
#include <game/crime_event.h>
#include <game/util.h>
#include <ni/NiPoint3.h>

// The copy has its own list of the same witnesses.
CrimeEvent::CrimeEvent(const CrimeEvent& kOther) {   // 0x0051f3a0
    *(NiPoint3*)m_afPosition = *(const NiPoint3*)kOther.m_afPosition;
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

// No crime yet: the timestamp is -1 and the position the origin.
CrimeEvent::CrimeEvent() {   // 0x0051f250
    *(NiPoint3*)m_afPosition = NiPoint3::ZERO;
    m_iType = 0;
    m_pCriminal = 0;
    m_pVictim = 0;
    m_pStolenFrom = 0;
    m_pVictimFaction = 0;
    m_iStolenValue = 0;
    m_fTimestamp = -1.0f;
    m_strBountyKey = g_szEmptyString;
    m_pWitnesses = new IteratedList;
}
