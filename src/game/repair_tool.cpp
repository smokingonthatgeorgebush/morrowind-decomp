// TES3::RepairTool: construction and destruction.
#include <stdlib.h>
#include <string.h>
#include <game/repair_tool.h>

RepairTool::RepairTool() {
    memset(m_szModel, 0, sizeof(m_szModel));
    memset(m_szName, 0, sizeof(m_szName));
    memset(m_szIcon, 0, sizeof(m_szIcon));
    m_pcScript = 0;
    memset(&m_fWeight, 0, 16);   // weight, value, quality and condition
    m_kObjectType.m_iType = 0x41504552;   // REPA
    SetSharedStrings(true);
}

RepairTool::~RepairTool() {
    if (!GetSharedStrings() && m_pcScript) free(m_pcScript);
}
