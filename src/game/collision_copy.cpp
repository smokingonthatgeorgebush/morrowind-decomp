// Copying a collision result.
#include <game/mobile.h>

// Assignment between smart pointers. NiPointer in ni/NiRefObject.h only takes a
// plain pointer, which reads the source once where the original reads it again
// after the test.
template <class T> static inline void CopyPointer(NiPointer<T>& spTo, const NiPointer<T>& spFrom) {
    if (spTo.m_pObject != spFrom.m_pObject) {
        if (spTo.m_pObject) spTo.m_pObject->DecRefCount();
        spTo.m_pObject = spFrom.m_pObject;
        if (spTo.m_pObject) spTo.m_pObject->IncRefCount();
    }
}

Collision& Collision::operator=(const Collision& kOther) {   // 0x00554710
    m_bValid = kOther.m_bValid;
    m_fTime = kOther.m_fTime;
    m_kPoint.x = kOther.m_kPoint.x;
    m_kPoint.y = kOther.m_kPoint.y;
    m_kPoint.z = kOther.m_kPoint.z;
    m_kObjectPosition.x = kOther.m_kObjectPosition.x;
    m_kObjectPosition.y = kOther.m_kObjectPosition.y;
    m_kObjectPosition.z = kOther.m_kObjectPosition.z;
    m_kVelocity.x = kOther.m_kVelocity.x;
    m_kVelocity.y = kOther.m_kVelocity.y;
    m_kVelocity.z = kOther.m_kVelocity.z;
    CopyPointer(m_spColliderRoot, kOther.m_spColliderRoot);
    m_pColliderRef = kOther.m_pColliderRef;
    CopyPointer(m_spNode34, kOther.m_spNode34);
    m_kNormal.m_sX = kOther.m_kNormal.m_sX;
    m_kNormal.m_sY = kOther.m_kNormal.m_sY;
    m_kNormal.m_sZ = kOther.m_kNormal.m_sZ;
    m_ucCollisionType = kOther.m_ucCollisionType;
    m_ucProcessingState = kOther.m_ucProcessingState;
    return *this;
}
