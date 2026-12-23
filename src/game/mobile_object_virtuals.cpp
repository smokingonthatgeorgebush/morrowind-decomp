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

// Entering builds a fresh array of 30 collision results; leaving releases it.
// Original bug: the results are reset only when the array pointer is null
// (never, right after new[]), and then through that null pointer. The loop
// counts bytes: the original compares the offset unsigned.
void MobileObject::EnterLeaveSimulation(bool bEnter) {
    m_uiActorFlags = bEnter ? (m_uiActorFlags | MOBILE_FLAG_ACTIVE_IN_SIMULATION)
                            : (m_uiActorFlags & ~MOBILE_FLAG_ACTIVE_IN_SIMULATION);
    if (!bEnter) {
        ResetCollisionGroup();
        SetActorFlag40(false);
        delete[] m_pCollisions;
        m_pCollisions = 0;
        m_ucCountCollisionResults = 0;
        return;
    }
    SetActorFlag40(true);
    m_pCollisions = new Collision[30];
    for (unsigned int i = 0; i < 30 * sizeof(Collision); i += sizeof(Collision)) {
        if (!m_pCollisions) {
            Collision* pCollision = (Collision*)((char*)m_pCollisions + i);
            pCollision->m_bValid = false;
            pCollision->m_ucCollisionType = 6;
            pCollision->m_fTime = 0.0f;
            *(NiPoint3*)pCollision->m_afPoint = NiPoint3::ZERO;
            *(NiPoint3*)pCollision->m_afObjectPosition = NiPoint3::ZERO;
            *(NiPoint3*)pCollision->m_afVelocity = NiPoint3::ZERO;
            pCollision->m_asQuantizedNormal[0] = (short)(NiPoint3::ZERO.x * 32767.0f);
            pCollision->m_asQuantizedNormal[1] = (short)(NiPoint3::ZERO.y * 32767.0f);
            pCollision->m_asQuantizedNormal[2] = (short)(NiPoint3::ZERO.z * 32767.0f);
            pCollision->m_spColliderRoot = 0;
            pCollision->m_pColliderRef = 0;
            pCollision->m_ucProcessingState = 2;
            pCollision->m_spNode34 = 0;
        }
    }
}
