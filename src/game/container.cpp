// TES3::Container: destruction.
#include <stdlib.h>
#include <game/container.h>
#include <game/util.h>

Container::~Container() {
    TES3_SetStringSlot(&m_pcModel, 0);
    TES3_SetStringSlot(&m_pcName, 0);
    if (!GetSharedStrings() && m_pcScript) free(m_pcScript);
}
