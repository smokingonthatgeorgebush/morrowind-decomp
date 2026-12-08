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

// NOT MATCHING YET (0x004f0ff0): 65 bytes against 64. The original inverts and
// shifts only `al` (`not al; shr al, 3; and al, 1`); masks, casts and
// bit-fields all compile to the 32-bit forms.
bool BaseObject::IsActorInstance() {
    switch (m_kObjectType.m_iType) {
    case 'CTNC':
    case 'CCPN':
    case 'CERC':
        return true;
    case 'AERC':
    case 'TNOC':
    case '_CPN':
        return !((((Actor*)this)->m_uiActorFlags >> 3) & 1);
    }
    return false;
}

// NOT MATCHING YET (0x004f10d0): the original shares one `return 0` between
// the instance tags and the flag test, ahead of the second comparison branch;
// a switch duplicates it and calling IsActorInstance() compiles longer.
// Also tried: goto into the flag test, an inline predicate, a result local and
// if chains. Only putting the three instance cases inside an `if (0)` ahead of
// the `return 0` matched, which is not plausible source, so it is not used.
void* Object::GetUniqueReference() {
    switch (m_kObjectType.m_iType) {
    case 'CTNC':
    case 'CCPN':
    case 'CERC':
        return 0;
    case 'AERC':
    case 'TNOC':
    case '_CPN':
        if (!(((Actor*)this)->m_uiActorFlags & 8)) return 0;
    }
    return m_pReferenceToThis;
}
