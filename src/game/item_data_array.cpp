// The array of a stack's ItemData.
#include <game/actor.h>

ItemDataArray::~ItemDataArray() {
    operator delete(m_pData);
}

void ItemDataArray::SetAt(unsigned int uiIndex, ItemData* const& rpItemData) {
    if (uiIndex < m_uiMaxSize) {
        if (uiIndex >= m_uiSize) {
            m_uiSize = uiIndex + 1;
            if (rpItemData) m_uiFilled++;
        } else {
            if (rpItemData) {
                if (!m_pData[uiIndex]) m_uiFilled++;
            } else {
                if (m_pData[uiIndex]) m_uiFilled--;
            }
        }
        m_pData[uiIndex] = rpItemData;
    }
}
