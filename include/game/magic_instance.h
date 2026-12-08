// Magic in effect: one MagicSourceInstance per cast (MWSE layout), looked up by
// serial number through the MagicInstanceController.
#ifndef GAME_MAGIC_INSTANCE_H
#define GAME_MAGIC_INSTANCE_H

#include <map>
#include <game/magic.h>

struct Collision;
class ItemData;
struct EquipmentStack;
class MobileProjectile;
class MobileActor;

class MagicSourceInstance : public BaseObject {
public:
    void ProjectileHit(Collision* pCollision);   // 0x005175c0
    // A spell absorbed by Spell Absorption: the caster's magicka cost (or the
    // enchantment's charge cost) goes to the absorbing actor's magicka.
    void OnAbsorbedMagic(MobileActor* pMobile);  // 0x00519900
    float m_fOverrideCastChance;            // +0x10
    Reference* m_pTarget;                   // +0x14
    bool m_bBypassResistances;              // +0x18
    char m_pad19[3];
    char m_aEffects[8][0x10];               // +0x1C: one hash map per effect, keyed by object id
    MobileProjectile* m_pMagicProjectile;   // +0x9C
    MagicSourceCombo m_kSourceCombo;        // +0xA0
    unsigned int m_uiSerialNumber;          // +0xA8
    char m_padAC[0xB8 - 0xAC];
    Reference* m_pCaster;                   // +0xB8
};
MW_ASSERT_OFFSET(MagicSourceInstance, m_kSourceCombo, 0xA0);
MW_ASSERT_OFFSET(MagicSourceInstance, m_uiSerialNumber, 0xA8);

class MagicInstanceController {
public:
    void RetireItemConstantEffect(ItemData* pItemData);   // 0x00454df0: working name; retires an item's constant effect
    void RetireMagicCastByReference(Reference* pReference);   // 0x00454f90: working name; retires the magic a reference cast
    MagicSourceInstance* GetInstanceFromSerial(unsigned int uiSerial);   // 0x004553b0
    // Starts a cast from a source held by an equipped item. Working name.
    void ActivateEquippedMagic(Reference* pCaster, EquipmentStack* pStack, MagicSourceCombo* pCombo);   // 0x00454a60
    // Ends the reference's magic from spells of one cast type, each with
    // iChance percent. 0x004556c0 (MWSE: clearSpellEffect).
    void ClearSpellEffect(Reference* pReference, int iCastType, int iChance, bool bRemoveSpell);
    void ProcessInstances(float fDeltaTime);   // 0x00455290: working name
    void RemoveSpellsByEffect(Reference* pReference, int iEffectID, int iChance);   // 0x00455880

    NiNode* m_pWorldSpellRoot;                                       // +0x00
    bool m_bFlagNoProcess;                                           // +0x04
    char m_pad05[3];
    std::map<unsigned int, MagicSourceInstance*> m_mapSerialToInstance;   // +0x08
    std::map<ItemData*, unsigned int> m_mapItemDataToSerial;         // +0x18
    std::map<Reference*, unsigned int> m_mapReferenceToSerial;       // +0x28
};
MW_ASSERT_OFFSET(MagicInstanceController, m_mapSerialToInstance, 0x08);
MW_ASSERT_SIZE(MagicInstanceController, 0x38);

#endif // GAME_MAGIC_INSTANCE_H
