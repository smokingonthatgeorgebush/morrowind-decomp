// TES3::Cell: the name, grid coordinates (interior cells reuse the memory, so the
// accessors check the interior flag first) and adding references.
#include <string.h>
#include <game/cell.h>
#include <game/reference.h>
#include <game/region.h>
#include <game/util.h>
#include <game/data_handler.h>
#include <game/game_setting.h>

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

Reference* __stdcall FindReferenceBySourceID(unsigned int uiSourceID, bool bSkipDeleted, ReferenceList* pList) {
    if (!pList) return 0;
    Reference* pReference = pList->GetHead();
    while (pReference) {
        if (pReference->m_uiSourceID == uiSourceID) {
            if (!bSkipDeleted) return pReference;
            bool bDeleted = (pReference->m_uiObjectFlags >> 5) & 1;
            if (!bDeleted) return pReference;
        }
        pReference = pList->GetNext(pReference);
    }
    return 0;
}

Reference* Cell::GetReferenceBySourceID(unsigned int uiSourceID, bool bSkipDeleted) {
    Reference* pReference = FindReferenceBySourceID(uiSourceID, bSkipDeleted, &m_kActors);
    if (pReference) return pReference;
    pReference = FindReferenceBySourceID(uiSourceID, bSkipDeleted, &m_kPersistentRefs);
    if (pReference) return pReference;
    pReference = FindReferenceBySourceID(uiSourceID, bSkipDeleted, &m_kTemporaryRefs);
    if (pReference) return pReference;
    return 0;
}

void Cell::ProcessMovedReferences() {
    if (m_pMovedReferences) {
        for (IteratedList::Node* pNode = m_pMovedReferences->GetFirst(); pNode; pNode = m_pMovedReferences->GetNext()) {
            ProcessMovedReference((CellMovedReference*)pNode->m_pData);
        }
    }
}

CellMovedReference* Cell::FindMovedReference(Reference* pReference) {
    if (m_pMovedReferences) {
        for (IteratedList::Node* pNode = m_pMovedReferences->GetFirst(); pNode; pNode = m_pMovedReferences->GetNext()) {
            CellMovedReference* pMoved = (CellMovedReference*)pNode->m_pData;
            if (pMoved && pMoved->m_pReference == pReference) return pMoved;
        }
    }
    return 0;
}

void Cell::RemoveMovedReference(CellMovedReference* pMoved) {
    if (pMoved) {
        m_pMovedReferences->RemoveData(pMoved);
        if (!m_pMovedReferences->m_uiCount) {
            delete m_pMovedReferences;
            m_pMovedReferences = 0;
        }
    }
}

void Cell::DeleteMovedReferences() {
    if (m_pMovedReferences) {
        for (IteratedList::Node* pNode = m_pMovedReferences->GetFirst(); pNode; pNode = m_pMovedReferences->GetFirst()) {
            delete (CellMovedReference*)pNode->m_pData;
            m_pMovedReferences->RemoveNode(pNode);
        }
        delete m_pMovedReferences;
        m_pMovedReferences = 0;
    }
}

void Cell::SetFlag10(bool bSet) {
    unsigned char* pucFlags = (unsigned char*)&m_uiCellFlags;
    if (bSet) *pucFlags |= 0x10;
    else *pucFlags &= ~0x10;
}

int Cell::GetReferenceCount() {
    int iCount = m_kActors.GetCount();
    iCount += m_kPersistentRefs.GetCount();
    iCount += m_kTemporaryRefs.GetCount();
    return iCount;
}

void Cell::SetInterior(bool bInterior) {
    unsigned char* pucFlags = (unsigned char*)&m_uiCellFlags;
    if (bInterior) *pucFlags |= 0x1;
    else *pucFlags &= ~0x1;
}

// An unnamed exterior cell shows its region's name, or the default cell name.
const char* Cell::GetDisplayName() {
    if (!(m_uiCellFlags & 1) && (!m_pcName || !*m_pcName)) {
        if (m_pRegion) return m_pRegion->m_szName;
        return g_pDataHandler->m_pNonDynamicData->m_ppGameSettings[GMST_sDefaultCellname]->m_pcValue;
    }
    if (m_pcName) return m_pcName;
    return g_szEmptyString;
}

void Cell::SetLandscape(Landscape* pLandscape) {
    if (m_pLandscape) delete m_pLandscape;
    m_pLandscape = pLandscape;
}

void Cell::SetPathGrid(PathGrid* pPathGrid) {
    if (pPathGrid) {
        delete m_pPathGrid;
        m_pPathGrid = pPathGrid;
    }
}

void Cell::SetWaterLevel(float fWaterLevel) {
    unsigned char ucFlags = (unsigned char)m_uiCellFlags;
    if ((ucFlags & 1) && !(ucFlags & 0x80)) m_fWaterLevel = fWaterLevel;
}
