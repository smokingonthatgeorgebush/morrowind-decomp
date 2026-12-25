// The points of a path as a save game stores them.
#include <string.h>
#include <game/path_points_save.h>
#include <game/string_buffer.h>
#include <game/tes3_file.h>

// As many points as fit into a string buffer; the rest are not saved.
enum { SAVED_POINTS_SIZE = 0x1000, MAX_SAVED_POINTS = SAVED_POINTS_SIZE / sizeof(NiPoint3) };

// NOT MATCHING YET (0x00576aa0): 13 bytes differ, all of them ebx and ebp the
// other way round (the list and the buffer). Tried other loops, counters and
// null checks, a const list, and the buffer as char*.
void SavePathPoints(TES3File* pFile, std::list<NiPoint3>* pPoints) {   // 0x00576aa0
    if (!pPoints) return;
    unsigned int uiCount = pPoints->size();
    if (!uiCount) return;
    if (uiCount * sizeof(NiPoint3) > SAVED_POINTS_SIZE) uiCount = MAX_SAVED_POINTS;
    pFile->WriteChunkData('CPWP', &uiCount, sizeof(uiCount));
    NiPoint3* pSaved = (NiPoint3*)g_kThreadSafeStringBuffer.GetTertiary();
    memset(pSaved, 0, SAVED_POINTS_SIZE);
    unsigned int i = 0;
    for (std::list<NiPoint3>::iterator it = pPoints->begin(); it != pPoints->end(); ++it) {
        pSaved[i++] = *it;
        if (i == uiCount) break;
    }
    pFile->WriteChunkData('SPWP', pSaved, uiCount * sizeof(NiPoint3));
}
