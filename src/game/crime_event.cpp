// TES3::CrimeEvent: construction and destruction.
#include <game/crime_event.h>
#include <game/util.h>
#include <ni/NiPoint3.h>

// No crime yet: the timestamp is -1 and the position the origin.
// NOT MATCHING YET (0x0051f250): all but the tail. Ours reuses ebp at the
// end of the inlined string assignment and duplicates the epilogue after
// the "new"; the original keeps ebp and joins both "new" outcomes first.
CrimeEvent::CrimeEvent() {
    m_afPosition[0] = NiPoint3::ZERO.x;
    m_afPosition[1] = NiPoint3::ZERO.y;
    m_afPosition[2] = NiPoint3::ZERO.z;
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

CrimeEvent::~CrimeEvent() {
    if (m_pWitnesses) {
        m_pWitnesses->RemoveAll();
        delete m_pWitnesses;
        m_pWitnesses = 0;
    }
}
