// References: a check that branches on the record type.
#include <game/object.h>
#include <game/reference.h>
#include <game/object_type.h>

// Working name: a reference that is not flagged and whose base is a door, a
// container clone, an activator or a static.
bool IsPlainWorldReference(Reference* pReference) {
    if (pReference && !pReference->GetBlocked()) {
        BaseObject* pBase = pReference->m_pBaseObject;
        switch (pBase->m_kObjectType.Get()) {
        case OBJECT_TYPE_DOOR:
        case OBJECT_TYPE_CONTAINER_CLONE:
        case OBJECT_TYPE_ACTIVATOR:
        case OBJECT_TYPE_STATIC:
            return true;
        }
    }
    return false;
}
