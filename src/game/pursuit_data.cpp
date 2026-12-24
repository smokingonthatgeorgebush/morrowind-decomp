// The path an actor follows while pursuing another. Working names.
#include <game/mobile.h>

PursuitData::PursuitData(const SavedPursuit* pSaved, MobileActor* pActor) {
    m_aucUnknown15[0] = 0;
    m_aucUnknown15[1] = 0;
    m_aucUnknown15[2] = 0;
    m_aucUnknown15[3] = 0;
    m_kUnknown28 = pSaved->m_kUnknown04;
    m_ucUnknown14 = pSaved->m_ucUnknown00;
    m_pActor = pActor;
    m_pQuarry = 0;
    m_kPath.clear();
}

PursuitData::~PursuitData() {
    m_kPath.clear();
    m_pActor = 0;
    m_pQuarry = 0;
    m_ucUnknown14 = 0;
}
