// TES3::Misc: the gold piles' values.
#include <stdio.h>
#include <string.h>
#include <game/misc_item.h>
#include <game/string_buffer.h>

int Misc_GetGoldStackCount(Misc* pMisc) {
    if (pMisc->m_kObjectType.Get() == 0x4353494D /* MISC */) {
        char* pcBuffer = g_kThreadSafeStringBuffer.Get();
        sprintf(pcBuffer, "%s", pMisc->GetObjectID());
        if (!_strnicmp(pcBuffer, "Gold_", 5)) {
            for (int i = 1; i < 5; i++) {
                if (pMisc == g_akGoldData[i].m_pObject) return g_akGoldData[i].m_iValue;
            }
        }
    }
    return 1;
}
