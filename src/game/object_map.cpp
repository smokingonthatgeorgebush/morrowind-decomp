// ObjectMapContainer: the id lookups of every object and dialogue, kept in
// a NetImmerse string map.
#include <game/data_handler.h>

ObjectMapContainer::~ObjectMapContainer() {
    Clear();
    delete m_pMap;
}

void ObjectMapContainer::Add(const char* pcID, BaseObject* pObject) {
    m_pMap->SetAt(pcID, pObject);
}

void ObjectMapContainer::Remove(const char* pcID) {
    m_pMap->RemoveAt(pcID);
}

BaseObject* ObjectMapContainer::Find(const char* pcID) {
    BaseObject* pObject = 0;
    m_pMap->GetAt(pcID, pObject);
    return pObject;
}

void ObjectMapContainer::Clear() {
    if (m_pMap) m_pMap->RemoveAll();
}
