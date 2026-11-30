// A small holder of an NiCamera and its frustum settings (working name
// CameraHelper). Code 0x004044d0-0x00404bda.
#include <mw/common.h>
#include <ni/NiRefObject.h>
#include <math.h>

// NetImmerse's view frustum (camera space, near plane at distance 1).
class NiFrustum {
public:
    float m_fLeft, m_fRight, m_fTop, m_fBottom, m_fNear, m_fFar;
};

class NiCamera : public NiRefObject {
public:
    void SetViewFrustum(const NiFrustum& kFrustum) {
        m_kViewFrustum.m_fLeft = kFrustum.m_fLeft;
        m_kViewFrustum.m_fRight = kFrustum.m_fRight;
        m_kViewFrustum.m_fTop = kFrustum.m_fTop;
        m_kViewFrustum.m_fBottom = kFrustum.m_fBottom;
        m_kViewFrustum.m_fNear = kFrustum.m_fNear;
        m_kViewFrustum.m_fFar = kFrustum.m_fFar;
    }
    char m_pad008[0x100 - 0x8];
    NiFrustum m_kViewFrustum;                // +0x100
    char m_pad118[0x144 - 0x118];
    NiPointer<NiRefObject> m_spUnknown144;   // +0x144
};

extern float DAT_007c47f8;   // smallest near plane distance
extern float DAT_007c47fc;   // largest far/near ratio

#define DEG_TO_RAD 0.017453292f

// VC6 does not fold const floats: they are loaded from .rdata.
static const float s_fZero = 0.0f;

class CameraHelper {
public:
    CameraHelper();
    ~CameraHelper();
    void Reset();
    void ReleaseUnknown();
    void Shutdown();
    void UpdateFrustum();

    NiPointer<NiCamera> m_spCamera;       // +0x00
    NiPointer<NiRefObject> m_spUnknown;   // +0x04
    float m_fFov;                         // +0x08
    float m_fNear;                        // +0x0C
    float m_fFar;                         // +0x10
    int m_iWidth;                         // +0x14
    int m_iHeight;                        // +0x18
};
MW_ASSERT_SIZE(CameraHelper, 0x1C);

CameraHelper::CameraHelper() {
    Reset();
}

CameraHelper::~CameraHelper() {
    if (m_spCamera) {
        Reset();
    }
}

void CameraHelper::Reset() {
    m_fFov = s_fZero;
    m_fNear = s_fZero;
    m_fFar = s_fZero;
    m_iWidth = 0;
    m_iHeight = 0;
    m_spCamera = 0;
    m_spUnknown = 0;
}

void CameraHelper::Shutdown() {
    if (m_spCamera) {
        Reset();
    }
}

// NOT MATCHING YET (0x00404960, 200 bytes; this version is 178). The logic is
// right; the original spills the field of view and -tan to the stack and
// computes bottom before top, which this source does not reproduce yet.
void CameraHelper::UpdateFrustum() {
    float fFov = m_fFov * DEG_TO_RAD;
    NiFrustum kFrustum;
    kFrustum.m_fFar = m_fFar;
    kFrustum.m_fNear = m_fNear;
    float fTan = (float)tan(fFov * 0.5f);
    kFrustum.m_fLeft = -fTan;
    kFrustum.m_fRight = fTan;
    kFrustum.m_fBottom = m_iHeight * kFrustum.m_fLeft / m_iWidth;
    kFrustum.m_fTop = m_iHeight * fTan / m_iWidth;
    float fMinNear = kFrustum.m_fFar / DAT_007c47fc;
    if (kFrustum.m_fNear < fMinNear) kFrustum.m_fNear = fMinNear;
    if (kFrustum.m_fNear < DAT_007c47f8) kFrustum.m_fNear = DAT_007c47f8;
    m_spCamera->SetViewFrustum(kFrustum);
}

void CameraHelper::ReleaseUnknown() {
    m_spUnknown = 0;
    if (m_spCamera) {
        m_spCamera->m_spUnknown144 = 0;
    }
}
