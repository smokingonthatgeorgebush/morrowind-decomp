// Adding a reference's scene node to a collision group. Working names.
#include <string.h>
#include <game/object.h>
#include <game/reference.h>

class NiAVObject;

// The collidee half of NiCollisionGroup (next to AddCollider and
// ContainsCollider), declared here because include/ni/ is not edited in
// game-code work. Working names.
class NiCollisionGroupCollidees {
public:
    void AddCollidee(NiAVObject* pCollidee, int iUnknown1, int iUnknown2);   // 0x006fd460
    bool ContainsCollidee(NiAVObject* pCollidee);                            // 0x006fd840
};

// Doors, activators, statics, containers, land and weightless lights with a
// model are things the player collides with.
void Reference::AddCollideeToGroup(NiAVObject* pObject, int iUnused, NiCollisionGroupCollidees* pGroup) {   // 0x004e8390
    switch (m_pBaseObject->m_kObjectType.Get()) {
    case 'HGIL': {
        float fWeight = m_pBaseObject->GetWeight();
        if (!(fWeight > 0.0f ? fWeight < 0.001f : -fWeight < 0.001f)) return;
        if (strlen(m_pBaseObject->GetModelPath()) != 0) break;
        return;
    }
    case 'ROOD':
    case 'DNAL':
    case 'ITCA':
    case 'TATS':
    case 'TNOC':
        break;
    default:
        return;
    }
    if (pGroup && !pGroup->ContainsCollidee(pObject)) pGroup->AddCollidee(pObject, -1, 1);
}
