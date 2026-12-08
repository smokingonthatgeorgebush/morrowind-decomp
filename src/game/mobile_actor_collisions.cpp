// MobileActor's collision virtuals, spell list and shield wear.
#include <game/actor.h>
#include <game/creature.h>
#include <game/item_data.h>
#include <game/mobile.h>
#include <game/npc.h>
#include <game/reference.h>

#define HANDLER g_kMobileCollisionHandler

bool MobileActor::OnTerrainCollision(int iCollision) {
    int iKind = GetMovementKind(m_usMovementFlags);
    Collision* pCollision = &m_pCollisions[iCollision];
    if (m_kActionData.m_cAIBehaviorState != 15) {
        switch (iKind) {
        case 0x1000: return HANDLER.Terrain1000(this, pCollision);
        case 0x800: return HANDLER.TerrainSwimming(this, pCollision);
        case 0x2000: return HANDLER.Terrain2000(this, pCollision);
        default: return HANDLER.TerrainGround(this, pCollision);
        case 0x4000:
        case 0x8000: break;
        }
    }
    return HANDLER.TerrainFalling(this, pCollision);
}

bool MobileActor::OnObjectCollision(int iCollision, bool b) {
    int iKind = GetMovementKind(m_usMovementFlags);
    Collision* pCollision = &m_pCollisions[iCollision];
    switch (iKind) {
    case 0x1000: return HANDLER.Object1000(this, pCollision, b);
    case 0x800: return HANDLER.ObjectSwimming(this, pCollision, b);
    case 0x2000: return HANDLER.Object2000(this, pCollision, b);
    default: return HANDLER.ObjectGround(this, pCollision, b);
    case 0x8000: return HANDLER.Object8000(this, pCollision, b);
    case 0x4000: return HANDLER.ObjectFalling(this, pCollision, b);
    }
}

void MobileActor::OnActorCollision(int iCollision) {
    int iKind = GetMovementKind(m_usMovementFlags);
    Collision* pCollision = &m_pCollisions[iCollision];
    BaseObject* pObject = (BaseObject*)pCollision->m_pColliderRef->m_pBaseObject;
    if (pObject->m_kObjectType.Get() == 'OMMA') return;
    switch (iKind) {
    case 0x1000: HANDLER.Actor1000(this, pCollision); return;
    case 0x800: HANDLER.ActorSwimming(this, pCollision); return;
    case 0x2000: HANDLER.Actor2000(this, pCollision); return;
    default: HANDLER.ActorGround(this, pCollision); return;
    case 0x4000:
    case 0x8000: HANDLER.ActorFalling(this, pCollision); return;
    }
}

SpellList* MobileActor::GetSpellList() {
    SpellList* pResult = 0;
    if (m_cActorType == 0) {
        CreatureInstance* pInstance = (CreatureInstance*)((MobileCreature*)this)->m_pCreatureInstance;
        if (pInstance) pResult = pInstance->m_pCreature->m_pSpellList;
    } else if (m_cActorType == 2) {
        Actor* pActor = ((MobileNPC*)this)->m_pNPCInstance;
        if (pActor) {
            if (pActor->IsActorInstance()) {
                NPC* pBase = (NPC*)pActor->GetBaseActor();
                if (pBase) pResult = &pBase->m_kSpellList;
            } else {
                pResult = &((NPC*)pActor)->m_kSpellList;
            }
        }
    } else {
        NPCInstance* pInstance = (NPCInstance*)((MobileNPC*)this)->m_pNPCInstance;
        if (pInstance) pResult = &pInstance->m_pNPC->m_kSpellList;
    }
    return pResult;
}

// The creature and NPC cases are the same code; only the test survives.
void MobileActor::ApplyShieldWear(float fDamage) {
    if (fDamage > 0.001f && m_pReadiedShield) {
        m_pReadiedShield->m_pItemData->m_iCondition -= (int)fDamage;
        if (m_pReadiedShield->m_pItemData->m_iCondition <= 0) {
            m_pReadiedShield->m_pItemData->m_iCondition = 0;
            if (m_cActorType == 0) {
                ((Actor*)m_pReference->m_pBaseObject)->UnequipItem(m_pReadiedShield->m_pObject, true, this, true, m_pReadiedShield->m_pItemData);
            } else {
                ((Actor*)m_pReference->m_pBaseObject)->UnequipItem(m_pReadiedShield->m_pObject, true, this, true, m_pReadiedShield->m_pItemData);
            }
            m_pReference->UpdateShield();
            m_pReadiedShield = 0;
        }
    }
}
