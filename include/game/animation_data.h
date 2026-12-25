// TES3::AnimationData: an actor's animation state (MWSE layout; MWSE's
// offsets for the timings are inconsistent, the ones here are the ones the
// code uses).
#ifndef GAME_ANIMATION_DATA_H
#define GAME_ANIMATION_DATA_H

#include <mw/common.h>
#include <game/anim_group.h>
#include <game/animation_group.h>
#include <ni/NiPoint3.h>
#include <ni/NiNode.h>

class KeyframeManager;
class KeyframeSequence;
struct KeyframeDefinition;

// The parts of the body that animate on their own.
enum { ANIM_PART_LOWER_BODY, ANIM_PART_UPPER_BODY, ANIM_PART_LEFT_ARM, ANIM_PART_COUNT };

// Where keyframes come from; the names are those of their sequences.
enum { ANIM_LAYER_SPECIAL, ANIM_LAYER_FEMALE_BASE, ANIM_LAYER_MALE_BASE, ANIM_LAYER_COUNT };

// How to start a group that is not an attack: after the one that is playing, at
// once, or at once from the start of its loop. Attacks have other values.
enum { ANIM_START_QUEUED = 0, ANIM_START_AT_ONCE = 1, ANIM_START_AT_ONCE_LOOP = 2 };

// The actions of a group that is not an attack, by number.
enum { ANIM_ACTION_LOOP_STOP = 3 };

// The head's model has keyframes for talking and for blinking, one after the
// other, between text keys.
enum { HEAD_MORPH_TALK, HEAD_MORPH_BLINK };
struct HeadMorph {
    float m_fStartTime;
    float m_fEndTime;
};

class AnimationData {
public:
    AnimationData();                         // 0x0046b7a0
    ~AnimationData();                        // 0x0046b830

    // Sets the model, finds its bones and adds the keyframes of one layer (see
    // SetLayerKeyframes). False if the layer has some already. Working name.
    bool SetActorNode(KeyframeDefinition* pKeyframes, NiNode* pActorNode, bool bByPart, int iLayer);   // 0x0046b950
    // Splits the keyframes by body part if bByPart. MWSE name.
    bool SetLayerKeyframes(KeyframeDefinition* pKeyframes, int iLayer, bool bByPart);   // 0x0046ba30
    // False if a part has no keyframes. Working name.
    bool SplitSequence(KeyframeSequence** apSequences, int iLayer);   // 0x0046bb50
    // Moves the movement of the root bone to a node of its own. The name is from
    // its warning.
    void MakeInPlace(KeyframeSequence* pSequence);   // 0x0046bd50
    // Adds a list of groups, all from one layer, with their sounds in order. MWSE name.
    void MergeAnimGroups(AnimationGroup* pGroup, int iLayer);   // 0x004708d0
    void CalculateRootTravelDistance(unsigned char ucGroup);     // 0x0046fd80: working name
    // The model of the head, whose shapes talk and blink. MWSE name.
    void SetHeadNode(NiNode* pHead);         // 0x004704b0

    // The time of one of the group's actions, in seconds. Working name.
    float GetActionTiming(unsigned char ucGroup, int iAction);   // 0x00470a70
    // iStartFlag is ANIM_START_* for a group that is not an attack, else the
    // step of the attack. MWSE name.
    void PlayAnimationGroupForIndex(unsigned char ucGroup, int iBodyPart, int iStartFlag, int iLoopCount);   // 0x00470ae0
    // Working names for the next four. Starts a group on one part of the body
    // at a point of its timing; iAction is -1 for one that has no actions.
    void StartGroupAt(unsigned char ucGroup, int iAction, float fTiming, int iBodyPart);   // 0x00471a40
    // Starts the current group of a body part.
    void StartCurrentGroup(int iBodyPart, int iStep);   // 0x00470df0
    // Poses the model after a group starts on the lower body, in step with the
    // upper body if that has the same one.
    void PoseLowerBody(unsigned char ucGroup, int iBodyPart, int iStartFlag);   // 0x00470d40
    void Update(class Reference* pReference, float fDeltaTime, float fTiming, int iUnknown1, int iUnknown2);   // 0x0046c860
    void UpdateTextKeys(int iUnknown);       // 0x0046e970: working name
    // Turns the head of pReference, whose animation this is, to pTarget (MWSE).
    void HeadTracking(Reference* pReference, Reference* pTarget);   // 0x0046f910
    bool HasAnimGroupLayer(unsigned char ucGroup);   // 0x00470a50: working name

