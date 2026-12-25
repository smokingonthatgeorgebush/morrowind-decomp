// The body of MobileActor::ResolveArrowBone and the player's override.
#ifndef GAME_ARROW_BONE_H
#define GAME_ARROW_BONE_H

#include <game/node_cast.h>

extern const char* g_pcWeaponBoneName;   // 0x007894f8: "Weapon Bone"; working name
extern const char* g_pcShieldBoneName;   // 0x007894fc: "Shield Bone"; working name

// Thrown weapons, which are weapon and ammunition in one, hang from the weapon
// bone; arrows and bolts from a bone of their own.
#define RESOLVE_ARROW_BONE(pReference)                                                    \
    NiNode* pBody = AsNode((pReference)->m_spSceneNode);                                  \
    if (!pBody) {                                                                         \
        m_pArrowBone = 0;                                                                 \
        return;                                                                           \
    }                                                                                     \
    if (m_pReadiedAmmo && m_pReadiedAmmo == m_pReadiedWeapon) {                           \
        m_pArrowBone = AsNode(pBody->GetObjectByName(g_pcWeaponBoneName));                \
    } else {                                                                              \
        m_pArrowBone = AsNode(pBody->GetObjectByName("ArrowBone"));                       \
    }

#endif // GAME_ARROW_BONE_H
