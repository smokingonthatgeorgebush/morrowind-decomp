// MobileActor: turning aside from what is in the way.
#include <math.h>
#include <game/combat_session.h>
#include <game/mobile.h>

float GetHeading(NiPoint3 kDirection);   // 0x00548c50

#define PI 3.1415927f

// Turns to go along a wall with this normal, on the side that is the smaller
// turn, and holds back attacks for a moment. The turn itself never uses an
// override of SetFacing. Working name.
void MobileActor::SteerAlong(NiPoint3 kNormal) {   // 0x00548af0
    float fFacing = GetFacing();
    float fHeading = GetHeading(kNormal);
    float fOffset = PI - fHeading;
    fHeading += fOffset;
    fFacing += fOffset;
    if (fFacing < 0.0f) fFacing += 2.0f * PI;
    if (fFacing >= 2.0f * PI) fFacing -= 2.0f * PI;
    float fTurn = fFacing - fHeading;
    if (fTurn < 0.0f) fTurn = -(fTurn + PI / 2.0f);
    else if (fTurn > 0.0f) fTurn = -(fTurn - PI / 2.0f);
    if ((float)fabs(fTurn) < 0.001f) {
        if (GetFacing() == 0.0f) SetFacing(0.1f);
        if (fTurn < 0.0f) MobileActor::SetFacing(GetFacing() * 1.5f);
        else MobileActor::SetFacing(GetFacing() * 0.5f);
    } else {
        MobileActor::SetFacing(GetFacing() + fTurn);
    }
    float fSpeed = GetCurrentMoveSpeed(this);
    if (fSpeed < 100.0f) fSpeed = 100.0f;
    m_fUnknownC4 = 500.0f / fSpeed * 0.1f + 0.25f;
}
