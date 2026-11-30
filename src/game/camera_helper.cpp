// A small holder of an NiCamera and its frustum settings (working name
// CameraHelper). Code 0x004044d0-0x00404bda.
#include <mw/common.h>
#include <ni/NiRefObject.h>

class NiCamera : public NiRefObject {
public:
    char m_pad008[0x144 - 0x8];
    NiPointer<NiRefObject> m_spUnknown144;   // +0x144
};

// VC6 does not fold const floats: they are loaded from .rdata.
static const float s_fZero = 0.0f;

class CameraHelper {
public:
    CameraHelper();
    ~CameraHelper();
    void Reset();
    void ReleaseUnknown();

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

void CameraHelper::ReleaseUnknown() {
    m_spUnknown = 0;
    if (m_spCamera) {
        m_spCamera->m_spUnknown144 = 0;
    }
}
