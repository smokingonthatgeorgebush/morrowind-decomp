// MobileActor: replacing the list it owns.
#include <game/mobile.h>
#include <list>

void MobileActor::SetList3A0(void* pList) {
    if (m_pList3A0) delete (std::list<NiPoint3>*)m_pList3A0;
    m_pList3A0 = pList;
}
