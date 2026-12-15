// ObjectIdMap's destructor. <new> makes operator
// delete throw(), which keeps VC6 from adding an exception state to the
// destructor. The base destructor is defined here too so that it is inlined,
// as in the original (its out-of-line copy lives in map_destructors.cpp).
#include <new>
#include <game/object_id_map.h>

NiTMapBase<const char*, BaseObject*>::~NiTMapBase() {
    RemoveAll();
    delete[] m_ppkHashTable;
}

// The keys are copies made by SetValue; they are freed here, then the base
// class empties the table.
ObjectIdMap::~ObjectIdMap() {
    for (unsigned int i = 0; i < m_uiHashSize; i++) {
        Item* pkItem = m_ppkHashTable[i];
        while (pkItem) {
            Item* pkSave = pkItem;
            pkItem = pkItem->m_pkNext;
            delete[] (char*)pkSave->m_key;
        }
    }
}
