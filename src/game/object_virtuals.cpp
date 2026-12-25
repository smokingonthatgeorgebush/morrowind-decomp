// BaseObject and Object: default virtuals and queries by record type.
#include <game/actor.h>
#include <game/debug.h>
#include <game/object.h>

void BaseObject::Copy(BaseObject* pFrom, int iUnused) {
    int i;
    for (i = 0; i < 24; i++) {
        if (g_aiObjectTypeTags[i] == m_kObjectType.m_iType) break;
    }
    ReportWarning("Trying to copy object \"%s\".\r\nNo copy function for %s object types.\r\n", pFrom->GetObjectID(), g_apcObjectTypeNames[i]);
}

float BaseObject::GetScale() {
    unsigned short usScale = (unsigned short)(m_uiObjectFlags >> 16);
    if (usScale && !IsLocationMarker()) return usScale * 0.001f;
    return 1.0f;
}

// Actors that are cloned for each reference, and the clones, have none.
void* Object::GetUniqueReference() {
    switch (m_kObjectType.m_iType) {
    case 'CTNC':
    case 'CCPN':
    case 'CERC':
        return 0;
    case 'AERC':
    case 'TNOC':
    case '_CPN':
        if (((Actor*)this)->m_uiActorFlags & 8) break;
        return 0;
    }
    return m_pReferenceToThis;
}
