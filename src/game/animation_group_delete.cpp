// Deleting a model's list of animation groups.
#include <game/animation_group.h>

void DeleteAnimationGroups(AnimationGroup* pGroups) {   // 0x004c3ae0
    while (pGroups) {
        AnimationGroup* pNext = pGroups->m_pNextGroup;
        delete pGroups;
        pGroups = pNext;
    }
}
