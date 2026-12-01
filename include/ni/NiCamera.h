// NiCamera: a camera. Only the view frustum and one later pointer are
// declared so far.
#ifndef NI_CAMERA_H
#define NI_CAMERA_H

#include <ni/NiAVObject.h>

// NetImmerse's view frustum (camera space, near plane at distance 1).
class NiFrustum {
public:
    float m_fLeft, m_fRight, m_fTop, m_fBottom, m_fNear, m_fFar;
};

class NiCamera : public NiAVObject {
public:
    static NiObject* CreateObject();
    static const NiRTTI m_RTTI;

    void SetViewFrustum(const NiFrustum& kFrustum) {
        m_kViewFrustum.m_fLeft = kFrustum.m_fLeft;
        m_kViewFrustum.m_fRight = kFrustum.m_fRight;
        m_kViewFrustum.m_fTop = kFrustum.m_fTop;
        m_kViewFrustum.m_fBottom = kFrustum.m_fBottom;
        m_kViewFrustum.m_fNear = kFrustum.m_fNear;
        m_kViewFrustum.m_fFar = kFrustum.m_fFar;
    }

    char m_pad090[0x100 - 0x90];             // not declared yet
    NiFrustum m_kViewFrustum;                // +0x100
    char m_pad118[0x144 - 0x118];            // not declared yet
    NiPointer<NiRefObject> m_spUnknown144;   // +0x144
};
MW_ASSERT_OFFSET(NiCamera, m_kViewFrustum, 0x100);

#endif // NI_CAMERA_H
