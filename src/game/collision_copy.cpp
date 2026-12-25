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
    m_afPoint[0] = kOther.m_afPoint[0];
    m_afPoint[1] = kOther.m_afPoint[1];
    m_afPoint[2] = kOther.m_afPoint[2];
    m_afObjectPosition[0] = kOther.m_afObjectPosition[0];
    m_afObjectPosition[1] = kOther.m_afObjectPosition[1];
    m_afObjectPosition[2] = kOther.m_afObjectPosition[2];
    m_afVelocity[0] = kOther.m_afVelocity[0];
    m_afVelocity[1] = kOther.m_afVelocity[1];
    m_afVelocity[2] = kOther.m_afVelocity[2];
    CopyPointer(m_spColliderRoot, kOther.m_spColliderRoot);
    m_pColliderRef = kOther.m_pColliderRef;
    CopyPointer(m_spNode34, kOther.m_spNode34);
    m_asQuantizedNormal[0] = kOther.m_asQuantizedNormal[0];
    m_asQuantizedNormal[1] = kOther.m_asQuantizedNormal[1];
    m_asQuantizedNormal[2] = kOther.m_asQuantizedNormal[2];
    m_ucCollisionType = kOther.m_ucCollisionType;
    m_ucProcessingState = kOther.m_ucProcessingState;
    return *this;
}
