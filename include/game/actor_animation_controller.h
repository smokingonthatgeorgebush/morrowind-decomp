// Actor animation: the controllers that drive an actor's AnimationData
// (MWSE layouts).
#ifndef GAME_ACTOR_ANIMATION_CONTROLLER_H
#define GAME_ACTOR_ANIMATION_CONTROLLER_H

#include <mw/common.h>
#include <game/animation_data.h>

class MobileActor;
class NiMaterialProperty;

class ActorAnimationController {
public:
    virtual ~ActorAnimationController();

    void CastAnimationStateMachine();            // 0x00541c30
    float GetOpacity();                          // 0x00542130
    void FUN_0053f120();                         // called when its actor dies

    unsigned char m_ucUseAnimationDelta;         // +0x04
    char m_pad05[3];
    signed char m_cAnimGroupUnknown;             // +0x08
    char m_pad09[3];
    int m_iPlaybackType;                         // +0x0C
    float m_fAttackFollowTiming;                 // +0x10
    float m_fRemainingBlockTime;                 // +0x14
    float m_fStartTime;                          // +0x18
    float m_fMinAttackTiming;                    // +0x1C
    float m_fMaxAttackTiming;                    // +0x20
    float m_fMinHitTiming;                       // +0x24
    float m_fHitTiming;                          // +0x28
    float m_fStrikeWhenAttackSwingReaches;       // +0x2C
    float m_fAttachTiming;                       // +0x30
    float m_fSpeedMultiplier;                    // +0x34
    MobileActor* m_pMobileActor;                 // +0x38
    AnimationData* m_pAnimationData;             // +0x3C
    void* m_pAlphaProperty;                      // +0x40 (an NiPointer)
    NiMaterialProperty* m_pMaterialProperty;     // +0x44 (an NiPointer)
    void* m_pVertexColorProperty;                // +0x48 (an NiPointer)
    char m_pad4C[0xD4 - 0x4C];
};
MW_ASSERT_OFFSET(ActorAnimationController, m_pMobileActor, 0x38);
MW_ASSERT_OFFSET(ActorAnimationController, m_pMaterialProperty, 0x44);
MW_ASSERT_SIZE(ActorAnimationController, 0xD4);

class PlayerAnimationController : public ActorAnimationController {
public:
    void FUN_00542530(int iState);               // sets the vanity camera state

    void* m_pFirstPersonHeadCameraNode;          // +0xD4
    float m_afCameraOffset[3];                   // +0xD8
    void* m_pPickData;                           // +0xE4
    bool m_bIs3rdPerson;                         // +0xE8
    unsigned char m_ucSwitchPOVMode;             // +0xE9
    bool m_bAllowVerticalAirControl;             // +0xEA
    char m_padEB;
    int m_iVanityCameraEnabled;                  // +0xEC
};
MW_ASSERT_OFFSET(PlayerAnimationController, m_iVanityCameraEnabled, 0xEC);

#endif // GAME_ACTOR_ANIMATION_CONTROLLER_H
