// TES3::AnimationGroup: the timing of one animation group in a model's text
// keys (MWSE layout).
#ifndef GAME_ANIMATION_GROUP_H
#define GAME_ANIMATION_GROUP_H

#include <game/object.h>

class Sound;

class AnimationGroup : public BaseObject {
public:
    // A sound that plays when the group reaches a frame.
    struct SoundGenKey {
        int m_iFrame;                              // +0x00
        float m_fTime;                             // +0x04: set by CalculateTimes
        unsigned char m_ucVolume;                  // +0x08
        float m_fPitch;                            // +0x0C
        Sound* m_pSound;                           // +0x10
    };

    // Turns the frames of the actions and sounds into seconds. Working name.
    void CalculateTimes();                         // 0x00492b70
    // 0, with a warning, for an action the group does not have. Working name.
    float GetActionTime(int iAction);              // 0x00492ce0

    // The first three do nothing for a key that does not exist. Working names.
    void SetSoundFrame(unsigned int uiKey, int iFrame);     // 0x00492ae0
    void SetSound(unsigned int uiKey, Sound* pSound);       // 0x00492b00
    void SetSoundPitch(unsigned int uiKey, float fPitch);   // 0x00492b50
    SoundGenKey* GetSoundGenKey(unsigned int uiKey);        // 0x00492c50: null past the end
    unsigned int GetSoundGenCount() const { return m_uiSoundGenCount; }

    unsigned char m_ucGroup;                       // +0x10: ANIM_GROUP_*
    unsigned int m_uiActionCount;                  // +0x14
    int* m_piActionFrames;                         // +0x18
    float* m_pfActionTimes;                        // +0x1C: null until CalculateTimes
    AnimationGroup* m_pNextGroup;                  // +0x20
    unsigned int m_uiSoundGenCount;                // +0x24
    SoundGenKey* m_pSoundGenKeys;                  // +0x28
};
MW_ASSERT_OFFSET(AnimationGroup, m_pSoundGenKeys, 0x28);
MW_ASSERT_SIZE(AnimationGroup, 0x2C);

// Deletes a list of them. Working name.
void DeleteAnimationGroups(AnimationGroup* pGroups);   // 0x004c3ae0

#endif // GAME_ANIMATION_GROUP_H
