// What of a reference the player can collide with.
#include <string.h>
#include <game/collision_group.h>
#include <game/object.h>
#include <game/object_type.h>
#include <game/reference.h>
#include <ni/NiNode.h>

// Doors, activators, statics, containers, land and weightless lights with a
// model are things the player collides with.
void Reference::ApplyCollisionMode(NiNode* pNode, int iMode, NiCollisionGroup* pGroup) {   // 0x004e8390
    switch (m_pBaseObject->m_kObjectType.Get()) {
    case OBJECT_TYPE_LIGHT: {
        float fWeight = m_pBaseObject->GetWeight();
        if (!(fWeight > 0.0f ? fWeight < 0.001f : -fWeight < 0.001f)) return;
        if (strlen(m_pBaseObject->GetModelPath()) != 0) break;
        return;
    }
    case OBJECT_TYPE_DOOR:
    case OBJECT_TYPE_LAND:
    case OBJECT_TYPE_ACTIVATOR:
    case OBJECT_TYPE_STATIC:
    case OBJECT_TYPE_CONTAINER:
        break;
    default:
        return;
    }
    CollisionGroup* pCollidees = (CollisionGroup*)pGroup;
    if (pCollidees && !pCollidees->ContainsCollidee(pNode)) pCollidees->AddCollidee(pNode, -1, 1);
}
