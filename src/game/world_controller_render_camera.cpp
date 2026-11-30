// TES3 WorldControllerRenderCamera::CameraData (see camera_data.cpp).
#include <mw/common.h>

class CameraData {
public:
    void SetFOV(float fFov);
    void UpdateFrustum();
    char m_pad00[8];
    float m_fFov;   // +0x08
};

void CameraData::SetFOV(float fFov) {
    m_fFov = fFov;
    UpdateFrustum();
}
