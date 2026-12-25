// MobileObject's constructor.
#include <game/mobile.h>
#include <game/reference.h>

enum { OBJECT_TYPE_MOBILE = 0x4C424D4D };   // MMBL

// Takes its cell and where it was last lit from the reference, if there is one.
MobileObject::MobileObject(Reference* pReference) {   // 0x0055e3e0
    Initialize();
    m_kObjectType.m_iType = OBJECT_TYPE_MOBILE;
    m_sCellX = 0x7FFF;
    m_sCellY = 0x7FFF;
    if (pReference) {
        m_pReference = pReference;
        m_sCellX = (short)pReference->m_kPosition.x >> 13;
        m_sCellY = (short)pReference->m_kPosition.y >> 13;
        *(NiPoint3*)m_afPositionAtLastLightUpdate = pReference->m_kPosition;
    }
    m_uiActorFlags |= 0x20;
}
