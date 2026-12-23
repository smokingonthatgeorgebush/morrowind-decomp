// TES3::VFXManager: the visual effects playing in the world.
#ifndef GAME_VFX_MANAGER_H
#define GAME_VFX_MANAGER_H

#include <list>
#include <game/ni_matrix.h>
#include <ni/NiNode.h>
#include <ni/NiPoint3.h>

class Reference;

// One playing effect (MWSE VFX). Unknown fields are kept by offset.
struct VisualEffect {
    ~VisualEffect() { m_spNode = 0; }
    Reference* m_pReference;                       // +0x00
    NiPoint3 m_kPosition;                          // +0x04
    NiAVObject* m_pTargetObject;                   // +0x10
    float m_fUnknown14;                            // +0x14
    int m_iUnknown18;                              // +0x18
    NiPointer<NiNode> m_spNode;                    // +0x1C: the effect's own scene node
    bool m_bUnknown20;                             // +0x20
    float m_fUnknown24;                            // +0x24
    float m_fUnknown28;                            // +0x28
    float m_fTime;                                 // +0x2C: working name
    float m_fUnknown30;                            // +0x30
    int m_iSourceEffectId;                         // +0x34: working name
    int m_iUnknown38;                              // +0x38
    unsigned int m_uiSerial;                       // +0x3C: never 0
};
MW_ASSERT_OFFSET(VisualEffect, m_spNode, 0x1C);
MW_ASSERT_SIZE(VisualEffect, 0x40);

class VFXManager {
public:
    VFXManager();                                  // 0x004680f0
    void Load(TES3File* pFile);                    // 0x00469f00: the VFXM record; working name
    void RemoveForReference(Reference* pReference);   // 0x00468ea0 (MWSE removeForReference)
    // Working names; the arguments that only pass through are left unnamed.
    VisualEffect* CreateEffect(int iArg1, int iArg2, int iArg4, int iArg5, int iArg6, float fHeight);   // 0x00468940
    VisualEffect* CreateForReference(int iArg1, int iArg2, Reference* pReference, int iArg4, int iArg5,
        int iArg6, float fHeight);                                                  // 0x00468370
    void RemoveForSerialForReference(unsigned int uiSerial, Reference* pReference);   // 0x004691e0 (MWSE)
    VisualEffect* CreateAtPosition(int iArg1, int iArg2, const NiPoint3* pPosition, int iArg4, int iArg5,
        int iArg6, float fHeight);                                                  // 0x00468470
    VisualEffect* CreateForAVObject(int iArg1, int iArg2, NiAVObject* pObject, int iArg4, int iArg5,
        int iArg6, float fHeight);                                                  // 0x00468560
    VisualEffect* CreateForSource(void* pSource, Reference* pReference, float fUnknown);        // 0x00469570
    void Remove(VisualEffect* pEffect);            // 0x00468d00
    VisualEffect* CreateForMagicEffect(void* pMagicEffect, Reference* pReference, float fUnknown);   // 0x004696a0

    void UpdateEffects(float fRate);               // 0x004697e0: working name
    void Update();                                 // 0x004697c0: working name

    std::list<VisualEffect*> m_kEffects;           // +0x00
    NiPointer<NiNode> m_spRoot;                    // +0x0C: working name
    NiPointer<NiNode> m_spUnknown10;               // +0x10
};

#endif // GAME_VFX_MANAGER_H
