// BaseObject: checks that branch on the record type and the actor flags.
#include <game/actor.h>
#include <game/object.h>
#include <game/reference.h>
#include <game/object_type.h>

bool BaseObject::IsActorInstance() {
    switch (m_kObjectType.m_iType) {
    case OBJECT_TYPE_CONTAINER_CLONE:
    case OBJECT_TYPE_NPC_CLONE:
    case OBJECT_TYPE_CREATURE_CLONE:
        return true;
    case OBJECT_TYPE_CONTAINER:
    case OBJECT_TYPE_NPC:
    case OBJECT_TYPE_CREATURE:
        unsigned int uiFlags = ((Actor*)this)->m_uiActorFlags;
        bool bResult = (unsigned char)(~uiFlags) >> 3 & 1;
        return bResult;
    }
    return false;
}

// NOT MATCHING YET (0x004f10d0): returns the reference-to-this of actor and
// container base records that have actor flag 8, and 0 for their clones and
// every other type. The original's default case jumps to a `xor eax,eax; ret`
// that lies past the end of the function (shared with the next one), which a
// compiled switch never leaves out.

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
