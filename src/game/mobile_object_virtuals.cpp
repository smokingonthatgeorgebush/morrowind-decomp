// MobileObject and spell projectile virtuals.
#include <game/mobile.h>
#include <game/ni_matrix.h>
#include <game/reference.h>
#include <ni/NiNode.h>

void MobileObject::ProcessMovement(float fDeltaTime) {
    PhysicsC();
    Physics8(fDeltaTime);
}

// Takes the cell and the position from the reference.
void MobileObject::SetReference(BaseObject* pObject) {
    m_sCellX = 0x7FFF;
    m_sCellY = 0x7FFF;
    Reference* pReference = (Reference*)pObject;
    if (pReference) {
        m_pReference = pReference;
        m_sCellX = (short)pReference->m_kPosition.x >> 13;
        m_sCellY = (short)pReference->m_kPosition.y >> 13;
        *(NiPoint3*)m_afPositionAtLastLightUpdate = pReference->m_kPosition;
    }
}

void MobileObject::JumpingFalling(bool bFalling) {
    if (bFalling) {
        m_usMovementFlags |= 0x4000;
        if (!GetFlagBit4()) SetUseAirPhysicsFlag();
    } else {
        m_usMovementFlags &= ~0x4000;
        if (GetFlagBit4() && !GetMovementBit(15)) ClearUseAirPhysicsFlag();
        *(NiPoint3*)m_afVelocity = NiPoint3::ZERO;
    }
}

void MobileSpellProjectile::SaveSpellProjectile(char* pcRecord) {
    if (pcRecord) {
        SaveProjectile(pcRecord);
        SpellProjectileSaveData* pData = (SpellProjectileSaveData*)pcRecord;
        pData->m_uiSpellInstanceSerial = m_uiSpellInstanceSerial;
        pData->m_fRotationSpeed = m_fRotationSpeed;
    }
}
