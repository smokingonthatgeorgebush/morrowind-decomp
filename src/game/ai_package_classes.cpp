// TES3::AIPackage and its kinds: construction and destruction.
#include <game/ai_package.h>
#include <float.h>
#include <new>
#include <ni/NiPoint3.h>

AIPackage::~AIPackage() {
    m_bDone = true;
    Release();
    m_iPackageType = -1;
}

AIPackageWander::~AIPackageWander() {
    Finalize();
    Release();
}

AIPackageTravel::~AIPackageTravel() {
    Finalize();
    Release();
}

AIPackageEscort::AIPackageEscort() {
    m_iPackageType = 2;
    m_bReset = true;
    *(NiPoint3*)m_afTargetPosition = NiPoint3::ZERO;
    m_afTargetPosition[0] = FLT_MAX;
    m_bMoving = false;
    m_bStarted = false;
    m_bReset = true;
    m_pPath = 0;
    m_pDestinationCell = 0;
    m_fStartGameHour = 0.0f;
    m_bDone = false;
}

AIPackageEscort::~AIPackageEscort() {
    Finalize();
    Release();
}

AIPackageFollow::~AIPackageFollow() {
    Finalize();
    if (m_pUnknown14) operator delete(m_pUnknown14);
    m_pUnknown14 = 0;
    m_iPackageType = -1;
}

AIPackageActivate::AIPackageActivate() {
    m_iPackageType = 4;
    m_bReset = true;
    m_bStarted = false;
    m_bDone = false;
}

AIPackageActivate::~AIPackageActivate() {
    Finalize();
    Release();
}
