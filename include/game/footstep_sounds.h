// The sounds of footsteps, and the ones creatures without their own make.
#ifndef GAME_FOOTSTEP_SOUNDS_H
#define GAME_FOOTSTEP_SOUNDS_H

class Sound;

// By what is worn on the feet; the order of g_apcFootSoundIDs.
enum {
    FOOT_SOUND_BARE_LEFT,
    FOOT_SOUND_BARE_RIGHT,
    FOOT_SOUND_LIGHT_LEFT,
    FOOT_SOUND_LIGHT_RIGHT,
    FOOT_SOUND_MEDIUM_LEFT,
    FOOT_SOUND_MEDIUM_RIGHT,
    FOOT_SOUND_HEAVY_LEFT,
    FOOT_SOUND_HEAVY_RIGHT,
    FOOT_SOUND_WATER_LEFT,
    FOOT_SOUND_WATER_RIGHT,
    FOOT_SOUND_COUNT
};

// Working names.
extern float g_fPCFootstepVolume;                         // 0x00788a20: Morrowind.ini [General] PC Footstep Volume
extern const char* g_apcFootSoundIDs[FOOT_SOUND_COUNT];   // 0x007889f8
extern Sound* g_apFootSounds[FOOT_SOUND_COUNT];           // 0x007c86e0
// For a creature without a sound of its own.
extern Sound* g_apDefaultFootSounds[2];                   // 0x007c86d8: left and right
extern Sound* g_pDefaultMoanSound;                        // 0x007c86c8
extern Sound* g_pDefaultRoarSound;                        // 0x007c873c
extern Sound* g_pDefaultScreamSound;                      // 0x007c85f8
extern Sound* g_pDefaultLandSound;                        // 0x007c8668

void LoadFootstepSounds();                                // 0x0046c710: working name

#endif // GAME_FOOTSTEP_SOUNDS_H
