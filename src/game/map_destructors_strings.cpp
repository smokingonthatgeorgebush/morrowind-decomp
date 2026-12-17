// More NiTMapBase destructors, and those of the string maps, which free
// their copied keys first. The key and value types of the maps other than
// the object map are working names: only their sizes show.
#include <new>   // operator delete as throw(): no unwind frame in the string maps
#include <ni/NiTMap.h>

class BaseObject;

template <class TVAL> class NiTStringMap : public NiTMapBase<const char*, TVAL> {
public:
    virtual ~NiTStringMap();
};

template <class TVAL> NiTStringMap<TVAL>::~NiTStringMap() {
    for (unsigned int i = 0; i < m_uiHashSize; i++) {
        NiTMapItem<const char*, TVAL>* pkItem = m_ppkHashTable[i];
        while (pkItem) {
            NiTMapItem<const char*, TVAL>* pkSave = pkItem;
            pkItem = pkItem->m_pkNext;
            delete (char*)pkSave->m_key;
        }
    }
}

NiTMapBase<unsigned int, void*>::~NiTMapBase() {         // 0x00476930: its deleting form
    RemoveAll();
    delete[] m_ppkHashTable;
}

NiTMapBase<void*, void*>::~NiTMapBase() {                // 0x0047c4d0: its deleting form
    RemoveAll();
    delete[] m_ppkHashTable;
}

NiTMapBase<unsigned int, unsigned int>::~NiTMapBase() {  // 0x004f1c60: its deleting form
    RemoveAll();
    delete[] m_ppkHashTable;
}

NiTMapBase<const char*, void*>::~NiTMapBase() {          // 0x004f1da0: its deleting form
    RemoveAll();
    delete[] m_ppkHashTable;
}

NiTMapBase<const char*, BaseObject*>::~NiTMapBase() {
    RemoveAll();
    delete[] m_ppkHashTable;
}

template class NiTStringMap<void*>;                      // 0x004f1e40
template class NiTStringMap<BaseObject*>;                // 0x00482350
