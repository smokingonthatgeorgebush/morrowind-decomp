// TES3::AnimationData: an actor's animation state (MWSE layout; MWSE's
// offsets for the timings are inconsistent, the ones here are the ones the
// code uses).
#ifndef GAME_ANIMATION_DATA_H
#define GAME_ANIMATION_DATA_H

#include <mw/common.h>
#include <ni/NiPoint3.h>
#include <ni/NiNode.h>

class NiNode;

class AnimationData {
public:
    float GetLipsyncLevel();                 // 0x0050f560: m_fLipsyncLevel
    ~AnimationData();   // 0x0046b830
    float GetActionTiming(unsigned char ucGroup, int iUnknown);   // 0x00470a70
    void UpdateTextKeys(int iUnknown);   // 0x0046e970: working name
    AnimationData();                         // 0x0046b7a0
    // Working names for the next two. Starts a group on one part of the body
    // at a point of its timing.
    void StartGroupAt(unsigned char ucGroup, int iAction, float fTiming, int iBodyPart);   // 0x00471a40
    void Update(float fUnknown, float fDeltaTime, float fTiming, int iUnknown1, int iUnknown2);   // 0x0046c860
    // -1 stops lip movement.
    void SetLipsyncLevel(float fLevel);      // 0x004706a0
    // Poses the head at fPhase (0-1) of morph iMorph: 0 talking, 1 blinking.
    // Working name.
    void SetHeadMorphPhase(int iMorph, float fPhase);   // 0x00470700
    // True when the animation group has a layer assigned. Working name.
    bool HasAnimGroupLayer(unsigned char ucGroup);   // 0x00470a50
    // MWSE TES3::AnimationData::playAnimationGroupForIndex.
    void PlayAnimationGroupForIndex(int iGroup, int iIndex, int iStartFlag, int iLoopCount);   // 0x00470ae0
    void AddFlags(unsigned int uiFlags);     // 0x0046c850: m_uiFlags |= uiFlags

    NiPoint3* FUN_00470400(NiPoint3* pResult, int i1, int i2);   // 0x00470400

    NiNode* m_pActorNode;                    // +0x000
    NiPointer<NiNode> m_spMovementRootNode;  // +0x004
    NiPoint3 m_kPositionDeltaMovementRoot;   // +0x008
    NiNode* m_pSpine1Node;                   // +0x014
    NiNode* m_pSpine2Node;                   // +0x018
    float m_fSpineAngle;                     // +0x01C
    NiNode* m_pHeadNode;                     // +0x020
    float m_fHeadLookTargetAngleX;           // +0x024
    float m_fHeadLookTargetAngleZ;           // +0x028
    float m_fHeadLookAngleX;                 // +0x02C
    float m_fHeadLookAngleZ;                 // +0x030
    float m_fHeadLookClosestDistance;        // +0x034
    signed char m_acCurrentAnimGroup[3];     // +0x038: lower body, upper body, shield arm
    int m_aiCurrentActionIndices[3];         // +0x03C
    int m_aiLoopCounts[3];                   // +0x048
    unsigned int m_uiFlags;                  // +0x054
    float m_afTiming[3];                     // +0x058
    float m_fDeltaTime;                      // +0x064
    void* m_apAnimationGroups[150];          // +0x068
    void* m_pKeyframeManager;                // +0x2C0
    void* m_apKeyframeLayers[9];             // +0x2C4: lower, upper and left arm sequences per layer
    void* m_pHeadGeometry;                   // +0x2E8
    float m_fLipsyncLevel;                   // +0x2EC
    float m_fTimeToNextBlink;                // +0x2F0
    float m_fHeadMorphTiming;                // +0x2F4
    float m_fTalkMorphStartTime;             // +0x2F8
    float m_fTalkMorphEndTime;               // +0x2FC
    float m_fBlinkMorphStartTime;            // +0x300
    float m_fBlinkMorphEndTime;              // +0x304
    int m_aiCurrentAnimGroupLayer[3];        // +0x308
    unsigned char m_aucAnimGroupLayerIndices[150];   // +0x314
    short m_asApproxRootTravelDistances[150];        // +0x3AA
    unsigned short m_usPatchedCastSpeed;     // +0x4D6
    float m_fMovementSpeed;                  // +0x4D8
    float m_fWeaponSpeed;                    // +0x4DC
    int m_aiCurrentSoundGenIndices[3];       // +0x4E0
    unsigned char m_aucAnimGroupSoundGenCounts[150];   // +0x4EC
    void** m_appAnimGroupSoundGens[150];     // +0x584
    unsigned char m_ucNextAnimGroup;         // +0x7DC
    int m_iNextLoopCounts;                   // +0x7E0
};
MW_ASSERT_OFFSET(AnimationData, m_fLipsyncLevel, 0x2EC);
MW_ASSERT_OFFSET(AnimationData, m_aucAnimGroupLayerIndices, 0x314);
MW_ASSERT_OFFSET(AnimationData, m_fMovementSpeed, 0x4D8);
MW_ASSERT_OFFSET(AnimationData, m_ucNextAnimGroup, 0x7DC);
MW_ASSERT_SIZE(AnimationData, 0x7E4);

#endif // GAME_ANIMATION_DATA_H
