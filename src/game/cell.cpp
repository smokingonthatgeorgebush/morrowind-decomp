// TES3::Cell: the name, grid coordinates (interior cells reuse the memory, so the
// accessors check the interior flag first) and adding references.
#include <string.h>
#include <ni/NiNode.h>
#include <game/cell.h>
#include <game/reference.h>
#include <game/region.h>
#include <game/tes3_file.h>
#include <game/util.h>
#include <game/data_handler.h>
#include <game/game_setting.h>
#include <game/container.h>
#include <game/static.h>
#include <game/object_type.h>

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
        case OBJECT_TYPE_CREATURE:
        case OBJECT_TYPE_CREATURE_CLONE:
        case OBJECT_TYPE_NPC_CLONE:
        case OBJECT_TYPE_NPC:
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
Reference* Cell::FindReferenceByTargetID(unsigned int uiTargetID, bool bSkipDeleted, ReferenceList* pList) {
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

Reference* Cell::FindReferenceBySourceID(unsigned int uiSourceID, bool bSkipDeleted, ReferenceList* pList) {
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

void Cell::ProcessMovedReferenceFor(Reference* pReference) {
    if (pReference) {
        bool bMoved = (pReference->m_uiObjectFlags >> 6) & 1;
        if (bMoved) {
            CellMovedReference* pMoved = FindMovedReference(pReference);
            if (pMoved) ProcessMovedReference(pMoved);
        }
    }
}

Landscape* Cell::GetOrCreateLandscape() {
    if (m_uiCellFlags & 1) return 0;
    if (!m_pLandscape) {
        m_pLandscape = new Landscape;
        m_pLandscape->m_iGridX = m_iGridX;
        m_pLandscape->m_iGridY = m_iGridY;
    }
    return m_pLandscape;
}

int FogOfWar::Save(TES3File* pFile) {
    return pFile->WriteChunkData('8MAN', m_auiBits, sizeof(m_auiBits));
}

int InteriorFogOfWar::Save(TES3File* pFile) {
    struct {
        signed char m_cX;
        signed char m_cY;
        unsigned int m_auiBits[8];
    } kChunk;
    kChunk.m_cX = m_cX;
    kChunk.m_cY = m_cY;
    memcpy(kChunk.m_auiBits, m_auiBits, sizeof(m_auiBits));
    return pFile->WriteChunkData('8MAN', &kChunk, sizeof(kChunk));
}

void Cell::ClearFogOfWar() {
    if (m_uiCellFlags & 1) delete m_pInteriorFogOfWar;
    else delete m_pFogOfWar;
    m_pFogOfWar = 0;
}

bool Cell::SetExteriorFogOfWar(int iX, int iY, bool bSet) {
    if (!m_pFogOfWar) m_pFogOfWar = new FogOfWar;
    bool bWasSet = m_pFogOfWar->SetBit(iX, iY, bSet);
    if (bWasSet != bSet) SetObjectModified(true);
    return bWasSet;
}

bool Cell::SetInteriorFogOfWar(int iSegmentX, int iSegmentY, int iX, int iY, bool bSet) {
    bool bWasSet = FindInteriorFogOfWar(iSegmentX, iSegmentY, true)->SetBit(iX, iY, bSet);
    if (bWasSet != bSet) SetObjectModified(true);
    return bWasSet;
}

InteriorFogOfWar* Cell::FindInteriorFogOfWar(int iSegmentX, int iSegmentY, bool bCreate) {
    InteriorFogOfWar* pLast = 0;
    InteriorFogOfWar* pFog;
    for (pFog = m_pInteriorFogOfWar; pFog; pFog = pFog->m_pNext) {
        if (pFog->m_cX == iSegmentX && pFog->m_cY == iSegmentY) break;
        pLast = pFog;
    }
    if (!pFog && bCreate) {
        if (pLast) {
            pLast->m_pNext = new InteriorFogOfWar(iSegmentX, iSegmentY);
            return pLast->m_pNext;
        }
        m_pInteriorFogOfWar = new InteriorFogOfWar(iSegmentX, iSegmentY);
        return m_pInteriorFogOfWar;
    }
    return pFog;
}

unsigned int* Cell::GetInteriorFogOfWarBits(int iSegmentX, int iSegmentY) {
    InteriorFogOfWar* pFog = FindInteriorFogOfWar(iSegmentX, iSegmentY, false);
    if (pFog) return pFog->m_auiBits;
    return 0;
}

bool Cell::HasSourceMod(TES3File* pFile) {
    for (IteratedList::Node* pNode = m_kAllSourceMods.GetFirst(); pNode; pNode = m_kAllSourceMods.GetNext()) {
        if (((CellSourceMod*)pNode->m_pData)->m_pFile == pFile) return true;
    }
    return false;
}

MapNote* Cell::FindMapNote(const float* pfPosition) {
    if (m_pMapNotes) {
        IteratedList::Node* pNode = m_pMapNotes->GetFirst();
        if (pNode) {
            do {
                MapNote* pNote = (MapNote*)pNode->m_pData;
                if (pNote->m_fX == pfPosition[0] && pNote->m_fY == pfPosition[1]) return pNote;
            } while ((pNode = m_pMapNotes->GetNext()) != 0);
        }
    }
    return 0;
}

void Cell::RemoveMapNote(const float* pfPosition) {
    MapNote* pNote = FindMapNote(pfPosition);
    if (pNote) {
        m_pMapNotes->RemoveData(pNote);
        free(pNote->m_pcText);
        delete pNote;
    }
}

void Cell::RemoveAllMapNotes() {
    if (m_pMapNotes) {
        for (IteratedList::Node* pNode = m_pMapNotes->GetFirst(); pNode; pNode = m_pMapNotes->GetFirst()) {
            MapNote* pNote = (MapNote*)pNode->m_pData;
            m_pMapNotes->RemoveNode(pNode);
            free(pNote->m_pcText);
            delete pNote;
        }
    }
}

void Cell::AddMovedReference(Reference* pReference) {
    CellMovedReference* pMoved = FindMovedReference(pReference);
    if (pMoved) {
        pMoved->m_ucFlags &= ~1;
        return;
    }
    pMoved = new CellMovedReference;
    pMoved->m_uiSourceID = pReference->m_uiSourceID;
    pMoved->m_pReference = pReference;
    if (pMoved) {
        if (!m_pMovedReferences) m_pMovedReferences = new IteratedList;
        m_pMovedReferences->AddTail(pMoved);
    }
}

// Moves a reference into this cell. The cell it came from keeps an entry for it
// if it is from a master file; coming back drops the entry. The last part is
// InsertReference without the test for a missing object.
void Cell::AddReference(Reference* pReference) {
    if (!pReference) return;
    if (pReference->GetFromMaster() || pReference->GetLeveledBaseReference()) {
        if (pReference->GetMovedReference()) {
            CellMovedReference* pMoved = FindMovedReference(pReference);
            if (pMoved) {
                pReference->SetFlagMovedRef(false);
                RemoveMovedReference(pMoved);
                delete pMoved;
            }
        } else {
            Cell* pOriginal = pReference->GetCell();
            if (pOriginal != this && pOriginal) {
                pReference->SetFlagMovedRef(true);
                pOriginal->SetObjectModified(true);
                pOriginal->AddMovedReference(pReference);
            }
        }
    }
    if (pReference->GetOwningCollection()) pReference->GetOwningCollection()->Remove(pReference);
    switch (pReference->m_pBaseObject->m_kObjectType.Get()) {
    case 'AERC':
    case 'CERC':
    case 'CCPN':
    case '_CPN':
        m_kActors.PushBack(pReference);
        break;
    default:
        m_kPersistentRefs.PushBack(pReference);
        break;
    }
}

void Cell::AddMapNote(const float* pfPosition, int iUnknown08, const char* pcText) {
    if (!pcText) return;
    int iLength = strlen(pcText);
    if (!iLength) return;
    if (!m_pMapNotes) m_pMapNotes = new IteratedList;
    else RemoveMapNote(pfPosition);
    MapNote* pNote = new MapNote;
    pNote->m_fX = pfPosition[0];
    pNote->m_fY = pfPosition[1];
    pNote->m_iUnknown08 = iUnknown08;
    pNote->m_pcText = (char*)malloc(iLength + 1);
    memset(pNote->m_pcText, 0, iLength + 1);
    strcpy(pNote->m_pcText, pcText);
    m_pMapNotes->AddTail(pNote);
    SetObjectModified(true);
}

Reference* Cell::CreateLootBag(Reference* pReference) {
    Reference* pBag = 0;
    if (g_pLootBag && pReference) {
        pBag = new Reference;
        pBag->m_pBaseObject = (PhysicalObject*)g_pLootBag;
        NiPoint3 kPosition;
        kPosition = pReference->m_kPosition;
        NiPoint3 kMinimum;
        kPosition.z += pReference->m_pBaseObject->GetBoundingBoxMin(&kMinimum)->z;
        if (!g_pLootBag->GetSceneGraphNode()) pBag->GetSceneGraphNode();
        NiPoint3 kBagMinimum;
        kPosition.z -= g_pLootBag->GetBoundingBoxMin(&kBagMinimum)->z;
        pBag->m_kPosition = kPosition;
        g_pLootBag->InitializeReference(pBag);
        pBag->SetObjectModified(true);
        pBag->m_pBaseObject->SetObjectModified(true);
        InsertReference(pBag);
        pBag->ResetVisualNode(false);
    }
    return pBag;
}

Cell::Cell() : m_kActors(0), m_kPersistentRefs(0), m_kTemporaryRefs(0) {
    memset(&m_uiCellFlags, 0, 5 * sizeof(unsigned int));
    m_kPersistentRefs.m_pCell = this;
    m_kActors.m_pCell = this;
    g_pcAnimGroupListName = "CELL constructor tempobjlist";
    m_kTemporaryRefs.m_pCell = this;
    m_pFogOfWar = 0;
    m_pMoveRefSourceIDs = 0;
    m_pMapImage = 0;
    m_pLastModifyingFile = 0;
    m_pMovedReferences = 0;
    m_kObjectType.m_iType = 'LLEC';
    m_pStaticObjectsRoot = 0;
    m_pPathGrid = 0;
    m_fWaterLevel = 0.0f;
    m_pcName = 0;
    char szName[64];
    strcpy(szName, g_szEmptyString);
    TES3_SetStringSlot(&m_pcName, szName);
    m_pMapNotes = 0;
}

// NOT MATCHING YET (0x004db660): the last NiPointer release must call
// NiRefObject::DecRefCount (VC6's inline budget runs out there); ours
// inlines it, 10 bytes longer.
Cell::~Cell() {
    m_pPickObjectsRoot = 0;
    if (!GetInteriorFlag() && m_pLandscape) delete m_pLandscape;
    if (m_pPathGrid) delete m_pPathGrid;
    m_kPersistentRefs.Clear();
    m_kActors.Clear();
    DeleteMapImage(0);
    m_kTemporaryRefs.Clear();
    while (m_kAllSourceMods.m_uiCount) {
        IteratedList::Node* pNode = m_kAllSourceMods.GetFirst();
        delete (CellSourceMod*)pNode->m_pData;
        m_kAllSourceMods.RemoveNode(pNode);
    }
    if (m_pMoveRefSourceIDs) delete m_pMoveRefSourceIDs;
    if (GetInteriorFlag()) {
        if (m_pInteriorFogOfWar) delete m_pInteriorFogOfWar;
    } else {
        if (m_pFogOfWar) delete m_pFogOfWar;
    }
    m_pFogOfWar = 0;
    DeleteMovedReferences();
    char szName[64];
    strcpy(szName, g_szEmptyString);
    TES3_SetStringSlot(&m_pcName, szName);
    RemoveAllMapNotes();
    delete m_pMapNotes;
}
