// Magic in effect: one MagicSourceInstance per cast (MWSE layout), looked up by
// serial number through the MagicInstanceController.
#ifndef GAME_MAGIC_INSTANCE_H
#define GAME_MAGIC_INSTANCE_H

#include <map>
#include <game/magic.h>
#include <ni/NiTMap.h>

struct Collision;
struct MagicEffectInstance;
class ItemData;
struct EquipmentStack;
class MobileProjectile;
class MobileActor;

// One effect's instances, by the object id of their target (MWSE).
typedef NiTMapBase<const char*, MagicEffectInstance> MagicEffectMap;

// Two words of a magic instance; the second is its state (MWSE
// MagicSourceInstance.state). Working name.
struct MagicInstanceStateBlock {
    int m_iUnknown00;                       // +0x00
    int m_iState;                           // +0x04
};

class MagicSourceInstance : public BaseObject {
public:
    void ProjectileHit(Collision* pCollision);   // 0x005175c0
    // A spell absorbed by Spell Absorption: the caster's magicka cost (or the
    // enchantment's charge cost) goes to the absorbing actor's magicka.
    void OnAbsorbedMagic(MobileActor* pMobile);  // 0x00519900
    void Retire();                               // 0x005127e0 (MWSE retire)
    void ReleaseProjectile();                    // 0x00516d00: working name; it is about to be deleted
    void Process(float fDeltaTime);              // 0x00514380 (MWSE process)
    // The magnitude of effect iIndex's first instance; 0 for an effect
    // without one. MWSE name.
    int GetMagnitudeForIndex(int iIndex);        // 0x00518380
    void RetireEffectsOnReference(Reference* pReference);   // 0x00512940 (MWSE retireEffectsOnReference)
    MagicSourceCombo* GetSourceCombo() { return &m_kSourceCombo; }   // 0x0050fc20 out of line
    MagicInstanceStateBlock* GetStateBlock() { return &m_kStateBlock; }   // 0x0050fc10 out of line
    float m_fOverrideCastChance;            // +0x10
    Reference* m_pTarget;                   // +0x14
    bool m_bBypassResistances;              // +0x18
    char m_pad19[3];
    MagicEffectMap m_aEffects[8];           // +0x1C: each effect's instances
    MobileProjectile* m_pMagicProjectile;   // +0x9C
    MagicSourceCombo m_kSourceCombo;        // +0xA0
    unsigned int m_uiSerialNumber;          // +0xA8
    int m_iUnknownAC;                       // +0xAC
    MagicInstanceStateBlock m_kStateBlock;  // +0xB0
    Reference* m_pCaster;                   // +0xB8
    void* m_pUnknownBC;                     // +0xBC
    void* m_pUnknownC0;                     // +0xC0
    // Per effect: the time since a detect effect last refreshed its map
    // markers. Working name.
    float m_afDetectTimers[8];              // +0xC4
    char m_acMagicID[32];                   // +0xE4 (MWSE)
    Sound* m_apSoundEffects[8];             // +0x104: one per effect (MWSE)
};
MW_ASSERT_OFFSET(MagicSourceInstance, m_apSoundEffects, 0x104);
MW_ASSERT_OFFSET(MagicSourceInstance, m_afDetectTimers, 0xC4);
MW_ASSERT_OFFSET(MagicSourceInstance, m_kSourceCombo, 0xA0);
MW_ASSERT_OFFSET(MagicSourceInstance, m_uiSerialNumber, 0xA8);

class MagicInstanceController {
public:
    void Load(TES3File* pFile);   // 0x004545b0: the SPLM record; working name
    void RetireItemConstantEffect(ItemData* pItemData);   // 0x00454df0: working name; retires an item's constant effect
    void RetireMagicCastByReference(Reference* pReference);   // 0x00454f90: working name; retires the magic a reference cast
    MagicSourceInstance* GetInstanceFromSerial(unsigned int uiSerial);   // 0x004553b0
    // Starts a cast from a source held by an equipped item. Working name.
    // Returns the new instance's serial.
    unsigned int ActivateEquippedMagic(Reference* pCaster, EquipmentStack* pStack, MagicSourceCombo* pCombo);   // 0x00454a60
    unsigned int ActivateSpell(Reference* pCaster, EquipmentStack* pStack, MagicSourceCombo* pCombo);   // 0x00454a60: the same, with the serial it returns
    // Casts a spell found by its id, with a set chance to succeed.
    // Working name.
    void CastSpellByID(Reference* pCaster, const char* pcSpellID, float fOverrideCastChance, Reference* pTarget);   // 0x00454930
    // Ends the reference's magic from spells of one cast type, each with
    // iChance percent. 0x004556c0 (MWSE: clearSpellEffect).
    void ClearSpellEffect(Reference* pReference, int iCastType, int iChance, bool bRemoveSpell);
    void ProcessInstances(float fDeltaTime);   // 0x00455290: working name
    void RemoveSpellsByEffect(Reference* pReference, int iEffectID, int iChance);   // 0x00455880
    // Retires everything pActor has cast, one cast at a time. MWSE name.
    void RetireMagicCastedByActor(Reference* pActor);   // 0x00454ec0
    void RetireMagicBySerial(unsigned int uiSerial);    // 0x00455070 (MWSE retireMagicBySerial)
    // The serial of pReference's first cast, or of the one after
    // uiPrevious; 0 when there is none. Working name.
    unsigned int GetSerialForReference(Reference* pReference, unsigned int uiPrevious);   // 0x00455410
    // Ends the casts of spells and powers pCaster has not finished. MWSE name.
    void InterruptCasting(Reference* pCaster);   // 0x00455610

    NiNode* m_pWorldSpellRoot;                                       // +0x00
    bool m_bFlagNoProcess;                                           // +0x04
    char m_pad05[3];
    std::map<unsigned int, MagicSourceInstance*> m_mapSerialToInstance;   // +0x08
    std::map<ItemData*, unsigned int> m_mapItemDataToSerial;         // +0x18
    // A reference can have several casts in flight.
    std::multimap<Reference*, unsigned int> m_mapReferenceToSerial;  // +0x28
};
MW_ASSERT_OFFSET(MagicInstanceController, m_mapSerialToInstance, 0x08);
MW_ASSERT_SIZE(MagicInstanceController, 0x38);

#endif // GAME_MAGIC_INSTANCE_H
