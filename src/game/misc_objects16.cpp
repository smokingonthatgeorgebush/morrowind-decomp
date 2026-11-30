// Light colours of mobile objects, disease checks, faction reactions and the
// cast animation state machine.
#include <mw/common.h>

#define MW_VSLOT(n) virtual void V##n();
#define MW_VSLOT8(a) MW_VSLOT(a##0) MW_VSLOT(a##1) MW_VSLOT(a##2) MW_VSLOT(a##3) MW_VSLOT(a##4) MW_VSLOT(a##5) MW_VSLOT(a##6) MW_VSLOT(a##7)

struct NiColor {
    float r, g, b;
};
class NiLight {
public:
    char m_pad00[0x9C];
    unsigned int m_uiRevision;   // +0x9C
    char m_padA0[0xB8 - 0xA0];
    NiColor m_kDiffuse;          // +0xB8
    char m_padC4[0xD4 - 0xC4];
    float m_fQuadratic;          // +0xD4
};
struct LightAttachment {
    NiLight* m_pLight;        // +0x00
    unsigned int m_uiRadius;  // +0x04
};

class MobileObject {
public:
    MW_VSLOT8(0) MW_VSLOT8(1) MW_VSLOT8(2) MW_VSLOT8(3)
    MW_VSLOT(40) MW_VSLOT(41) MW_VSLOT(42) MW_VSLOT(43) MW_VSLOT(44)
    virtual void CreateLight();   // vtable +0x94
    void SetLightEffectDiffuseCol(float fRed, float fGreen, float fBlue);
    void SetLightEffectFalloff(unsigned int uiRadius);
    void FUN_00562510();          // remove the light
    char m_pad04[0x78 - 4];
    LightAttachment* m_pLight;    // +0x78
};

// NOT MATCHING YET (0x00562350): the original sums the colour from the blue
// argument first and increments the revision in memory.
void MobileObject::SetLightEffectDiffuseCol(float fRed, float fGreen, float fBlue) {
    if (fBlue + fGreen + fRed == 0.0f) {
        FUN_00562510();
        return;
    }
    CreateLight();
    if (m_pLight && m_pLight->m_pLight) {
        NiLight* pLight = m_pLight->m_pLight;
        pLight->m_kDiffuse.r = fRed;
        pLight->m_kDiffuse.g = fGreen;
        pLight->m_kDiffuse.b = fBlue;
        pLight->m_uiRevision++;
    }
}

void MobileObject::SetLightEffectFalloff(unsigned int uiRadius) {
    CreateLight();
    if (m_pLight) {
        m_pLight->m_uiRadius = uiRadius;
        if (uiRadius) {
            NiLight* pLight = m_pLight->m_pLight;
            pLight->m_fQuadratic = 1.0f / uiRadius * 3.0f;
            pLight->m_uiRevision++;
        } else {
            NiLight* pLight = m_pLight->m_pLight;
            pLight->m_fQuadratic = 0.1f;
            pLight->m_uiRevision++;
        }
    }
}

struct Spell {
    char m_pad00[0x30];
    signed char m_cCastType;   // +0x30: 2 disease, 3 blight
};
struct MagicSourceInstance {
    char m_pad00[0xA0];
    Spell* m_pSource;               // +0xA0
    unsigned char m_ucSourceType;   // +0xA4
};
class MagicInstanceController {
public:
    MagicSourceInstance* GetInstanceFromSerial(unsigned int uiSerial);
};
class WorldController {
public:
    char m_pad00[0x2C];
    float m_fDeltaTime;                           // +0x2C
    char m_pad30[0x70 - 0x30];
    MagicInstanceController* m_pMagicInstances;   // +0x70
};
extern WorldController* g_pWorldController;

struct ActiveMagicNode {
    ActiveMagicNode* m_pNext;   // +0x00
    ActiveMagicNode* m_pPrev;   // +0x04
    unsigned int m_uiSerial;    // +0x08
    char m_pad0C[2];
    short m_sEffectID;          // +0x0E
};

class MobileActor {
public:
    bool IsDiseased();
    char m_pad000[0xD4];
    int m_iD4;                         // +0x0D4
    char m_pad0D8[0xDD - 0xD8];
    unsigned char m_ucAnimState;       // +0x0DD
    char m_pad0DE[0xE0 - 0xDE];
    unsigned char m_ucE0;              // +0x0E0
    char m_pad0E1[0x1C8 - 0xE1];
    ActiveMagicNode* m_pActiveMagic;   // +0x1C8 (list head)
};

