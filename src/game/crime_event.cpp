// TES3::CrimeEvent: destruction.
#include <game/crime_event.h>

CrimeEvent::~CrimeEvent() {
    if (m_pWitnesses) {
        m_pWitnesses->RemoveAll();
        delete m_pWitnesses;
        m_pWitnesses = 0;
    }
}
