// WorldController::SelectNextMusicTrack.
#include <windows.h>
#include <stdio.h>
#include <string.h>
#include <game/util.h>
#include <game/string_buffer.h>
#include <game/world_controller.h>

// NOT MATCHING YET (0x00410ea0): VC6 keeps the pattern in ebp and gives the
// handle a stack slot; the original keeps both in esi (247 bytes against 249).
bool WorldController::SelectNextMusicTrack(int iSituation) {
    char* pcPath = g_kThreadSafeStringBuffer.Get();
    char* pcPattern = g_kThreadSafeStringBuffer.GetSecondary();
    int iCount;
    switch (iSituation) {
    case 0:
        iCount = m_iCountMusicTracksExplore;
        sprintf(pcPath, "Data Files/Music/Explore/");
        break;
    case 1:
    default:
        iCount = m_iCountMusicTracksBattle;
        sprintf(pcPath, "Data Files/Music/Battle/");
        break;
    }
    sprintf(pcPattern, "%s*.mp3", pcPath);
    HANDLE hFind;
    if (iCount) {
        int iTrack = TES3_Rand(0) % iCount + 1;
        WIN32_FIND_DATAA kData;
        hFind = FindFirstFileA(pcPattern, &kData);
        if (hFind != INVALID_HANDLE_VALUE) {
            while (--iTrack) {
                if (!FindNextFileA(hFind, &kData)) goto fail;
            }
            FindClose(hFind);
            strcat(pcPath, kData.cFileName);
            return true;
        }
    }
fail:
    // Original quirk: closes the handle even when no search was started.
    FindClose(hFind);
    return false;
}
