// TES3::Misc: construction, destruction and the gold piles' values.
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <game/misc_item.h>
#include <game/string_buffer.h>
#include <game/util.h>

Misc::Misc() {
    m_pcModel = 0;
    m_pcName = 0;
    m_pScript = 0;
    m_pcIcon = 0;
    TES3_SetStringSlot(&m_pcModel, 0);
    TES3_SetStringSlot(&m_pcName, 0);
    m_pScript = 0;
    TES3_SetStringSlot(&m_pcIcon, 0);
    memset(&m_fWeight, 0, 12);   // weight, value, flags
    m_kObjectType.m_iType = 0x4353494D;   // MISC
    SetSharedStrings(true);
}

Misc::~Misc() {
    TES3_SetStringSlot(&m_pcModel, 0);
    TES3_SetStringSlot(&m_pcName, 0);
    TES3_SetStringSlot(&m_pcIcon, 0);
    if (!GetSharedStrings() && m_pScript) free(m_pScript);
}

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
