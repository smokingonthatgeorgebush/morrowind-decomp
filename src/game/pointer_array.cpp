// NiTArray<T*>::SetSize. The linker kept one copy for all arrays of pointers, so
// the element type is not known here. Working name.
#include <new>

class PointerArray {
public:
    void SetSize(unsigned int uiSize);          // 0x0047c5a0
    void* m_pVtbl;
    void** m_ppItems;                           // +0x04
    unsigned int m_uiAllocated;                 // +0x08
    unsigned int m_uiUsed;                      // +0x0C
    unsigned int m_uiFilled;                    // +0x10
};

void PointerArray::SetSize(unsigned int uiSize) {
    if (uiSize == m_uiAllocated) return;
    if (uiSize < m_uiUsed) {
        for (unsigned int i = uiSize; i < m_uiUsed; i++) {
            if (m_ppItems[i]) {
                m_ppItems[i] = 0;
                m_uiFilled--;
            }
        }
        m_uiUsed = uiSize;
    }
    void** ppOld = m_ppItems;
    m_uiAllocated = uiSize;
    m_ppItems = (void**)operator new(uiSize * sizeof(void*));
    for (unsigned int j = 0; j < m_uiUsed; j++) m_ppItems[j] = ppOld[j];
    operator delete(ppOld);
}
