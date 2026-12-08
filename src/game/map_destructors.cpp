// NiTMapBase's destructor for the game's map types.
#include <ni/NiTMap.h>

struct MagicEffectInstance {
    int m_aiData[14];
};

NiTMapBase<unsigned int, MagicEffectInstance>::~NiTMapBase() {
    RemoveAll();
    delete[] m_ppkHashTable;
}

NiTMapBase<void*, double>::~NiTMapBase() {
    RemoveAll();
    delete[] m_ppkHashTable;
}

// The id map behind ObjectMapContainer.
class BaseObject;

NiTMapBase<const char*, BaseObject*>::~NiTMapBase() {
    RemoveAll();
    delete[] m_ppkHashTable;
}
