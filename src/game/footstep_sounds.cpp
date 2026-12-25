// Finding the footstep sounds.
#include <stdlib.h>
#include <string.h>
#include <windows.h>
#include <game/data_handler.h>
#include <game/debug.h>
#include <game/footstep_sounds.h>
#include <game/sound_generator.h>
#include <game/string_buffer.h>

static inline Sound* GetDefaultSound(int iType) {
    return g_pDataHandler->GetNonDynamicData()->GetCreatureSound(0, iType);
}

void LoadFootstepSounds() {   // 0x0046c710
    char* pcVolume = g_kThreadSafeStringBuffer.Get();
    GetPrivateProfileStringA("General", "PC Footstep Volume", "1.0f", pcVolume, 0x104, ".\\Morrowind.ini");
    g_fPCFootstepVolume = (float)atof(pcVolume);

    g_apDefaultFootSounds[0] = GetDefaultSound(SOUND_GENERATOR_LEFT_FOOT);
    g_apDefaultFootSounds[1] = GetDefaultSound(SOUND_GENERATOR_RIGHT_FOOT);
    if (!g_apDefaultFootSounds[0]) ReportWarning("Need to add a generic sound for the default left foot.\r\n");
    if (!g_apDefaultFootSounds[1]) ReportWarning("Need to add a generic sound for the default right foot.\r\n");

    for (int i = 0; i < FOOT_SOUND_COUNT; i++) {
        if (strlen(g_apcFootSoundIDs[i])) {
            g_apFootSounds[i] = g_pDataHandler->GetNonDynamicData()->FindSound(g_apcFootSoundIDs[i]);
            if (!g_apFootSounds[i]) ReportWarning("Need to add a foot sound called \"%s\".\r\n", g_apcFootSoundIDs[i]);
        }
    }

    g_pDefaultMoanSound = GetDefaultSound(SOUND_GENERATOR_MOAN);
    g_pDefaultRoarSound = GetDefaultSound(SOUND_GENERATOR_ROAR);
    g_pDefaultScreamSound = GetDefaultSound(SOUND_GENERATOR_SCREAM);
    g_pDefaultLandSound = GetDefaultSound(SOUND_GENERATOR_LAND);
}
