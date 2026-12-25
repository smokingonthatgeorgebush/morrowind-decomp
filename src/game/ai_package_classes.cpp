// TES3::AIPackage and its kinds: construction and destruction.
#include <game/ai_package.h>
#include <float.h>
#include <new>
#include <ni/NiPoint3.h>

AIPackage::~AIPackage() {
    m_bDone = true;
    Release();
    m_iPackageType = AI_PACKAGE_NONE;
}

AIPackageWander::AIPackageWander() {
    m_iPackageType = AI_PACKAGE_WANDER;
    m_bReset = true;
    m_kTargetPosition = NiPoint3::ZERO;
    m_bMoving = false;
    m_bIdling = false;
    m_bStarted = false;
    m_bReset = true;
    m_bUnknown4F = false;
    m_pDestinationCell = 0;
    m_iUnknown54 = 0;
    m_pPath = 0;
    m_kTargetPosition.x = FLT_MAX;
    m_kStayPoint = NiPoint3::ZERO;
    m_kStayPoint.x = FLT_MAX;
    m_sUnknown4C = 0;
    m_fStartGameHour = 0.0f;
    for (int i = 1; i <= 8; ++i) {
        m_aIdles[i - 1].m_ucIdle = i;
        m_aIdles[i - 1].m_iChance = 5;
    }
    m_bDone = false;
}

AIPackageTravel::AIPackageTravel(float x, float y, float z) {
    m_bReset = true;
    m_iPackageType = AI_PACKAGE_TRAVEL;
    m_kTargetPosition = NiPoint3::ZERO;
    m_kTargetPosition.x = FLT_MAX;
    m_kUnknown4C = NiPoint3::ZERO;
    m_kUnknown4C.x = FLT_MAX;
    m_bReset = true;
    m_bMoving = false;
    m_bStarted = false;
    m_pPath = 0;
    m_pDestinationCell = 0;
    m_bDone = false;
    m_kStayPoint = NiPoint3::ZERO;
    m_kStayPoint.x = x;
    m_kStayPoint.y = y;
    m_kStayPoint.z = z;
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
    m_iPackageType = AI_PACKAGE_ESCORT;
    m_bReset = true;
    m_kTargetPosition = NiPoint3::ZERO;
    m_kTargetPosition.x = FLT_MAX;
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

AIPackageFollow::AIPackageFollow() {
    m_iPackageType = AI_PACKAGE_FOLLOW;
    m_kTargetPosition = NiPoint3::ZERO;
    m_kTargetPosition.x = FLT_MAX;
    m_bStarted = false;
    m_bReset = true;
    m_fStartGameHour = 0.0f;
    m_pDestinationCell = 0;
    m_bMoving = false;
    m_kPoints.clear();
    m_bDone = false;
}

AIPackageFollow::~AIPackageFollow() {
    Finalize();
    if (m_pStartPosition) operator delete(m_pStartPosition);
    m_pStartPosition = 0;
    m_iPackageType = AI_PACKAGE_NONE;
}

AIPackageActivate::AIPackageActivate() {
    m_iPackageType = AI_PACKAGE_ACTIVATE;
    m_bReset = true;
    m_bStarted = false;
    m_bDone = false;
}

AIPackageActivate::~AIPackageActivate() {
    Finalize();
    Release();
}
