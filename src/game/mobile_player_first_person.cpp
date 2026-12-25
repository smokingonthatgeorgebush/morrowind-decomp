// TES3::MobilePlayer: the first person body.
#include <math.h>
#include <game/mobile.h>
#include <game/ni_matrix.h>
#include <game/node_transform.h>
#include <game/reference.h>
#include <game/world_controller.h>
#include <ni/NiNode.h>

extern float g_fPlayerEyeHeight;   // 0x007d1558: 124 times the race's height; working name

static inline bool IsNearZero(float f) { return f > 0.0f ? f < 0.001f : -f < 0.001f; }
static inline float GetDeltaTime() { return g_pWorldController->m_fDeltaTime; }

// Places the body at the eyes and turns it with the arm camera. While the
// player attacks or casts it follows the camera all the way up and down,
// otherwise only three quarters; the timer blends from one to the other. The
// angle comes from the squared length of the view's horizontal part, where one
// would expect the length itself.
void MobilePlayer::UpdateFirstPersonBody() {   // 0x005684e0
    NiNode* pBody = m_pFirstPersonReference->m_spSceneNode;
    float fFollow = 0.75f;
    NiPoint3 kPosition = *GetReferencePosition();
    if ((unsigned char)IsAttackingOrCasting()) {
        fFollow = 1.0f;
    } else if (!IsNearZero(m_fArmFollowTimer)) {
        m_fArmFollowTimer -= GetDeltaTime();
        if (m_fArmFollowTimer <= 0.0f) m_fArmFollowTimer = 0.0f;
        else fFollow = (1.0f - (2.0f - m_fArmFollowTimer) * 0.5f) * 0.25f + 0.75f;
    }
    NiMatrix3 kCamera(NODE_TRANSFORM(g_pWorldController->m_kArmCamera.m_spCameraRoot)->GetLocalRotation());
    NiPoint3 kView(0.0f, 1.0f, 0.0f);
    kView = kCamera * kView;
    float fCosine = kView.x * kView.x;
    fCosine += kView.y * kView.y;
    if (fCosine < -1.0f) fCosine = -1.0f;
    else if (fCosine > 1.0f) fCosine = 1.0f;
    float fTilt = (float)acos(fCosine) * (1.0f - fFollow);
    if (kView.z < 0.0f) fTilt *= -1.0f;
    NiMatrix3 kTilt;
    kTilt.MakeXRotation(fTilt);
    NiMatrix3 kRotation(kCamera);
    kRotation = kRotation * kTilt;
    NODE_TRANSFORM(pBody)->SetLocalRotation(kRotation);
    kPosition.z += g_fPlayerEyeHeight;
    NODE_TRANSFORM(pBody)->m_kLocalPosition = kPosition;
}
