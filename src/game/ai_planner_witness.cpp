// TES3::AIPlanner: passing a crime on to its actor.
#include <game/ai_planner.h>
#include <game/crime_event.h>
#include <game/mobile.h>

void AIPlanner::WitnessCrime(CrimeEvent kEvent) {
    if (m_pMobileActor) m_pMobileActor->WitnessCrime(kEvent);
}