bool MobileActor::IsDiseased() {
    bool bDiseased = false;
    ActiveMagicNode* p = m_pActiveMagic->m_pNext;
    if (p != m_pActiveMagic) {
        for (;;) {
            if (p->m_sEffectID == 0x84) bDiseased = true;   // corprus
            MagicSourceInstance* pInstance = g_pWorldController->m_pMagicInstances->GetInstanceFromSerial(p->m_uiSerial);
            if (pInstance && pInstance->m_ucSourceType == 1 && pInstance->m_pSource->m_cCastType >= 2 && pInstance->m_pSource->m_cCastType <= 3) return true;
            if (bDiseased) break;
            p = p->m_pNext;
            if (p == m_pActiveMagic) break;
        }
    }
    return bDiseased;
}

class Faction;
struct FactionReaction {
    Faction* m_pFaction;   // +0x00
    int m_iReaction;       // +0x04
};
class ListNode {
public:
    char m_pad00[8];
    FactionReaction* m_pData;   // +0x08
};
class StlList {
public:
    ListNode* FUN_0047e710();   // first
    ListNode* FUN_0047e720();   // next
};

class Faction {
public:
    bool GetPlayerJoined() { return (m_uiFlags & 1) != 0; }
    bool GetPlayerExpelled() { return (m_uiFlags >> 1) & 1; }
    int GetLowestJoinedReaction(Faction** ppFaction);
    int GetHighestJoinedReaction(Faction** ppFaction);
    char m_pad000[0x280];
    StlList m_kReactions;      // +0x280
    char m_pad284[0x29C - 0x284];
    unsigned int m_uiFlags;    // +0x29C: bit 0 joined, bit 1 expelled
};

int Faction::GetLowestJoinedReaction(Faction** ppFaction) {
    int iLowest = 0x7FFFFFFF;
    for (ListNode* p = m_kReactions.FUN_0047e710(); p; p = m_kReactions.FUN_0047e720()) {
        FactionReaction* pReaction = p->m_pData;
        Faction* pFaction = pReaction->m_pFaction;
        if (pFaction->GetPlayerJoined() && !pFaction->GetPlayerExpelled() && pReaction->m_iReaction < iLowest) {
            iLowest = pReaction->m_iReaction;
            if (ppFaction) *ppFaction = pFaction;
        }
    }
    if (iLowest == 0x7FFFFFFF) return 0;
    return iLowest;
}

int Faction::GetHighestJoinedReaction(Faction** ppFaction) {
    int iHighest = 0x80000000;
    for (ListNode* p = m_kReactions.FUN_0047e710(); p; p = m_kReactions.FUN_0047e720()) {
        FactionReaction* pReaction = p->m_pData;
        Faction* pFaction = pReaction->m_pFaction;
        if (pFaction->GetPlayerJoined() && !pFaction->GetPlayerExpelled() && pReaction->m_iReaction > iHighest) {
            iHighest = pReaction->m_iReaction;
            if (ppFaction) *ppFaction = pFaction;
        }
    }
    if (iHighest == 0x80000000) return 0;
    return iHighest;
}

struct AnimationData {
    char m_pad00[0x39];
    signed char m_cCurrentGroup;   // +0x39
    char m_pad3A[0x5C - 0x3A];
    float m_fTiming;               // +0x5C
};

class ActorAnimationController {
public:
    void CastAnimationStateMachine();
    char m_pad00[8];
    signed char m_cCastGroup;      // +0x08
    char m_pad09[0x10 - 9];
    float m_f10;                   // +0x10
    char m_pad14[0x28 - 0x14];
    float m_fCastEnd;              // +0x28
    char m_pad2C[0x38 - 0x2C];
    MobileActor* m_pMobileActor;   // +0x38
    AnimationData* m_pAnimData;    // +0x3C
};

// NOT MATCHING YET (0x00541c30): in case 10 the original keeps the timing on
// the x87 stack and adds the frame time to it (fadd st,st(1)).
void ActorAnimationController::CastAnimationStateMachine() {
    MobileActor* pActor = m_pMobileActor;
    AnimationData* pData = m_pAnimData;
    float fTiming = pData->m_fTiming;
    m_f10 = -1.0f;
    switch (pActor->m_ucAnimState) {
    case 10:
        if (g_pWorldController->m_fDeltaTime + fTiming >= m_fCastEnd) pActor->m_ucAnimState = 11;
        break;
    case 11:
        if (pData->m_cCurrentGroup != m_cCastGroup) {
            m_cCastGroup = -1;
            pActor->m_iD4 = 0;
            m_pMobileActor->m_ucAnimState = 0;
            m_pMobileActor->m_ucE0 = 0;
        }
        break;
    }
}
