// TES3::MobileActor and MobileNPC: small stored values.
#include <game/actor.h>
#include <game/mobile.h>
#include <game/npc.h>
#include <game/reference.h>
#include <game/world_controller.h>
#include <ni/NiPoint3.h>

// A corpse older than fCorpseRespawnDelay has expired; a stamp from the future
// is reset.
bool MobileActor::IsCorpseExpired(float fHour) {
    float fAge = fHour - (unsigned short)m_sCorpseHourstamp;
    if (fAge > g_pWorldController->GetFloatGameSetting(0x435)) return true;
    if ((unsigned short)m_sCorpseHourstamp > fHour) m_sCorpseHourstamp = 0;
    return false;
}

void* MobileActor::GetBaseAIPackageConfig() {
    if (m_pReference) {
        Actor* pBase = (Actor*)m_pReference->m_pBaseObject;
        if (pBase && pBase->IsActorInstance()) return pBase->GetAIPackageConfig();
    }
    return 0;
}

bool MobileActor::GetBaseSlot164() {
    if (m_pReference) {
        Actor* pBase = (Actor*)m_pReference->m_pBaseObject;
        if (pBase && pBase->VirtualSlot164()) return true;
    }
    return false;
}

// NOT MATCHING YET (0x0055a4b0): the reference chain lands in different registers.
// Tried a local reference, a local result and an inline helper.
void MobileActor::CalculateWidth() {
    NiPoint3 kMax;
    m_usWidthRescaled = (unsigned short)(m_pReference->m_pBaseObject->GetBoundingBoxMax(&kMax)->y * 32.0f);
}

// NOT MATCHING YET (0x0055a4e0): the reference chain lands in different registers.
// Tried a local reference, a local result and an inline helper.
void MobileActor::CalculateHeight() {
    NiPoint3 kMax;
    m_fHeight = m_pReference->m_pBaseObject->GetBoundingBoxMax(&kMax)->z;
}

void MobileActor::ModFight(int iDelta) {
    int iValue = m_iFight + iDelta;
    if (iValue < 0) iValue = 0;
    else if (iValue > 100) iValue = 100;
    m_iFight = iValue;
}

void MobileActor::ModFlee(int iDelta) {
    int iValue = m_iFlee + iDelta;
    if (iValue < 0) iValue = 0;
    else if (iValue > 100) iValue = 100;
    m_iFlee = iValue;
}

int MobileNPC::GetInstanceReputation() {
    if (m_pNPCInstance && m_pNPCInstance->IsActorInstance()) return ((NPCInstance*)m_pNPCInstance)->m_ucReputation;
    return 0;
}

void ActionData::SetHitAngle(const NiPoint3& kAngle) {
    m_asQuantizedHitAngle[0] = (short)(kAngle.x * 16384.0f);
    m_asQuantizedHitAngle[1] = (short)(kAngle.y * 16384.0f);
    m_asQuantizedHitAngle[2] = (short)(kAngle.z * 16384.0f);
}

void Collision::SetNormal(const NiPoint3& kNormal) {
    m_asQuantizedNormal[0] = (short)(kNormal.x * 32767.0f);
    m_asQuantizedNormal[1] = (short)(kNormal.y * 32767.0f);
    m_asQuantizedNormal[2] = (short)(kNormal.z * 32767.0f);
}
