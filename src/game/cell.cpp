// TES3::Cell: the name, grid coordinates (interior cells reuse the memory, so the
// accessors check the interior flag first) and adding references.
#include <string.h>
#include <game/cell.h>
#include <game/reference.h>
#include <game/region.h>
#include <game/util.h>

void Cell::SetModified(bool bModified) {
    unsigned char* pucFlags = (unsigned char*)&m_uiCellFlags;
    if (bModified) *pucFlags |= 0x8;
    else *pucFlags &= ~0x8;
}

// An exterior cell named after its region keeps no name of its own.
void Cell::SetName(const char* pcName) {
    char szName[64];
    if (pcName && *pcName && ((m_uiCellFlags & 1) || !m_pRegion || _stricmp(m_pRegion->GetObjectID(), pcName))) {
        strncpy(szName, pcName, sizeof(szName) - 1);
        szName[sizeof(szName) - 1] = 0;
    } else {
        strcpy(szName, g_szEmptyString);
    }
    TES3_SetStringSlot(&m_pcName, szName);
}

Region* Cell::GetRegion() {
    unsigned char ucFlags = (unsigned char)m_uiCellFlags;
    if ((ucFlags & 1) && !(ucFlags & 0x80)) return 0;
    return m_pRegion;
}

int Cell::GetExteriorGridX() {
    if (m_uiCellFlags & 1) return 0;
    return m_iGridX;
}

void Cell::SetGridX(int iX) {
    if (!(m_uiCellFlags & 1)) m_iGridX = iX;
}

int Cell::GetExteriorGridY() {
    if (m_uiCellFlags & 1) return 0;
    return m_iGridY;
}

void Cell::SetGridY(int iY) {
    if (!(m_uiCellFlags & 1)) m_iGridY = iY;
}

// Actors go to the actor list, everything else to the persistent list.
void Cell::InsertReference(Reference* pReference) {
    if (pReference && pReference->m_pBaseObject) {
        switch (pReference->m_pBaseObject->m_kObjectType.Get()) {
        case 0x41455243:   // CREA
        case 0x43455243:   // CREC
        case 0x4343504E:   // NPCC
        case 0x5F43504E:   // NPC_
            m_kActors.PushBack(pReference);
            break;
        default:
            m_kPersistentRefs.PushBack(pReference);
            break;
        }
    }
}

Reference* Cell::GetFirstReference() {
    Reference* pReference;
    ReferenceList* pList = &m_kPersistentRefs;
    if (pList && (pReference = pList->GetHead()) != 0) return pReference;
    pList = &m_kTemporaryRefs;
    if (pList && (pReference = pList->GetHead()) != 0) return pReference;
    pList = &m_kActors;
    if (!pList) return 0;
    return pList->GetHead();
}

// The first reference of pList whose target ID matches; with bSkipDeleted a
// match flagged deleted (bit 5) is passed over. The same body is inlined once
// per list in GetReferenceBySourceID.
Reference* __stdcall FindReferenceByTargetID(unsigned int uiTargetID, bool bSkipDeleted, ReferenceList* pList) {
    if (!pList) return 0;
    Reference* pReference = pList->GetHead();
    while (pReference) {
        if (pReference->m_uiTargetID == uiTargetID) {
            if (!bSkipDeleted) return pReference;
            bool bDeleted = (pReference->m_uiObjectFlags >> 5) & 1;
            if (!bDeleted) return pReference;
        }
        pReference = pList->GetNext(pReference);
    }
    return 0;
}
