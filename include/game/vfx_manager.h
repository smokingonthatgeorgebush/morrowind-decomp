// TES3::VFXManager: the visual effects playing in the world.
#ifndef GAME_VFX_MANAGER_H
#define GAME_VFX_MANAGER_H

#include <list>
#include <game/ni_matrix.h>
#include <ni/NiNode.h>
#include <ni/NiPoint3.h>

class Reference;

class MagicSourceInstance;
class PhysicalObject;
class TES3File;

// One playing effect (MWSE VFX).
struct VisualEffect {
    ~VisualEffect() { m_spNode = 0; }
    Reference* GetTarget() { return m_pTarget; }
    float GetLoopTime() const { return m_fEndKeyTime - m_fBeginKeyTime; }

    Reference* m_pTarget;                          // +0x00: what it follows, if anything
    NiPoint3 m_kPosition;                          // +0x04
    NiAVObject* m_pTargetObject;                   // +0x10: or this (MWSE createdFromNode)
    float m_fMaxAge;                               // +0x14: 0 for no end
    float m_fAge;                                  // +0x18
    NiPointer<NiNode> m_spNode;                    // +0x1C: its own copy of the model; 0 for a texture on the target
    bool m_bExpired;                               // +0x20
    float m_fBeginKeyTime;                         // +0x24
    float m_fEndKeyTime;                           // +0x28
    float m_fKeyTime;                              // +0x2C
    float m_fVerticalOffset;                       // +0x30
    unsigned int m_uiSourceSerial;                 // +0x34: of the magic source instance, or 0
    PhysicalObject* m_pEffectObject;               // +0x38: what the model comes from
    unsigned int m_uiSerial;                       // +0x3C: never 0
};
MW_ASSERT_OFFSET(VisualEffect, m_spNode, 0x1C);
MW_ASSERT_SIZE(VisualEffect, 0x40);

// An effect in a saved game's VFXM record (MWSE VFXSerialized).
struct SavedVisualEffect {
    float m_fMaxAge;                               // +0x00
    float m_fAge;                                  // +0x04
    bool m_bExpired;                               // +0x08
    float m_fBeginKeyTime;                         // +0x0C
    float m_fEndKeyTime;                           // +0x10
    float m_fKeyTime;                              // +0x14
    float m_fScale;                                // +0x18
    NiPoint3 m_kPosition;                          // +0x1C
    unsigned int m_uiSourceSerial;                 // +0x28
    unsigned int m_uiSerial;                       // +0x2C
    char m_acEffectObjectID[32];                   // +0x30
    unsigned int m_uiTargetSourceID;               // +0x50: the target, unless it is an actor
    char m_acTargetActorID[32];                    // +0x54
    char m_acTargetCellID[32];                     // +0x74: "" for an exterior cell
    float m_fVerticalOffset;                       // +0x94
};
MW_ASSERT_SIZE(SavedVisualEffect, 0x98);

class VFXManager {
public:
    VFXManager();                                  // 0x004680f0
    ~VFXManager();                                 // 0x00468190

    // Plays an effect's model uiLoops times, or for fLifespan seconds when that
    // is 0. MWSE names.
    VisualEffect* CreateEffect(unsigned int uiSourceSerial, PhysicalObject* pEffectObject, unsigned int uiLoops, float fLifespan,
                               float fScale, float fVerticalOffset);                                   // 0x00468940
    VisualEffect* CreateForReference(unsigned int uiSourceSerial, PhysicalObject* pEffectObject, Reference* pReference,
                                     unsigned int uiLoops, float fLifespan, float fScale, float fVerticalOffset);   // 0x00468370
    VisualEffect* CreateAtPosition(unsigned int uiSourceSerial, PhysicalObject* pEffectObject, const NiPoint3* pPosition,
                                   unsigned int uiLoops, float fLifespan, float fScale, float fVerticalOffset);     // 0x00468470
    VisualEffect* CreateForAVObject(unsigned int uiSourceSerial, PhysicalObject* pEffectObject, NiAVObject* pObject,
                                    unsigned int uiLoops, float fLifespan, float fScale, float fVerticalOffset);    // 0x00468560
    VisualEffect* CreateFromSaveData(PhysicalObject* pEffectObject, Reference* pReference, SavedVisualEffect* pSaved,
                                     float fVerticalOffset);                                           // 0x00468620
    // Put a texture on the reference's own model for a time.
    VisualEffect* CreateForSource(MagicSourceInstance* pSource, Reference* pReference, float fLifespan);              // 0x00469570
    VisualEffect* CreateForMagicEffect(void* pMagicEffect, Reference* pReference, float fLifespan);    // 0x004696a0

    void Remove(VisualEffect* pEffect);                                                                // 0x00468d00
    void RemoveForReference(Reference* pReference);                                                    // 0x00468ea0
    void RemoveFromAVObject(NiAVObject* pObject);                                                      // 0x00469040
    void RemoveForSerialForReference(unsigned int uiSourceSerial, Reference* pReference);              // 0x004691e0
    // Removes the effects that would have ended by themselves.
    void ResetOnNewScene();                                                                            // 0x00469390

    void UpdateEffects(float fRate);                                                                   // 0x004697e0: working name
    void Update();                                                                                     // 0x004697c0: working name
    // The VFXM record of a saved game.
    void Save(TES3File* pFile);                                                                        // 0x00469cc0
    void Load(TES3File* pFile);                                                                        // 0x00469f00
    NiPointer<NiNode> GetRoot();                                                                       // 0x00439790 (folded)

    std::list<VisualEffect*> m_kEffects;           // +0x00
    NiPointer<NiNode> m_spRoot;                    // +0x0C: the parent of the effects' nodes (MWSE worldVFXRoot)
    NiPointer<NiAVObject> m_spUnknown10;           // +0x10
};

extern unsigned int g_uiVfxSerial;                 // 0x007c85b4: the last one given out; working name
extern bool g_bVfxListChanged;                     // 0x007c85b8: working name

#endif // GAME_VFX_MANAGER_H
