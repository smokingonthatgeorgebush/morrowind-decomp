// The path an actor follows while pursuing another. Working names.
#include <game/mobile.h>

PursuitData::PursuitData(const SavedPursuit* pSaved, MobileActor* pActor) {
    m_bFinished = false;
    m_bNeedsPathGrid = false;
    m_bHasPathGrid = false;
    m_bMayUsePathGrid = false;
    m_kDestination = pSaved->m_kDestination;
    m_bHasDestination = pSaved->m_bHasDestination;
    m_pActor = pActor;
    m_pQuarry = 0;
    m_kPath.clear();
}

PursuitData::~PursuitData() {
    m_kPath.clear();
    m_pActor = 0;
    m_pQuarry = 0;
    m_bHasDestination = false;
}
