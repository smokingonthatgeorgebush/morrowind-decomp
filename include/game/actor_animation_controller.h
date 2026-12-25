// Actor animation: the controllers that drive an actor's AnimationData
// (MWSE layouts).
#ifndef GAME_ACTOR_ANIMATION_CONTROLLER_H
#define GAME_ACTOR_ANIMATION_CONTROLLER_H

#include <game/ni_matrix.h>
#include <ni/NiAVObject.h>
#include <ni/NiMaterialProperty.h>
#include <ni/NiPoint3.h>
#include <mw/common.h>
#include <game/animation_data.h>

class MobileActor;
class NiNode;
class NiPoint3;

// Applies an alpha to a scene graph. Working name.
void SetNodeAlpha(NiNode* pNode, float fAlpha);      // 0x00467790

class ActorAnimationController {
public:
    ActorAnimationController();                  // 0x0053da30
    virtual ~ActorAnimationController();         // 0x0053dcb0
    // Working names.
    virtual void VirtualSlot04(float fDeltaTime);
    virtual void VirtualSlot08();
    virtual void VirtualSlot0C();
    virtual void AttachModel(NiNode* pNode);     // 0x10: SetModelNode, or the player's
    void SetMobileActor(MobileActor* pActor);    // 0x0053de70: with its reference and animation
    void SetUnknown70(NiMatrix3 kMatrix);         // 0x0045e9b0: copies into m_kUnknown70

    void StartAttackAnimation(float fSwing);     // 0x005411c0 (MWSE name)
    void StartCastAnimation();                   // 0x00541a90 (MWSE name)
    void CastAnimationStateMachine();            // 0x00541c30
    float GetOpacity();                          // 0x00542130
    // Turns the actor to face another, or away from it. Working names.
    void FaceActor(MobileActor* pTarget, bool bAway);        // 0x0053ef10
    void FacePoint(NiPoint3* pPoint, bool bAway);            // 0x0053ef60
    // Slows the playback when close to where the actor is going.
    void SetApproachSpeed(float fDistance);                  // 0x0053ec70
    void Reset();                                            // 0x0053ddc0
    void RefreshAnimationData();                             // 0x0053deb0
    void GetMovementDelta(NiPoint3* pResult);                // 0x0053eed0
    // Holds the attack, striking when the swing is let go or is long enough.
    void UpdateAttackSwing(bool bReleased);                  // 0x00541460
    void ReleaseAttackSwing();                               // 0x00541530
    void SwingAnimationStateMachine();                                     // 0x005415f0
    void MovementPhysics();                                     // 0x0053e270
    void SelectActorAnimation();                                     // 0x0053f2d0
    void ActionDataStateMachine();                                     // 0x0053fba0
    void SelectMovementAnimationAndUpdate(float fDeltaTime, int iUnknown);       // 0x00540a90
    float CalculateMovementSpeed();              // 0x0053e1a0
    void SetOpacity(float fOpacity);             // 0x00542030
    float GetFacingTo(NiPoint3* pPoint);         // 0x0053efa0: working name, radians
    void OnActorDeath();                           // 0x0053f120: working name; called when its actor dies
    // Working names.
    bool TurnToward(NiPoint3* pFrom, NiPoint3* pTo, bool bExact);   // 0x0053ed30
    // Plays idle iIdle (1 to 8). Working name.
    void PlayIdle(int iIdle, bool bExact);       // 0x0053ded0
    void StopTurning();                          // 0x0053e020
    void ProcessActions(float fDeltaTime);       // 0x0053e070
    void UpdateSounds();                         // 0x0053e160
    void SetModelNode(NiNode* pNode);            // 0x00542150
    // Virtuals, declared as plain methods. Working names.
    void UpdateRotation();                       // 0x0053eeb0
    NiMatrix3 GetRotation();                     // 0x0053f100

    // include/ni does not declare NiMaterialProperty as an NiProperty yet.
    NiMaterialProperty* GetMaterial() { return (NiMaterialProperty*)m_spMaterialProperty.m_pObject; }

    unsigned char m_ucUseAnimationDelta;         // +0x04
    char m_pad05[3];
    unsigned char m_ucAttackAnimGroup;           // +0x08: of the attack or cast; 0xFF for none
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
    NiPointer<NiProperty> m_spAlphaProperty;     // +0x40
    NiPointer<NiProperty> m_spMaterialProperty;  // +0x44: an NiMaterialProperty
    NiPointer<NiProperty> m_spVertexColorProperty;   // +0x48
    NiMatrix3 m_kRotation;                       // +0x4C
    NiMatrix3 m_kUnknown70;                      // +0x70
    char m_pad94[0x98 - 0x94];
    unsigned char m_ucUnknown98;                 // +0x98: 0xFF when reset
    unsigned char m_ucUnknown99;                 // +0x99
    bool m_bTurning;                             // +0x9A: working name
    char m_pad9B;
    int m_iUnknown9C;                            // +0x9C
    int m_iUnknownA0;                            // +0xA0
    char m_padA4[0xD4 - 0xA4];
};
MW_ASSERT_OFFSET(ActorAnimationController, m_pMobileActor, 0x38);
MW_ASSERT_OFFSET(ActorAnimationController, m_spMaterialProperty, 0x44);
MW_ASSERT_SIZE(ActorAnimationController, 0xD4);

class PlayerAnimationController : public ActorAnimationController {
public:
    PlayerAnimationController();                 // 0x00542290
    virtual ~PlayerAnimationController();        // 0x005423f0
    bool GetIs3rdPerson();                       // 0x0050fc50: m_bIs3rdPerson
    void SetSwitchPOVMode(unsigned char ucMode); // 0x0050fc60: m_ucSwitchPOVMode
    void SetVanityCameraState(int iState);               // 0x00542530
    // The body's rotation, with the look pitch unless swimming, flying or
    // without collision. Working name.
    NiMatrix3* GetPlayerRotation(NiMatrix3* pResult);   // 0x00543a40
    // Overrides of the controller's virtuals. Working names.
    void ProcessPlayerActions(float fDeltaTime); // 0x005439c0
    void UpdatePlayerSounds();                   // 0x00542e20
    void UpdateCameraPosition();                 // 0x00542e60 (MWSE name)
    void SetPlayerModelNode(NiNode* pNode);      // 0x00543b30
    void ResetCamera();                          // 0x005424c0
    void SyncRotation();                         // 0x005438f0
    void UpdateCameraMode();                     // 0x00542570

    void* m_pFirstPersonHeadCameraNode;          // +0xD4
    float m_afCameraOffset[3];                   // +0xD8
    struct NiPick* m_pPickData;                  // +0xE4
    bool m_bIs3rdPerson;                         // +0xE8
    unsigned char m_ucSwitchPOVMode;             // +0xE9
    bool m_bAllowVerticalAirControl;             // +0xEA
    char m_padEB;
    int m_iVanityCameraEnabled;                  // +0xEC
    bool m_bUnknownF0;                           // +0xF0
    char m_padF1[3];
    int m_iUnknownF4;                            // +0xF4
    int m_iUnknownF8;                            // +0xF8
    int m_iUnknownFC;                            // +0xFC
    char m_pad100[0x124 - 0x100];
};
MW_ASSERT_OFFSET(PlayerAnimationController, m_iVanityCameraEnabled, 0xEC);
MW_ASSERT_SIZE(PlayerAnimationController, 0x124);

#endif // GAME_ACTOR_ANIMATION_CONTROLLER_H
