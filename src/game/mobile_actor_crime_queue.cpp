// TES3::MobileActor: the crimes it committed and those it saw.
#include <game/crime_event.h>
#include <game/mob_manager.h>
#include <game/mobile.h>
#include <game/world_controller.h>

// Defined here because the functions below inline it.
CrimeEvent::~CrimeEvent() {   // 0x0051f580
    if (m_pWitnesses) {
        m_pWitnesses->RemoveAll();
        delete m_pWitnesses;
        m_pWitnesses = 0;
    }
}

void MobileActor::WitnessCrime(CrimeEvent kEvent) {   // 0x00521dc0
    AsStdList(m_kWitnessedCrimes).push_back(kEvent);
}

// Tells the witnesses about each crime; a witness reaction only the first one.
void MobileActor::ProcessCommittedCrimes() {   // 0x00521eb0
    std::list<CrimeEvent>& kCrimes = AsStdList(m_kCommittedCrimes);
    while (kCrimes.size() != 0) {
        CrimeEvent kCrime = kCrimes.front();
        switch (kCrime.m_iType) {
        case CRIME_TYPE_WITNESS_REACTION:
            g_pWorldController->m_pMobManager->GetProcessManager()->SinglecastMessage(kCrime);
            break;
        case CRIME_TYPE_ATTACK:
        case CRIME_TYPE_KILLING:
        case CRIME_TYPE_PICKPOCKET:
        case CRIME_TYPE_THEFT:
        case CRIME_TYPE_TRESPASS:
        case CRIME_TYPE_WEREWOLF:
            g_pWorldController->m_pMobManager->GetProcessManager()->MulticastMessage(kCrime);
            break;
        }
        kCrimes.pop_front();
    }
}
