// TES3::CreatureInstance: the weapon, shield and light a creature is seen with.
#include <game/armor.h>
#include <game/arrow_bone.h>
#include <game/body_part.h>
#include <game/creature.h>
#include <game/node_cast.h>
#include <game/node_transform.h>
#include <game/object_type.h>
#include <game/reference.h>
#include <game/world_controller.h>
#include <game/audio_controller.h>

bool CreatureInstance::AttachWeapon(Reference* pReference) {   // 0x0049ea60
    if ((m_uiActorFlags & CREATURE_FLAG_WEAPON_AND_SHIELD) && m_pReferenceToThis) {
        Reference* pOwn = (Reference*)m_pReferenceToThis;
        if (pOwn->m_kObjectType.Get() == OBJECT_TYPE_REFERENCE) {
            DetachWeapon(pReference);
            EquipmentStack* pStack = GetEquippedWeapon();
            if (pStack) {
                NiNode* pBone = (NiNode*)pOwn->GetSceneGraphNode()->GetObjectByName(g_pcWeaponBoneName);
                if (pBone) {
                    m_pWeapon = pStack->m_pObject;
                    m_spWeaponNode = m_pWeapon->CloneNewModelWithBodyParts(pReference);
                    pBone->AttachChild(m_spWeaponNode, true);
                    pBone->UpdateProperties();
                    pBone->UpdateEffects();
                }
            }
        }
        return true;
    }
    return false;
}

bool CreatureInstance::AttachShield(Reference* pReference) {   // 0x0049eb30
    if ((m_uiActorFlags & CREATURE_FLAG_WEAPON_AND_SHIELD) && m_pReferenceToThis) {
        Reference* pOwn = (Reference*)m_pReferenceToThis;
        if (pOwn->m_kObjectType.Get() == OBJECT_TYPE_REFERENCE) {
            EquipmentStack* pStack = GetEquippedArmorBySlot(ARMOR_SLOT_SHIELD);
            if (pStack) {
                Armor* pShield = (Armor*)pStack->m_pObject;
                m_pShieldBodyPart = pShield->m_akParts[0].m_pMale;
                NiNode* pBone = (NiNode*)pOwn->GetSceneGraphNode()->GetObjectByName(g_pcShieldBoneName);
                if (pBone && m_pShieldBodyPart) {
                    int iSkinned;
                    m_spShieldNode = m_pShieldBodyPart->CreateNode(pReference, &iSkinned, 0, 0);
                    if (pShield && pShield->GetEnchantment()) {
                        g_pWorldController->AddEnchantmentGlow(AsNode(m_spShieldNode), pShield->GetEnchantment());
                    }
                    pBone->AttachChild(m_spShieldNode, true);
                    pBone->UpdateProperties();
                    pBone->UpdateEffects();
                }
            }
        }
        return true;
    }
    return false;
}

// A light is held upright; its model can say how far off the bone.
bool CreatureInstance::AttachLight(Reference* pReference) {   // 0x0049ec70
    if ((m_uiActorFlags & CREATURE_FLAG_WEAPON_AND_SHIELD) && m_pReferenceToThis) {
        Reference* pOwn = (Reference*)m_pReferenceToThis;
        if (pOwn->m_kObjectType.Get() == OBJECT_TYPE_REFERENCE) {
            EquipmentStack* pStack = GetEquippedLight();
            if (pStack) {
                NiNode* pBone = (NiNode*)pOwn->GetSceneGraphNode()->GetObjectByName(g_pcShieldBoneName);
                if (pBone) {
                    m_pLight = pStack->m_pObject;
                    m_spLightNode = m_pLight->CloneNewModelWithBodyParts(pReference);
                    NiMatrix3 kUpright;
                    kUpright.MakeXRotation(NI_HALF_PI);
                    NODE_TRANSFORM(m_spLightNode)->SetLocalRotation(kUpright);
                    NiNode* pOffset = AsNode(m_spLightNode->GetObjectByName("BoneOffset"));
                    if (pOffset) NODE_TRANSFORM(m_spLightNode)->SetLocalPosition(NODE_TRANSFORM(pOffset)->m_kLocalPosition);
                    pBone->AttachChild(m_spLightNode, true);
                    pBone->UpdateProperties();
                    pBone->UpdateEffects();
                }
            }
        }
        return true;
    }
    return false;
}

void CreatureInstance::DetachWeapon(Reference* pReference) {   // 0x0049edd0
    if (m_spWeaponNode) {
        if (NODE_TRANSFORM(m_spWeaponNode)->GetParent()) NODE_TRANSFORM(m_spWeaponNode)->GetParent()->DetachChild(m_spWeaponNode);
        m_pWeapon->ReleaseClone((int)pReference);
        m_pWeapon = 0;
        m_spWeaponNode = 0;
    }
}

void CreatureInstance::DetachShield(Reference* pReference) {   // 0x0049ee50
    if (m_spShieldNode) {
        if (NODE_TRANSFORM(m_spShieldNode)->GetParent()) NODE_TRANSFORM(m_spShieldNode)->GetParent()->DetachChild(m_spShieldNode);
        m_pShieldBodyPart->ReleaseNode(pReference, 0, 0);
        m_pShieldBodyPart = 0;
        m_spShieldNode = 0;
    }
}

void CreatureInstance::DetachLight(Reference* pReference) {   // 0x0049eed0
    if (m_spLightNode) {
        if (NODE_TRANSFORM(m_spLightNode)->GetParent()) NODE_TRANSFORM(m_spLightNode)->GetParent()->DetachChild(m_spLightNode);
        m_pLight->ReleaseClone((int)pReference);
        m_pLight = 0;
        m_spLightNode = 0;
    }
}
