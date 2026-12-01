// TES3::Dialogue: the built-in entries by type.
#include <game/dialogue.h>

Dialogue* GetDialogue(int iType, int iIndex) {
    if (iType >= 1 && iType <= 3 && iIndex >= 0 && iIndex < g_aiDialogueEntryCounts[iType]) return g_apDialogueEntries[iType][iIndex].m_pDialogue;
    return 0;
}