    // Adds how far the root bone moved from *pPosition, unless
    // bPositionOnly, and sets *pPosition to where it is. MWSE name.
    void UpdateMovementDelta(float fTiming, NiPoint3* pPosition, bool bPositionOnly);   // 0x00470320
    // How far the animation moved the actor; turned with the model if
    // bRotate, and without the height if bFlat. False without a model.
    bool GetMovementDelta(NiPoint3* pResult, bool bRotate, bool bFlat);   // 0x00470400: working name

    float GetLipsyncLevel();                 // 0x0050f560: m_fLipsyncLevel
    // -1 stops lip movement.
    void SetLipsyncLevel(float fLevel);      // 0x004706a0
    // Poses the head at fPhase (0-1) of HEAD_MORPH_*. Working name.
    void SetHeadMorphPhase(int iMorph, float fPhase);   // 0x00470700
    // Moves the lips by the lipsync level, or blinks from time to time. Working
    // name.
    void UpdateHeadMorph();                  // 0x00470780

    void AddFlags(unsigned int uiFlags);     // 0x0046c850: m_uiFlags |= uiFlags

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
    AnimationGroup* m_apAnimationGroups[ANIM_GROUP_COUNT];   // +0x068
    KeyframeManager* m_pKeyframeManager;     // +0x2C0
    KeyframeSequence* m_apKeyframeLayers[ANIM_LAYER_COUNT][ANIM_PART_COUNT];   // +0x2C4
    NiAVObject* m_pHeadGeometry;             // +0x2E8
    float m_fLipsyncLevel;                   // +0x2EC
    float m_fTimeToNextBlink;                // +0x2F0
    float m_fHeadMorphTiming;                // +0x2F4
    HeadMorph m_akHeadMorphs[2];             // +0x2F8: by HEAD_MORPH_*
    int m_aiCurrentAnimGroupLayer[3];        // +0x308
    signed char m_acAnimGroupLayers[ANIM_GROUP_COUNT];   // +0x314: the ANIM_LAYER_* each group is in, or -1
    short m_asApproxRootTravelDistances[150];        // +0x3AA
    unsigned short m_usPatchedCastSpeed;     // +0x4D6
    float m_fMovementSpeed;                  // +0x4D8
    float m_fWeaponSpeed;                    // +0x4DC
    int m_aiCurrentSoundGenIndices[3];       // +0x4E0
    unsigned char m_aucAnimGroupSoundGenCounts[150];   // +0x4EC
    AnimationGroup::SoundGenKey** m_appAnimGroupSoundGens[ANIM_GROUP_COUNT];   // +0x584
    unsigned char m_ucNextAnimGroup;         // +0x7DC
    int m_iNextLoopCounts;                   // +0x7E0
};
MW_ASSERT_OFFSET(AnimationData, m_fLipsyncLevel, 0x2EC);
MW_ASSERT_OFFSET(AnimationData, m_acAnimGroupLayers, 0x314);
MW_ASSERT_OFFSET(AnimationData, m_fMovementSpeed, 0x4D8);
MW_ASSERT_OFFSET(AnimationData, m_ucNextAnimGroup, 0x7DC);
MW_ASSERT_SIZE(AnimationData, 0x7E4);

#endif // GAME_ANIMATION_DATA_H
