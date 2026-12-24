// The array of a stack's ItemData.
#include <game/actor.h>

ItemDataArray::~ItemDataArray() {
    operator delete(m_pData);
}

