// TES3::MobileActor: letting a fallen actor settle. Function names are working
// names.
#include <game/animation_data.h>
#include <game/mob_manager.h>
#include <game/mobile.h>
#include <game/reference.h>
#include <game/world_controller.h>
#include <ni/NiNode.h>
#include <ni/NiPoint3.h>

static inline bool IsMovementBit(unsigned short usFlags, int iBit) {
    return (usFlags >> iBit) & 1;
}

// The reference's node, as far as its translation.
struct TranslatedNode {
    char m_pad00[0x30];
    NiPoint3 m_kTranslate;                      // +0x30
};

void MobileActor::UpdateSettling() {   // 0x005239c0
    if (m_kActionData.m_ucAnimStateAttack == ATTACK_STATE_DEAD) {
        if (m_iUnknown230) {
            HandleMovementCollision(true);
            NiNode* pNode = m_pReference->m_spSceneNode;
            AnimationData* pAnimation = m_pReference->GetAttachedAnimationData();
            if (pNode) {
                ((TranslatedNode*)pNode)->m_kTranslate = *(NiPoint3*)&m_pReference->m_kPosition;
                pAnimation->UpdateTextKeys(0);
            }
            g_pWorldController->m_pMobManager->RemoveMob(m_pReference);
            m_iUnknown230 = 0;
        }
    } else {
        Update0055edd0();
        if (m_iUnknown230) {
            HandleMovementCollision(true);
            if (!GetActorBit(21) && m_iUnknown230 <= 3 && !IsMovementBit(m_usMovementFlags, 15)) {
                SetInstantVelocity(NiPoint3::ZERO);
                SetConstantVelocity(NiPoint3::ZERO);
                ++m_iUnknown230;
                return;
            }
            m_iUnknown230 = 0;
        }
    }
}
