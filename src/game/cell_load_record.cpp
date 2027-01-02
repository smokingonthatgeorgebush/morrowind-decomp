// Cell::LoadObjectSpecific: reads the rest of a cell's record, with its references.
#include <stdlib.h>
#include <string.h>
#include <game/actor.h>
#include <game/cell.h>
#include <game/cell_moved_references.h>
#include <game/data_handler.h>
#include <game/debug.h>
#include <game/iterated_list.h>
#include <game/reference.h>
#include <game/region.h>
#include <game/string_buffer.h>
#include <game/tes3_file.h>

// The chunk of a piece of an interior's fog of war.
struct InteriorFogOfWarChunk {
    signed char m_cX;
    signed char m_cY;
    unsigned int m_auiBits[8];
};

struct InteriorLightChunk {
    unsigned int m_uiAmbientColor;
    unsigned int m_uiSunColor;
    unsigned int m_uiFogColor;
    float m_fFogDensity;
};

static inline void CopyFogOfWarBits(FogOfWar* pFog, const unsigned int* puiBits) {
    if (puiBits) {
        unsigned int uiSize = sizeof(pFog->m_auiBits);
        memcpy(pFog->m_auiBits, puiBits, uiSize);
    }
}

static inline CellSourceMod* FindSourceMod(Cell* pOwner, TES3File* pFile) {
    CellSourceMod* pResult = 0;
    if (pFile) {
        for (IteratedList::Node* pNode = pOwner->m_kAllSourceMods.GetFirst(); pNode; pNode = pOwner->m_kAllSourceMods.GetNext()) {
            CellSourceMod* pMod = (CellSourceMod*)pNode->m_pData;
            if (pMod && pMod->m_pFile == pFile) {
                pResult = pMod;
                break;
            }
        }
    }
    return pResult;
}

static inline void DeleteMovedReferenceBySourceID(Cell* pCell, unsigned int uiSourceID) {
    CellMovedReference* pMoved = FindMovedReferenceBySourceIDInline(pCell, uiSourceID);
    if (pMoved) {
        RemoveMovedReferenceInline(pCell, pMoved);
        delete pMoved;
    }
}

static inline Reference* FindBySourceID(unsigned int uiSourceID, bool bSkipDeleted, ReferenceList* pList) {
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

static inline Reference* FindByTargetID(unsigned int uiTargetID, bool bSkipDeleted, ReferenceList* pList) {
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

static inline Reference* GetBySourceID(Cell* pCell, unsigned int uiSourceID) {
    Reference* pReference = FindBySourceID(uiSourceID, false, &pCell->m_kActors);
    if (pReference) return pReference;
    pReference = pCell->FindReferenceBySourceID(uiSourceID, false, &pCell->m_kPersistentRefs);
    if (pReference) return pReference;
    return pCell->FindReferenceBySourceID(uiSourceID, false, &pCell->m_kTemporaryRefs);
}

static inline Reference* GetByTargetID(Cell* pCell, unsigned int uiTargetID) {
    Reference* pReference = FindByTargetID(uiTargetID, false, &pCell->m_kActors);
    if (pReference) return pReference;
    pReference = pCell->FindReferenceByTargetID(uiTargetID, false, &pCell->m_kPersistentRefs);
    if (pReference) return pReference;
    return pCell->FindReferenceByTargetID(uiTargetID, false, &pCell->m_kTemporaryRefs);
}

static inline TES3File* SaveGameDuringLoad(DataHandler* pHandler) {
    return pHandler->GetNonDynamicData()->m_pSaveGameDuringLoadSave;
}

bool Cell::LoadObjectSpecific(TES3File* pFile) {   // 0x004dcbb0
    CellMovedReference* pMoved = 0;
    char* pcBuffer = g_kThreadSafeStringBuffer.Get();
    MapNote kNote;
    if (pFile->GetFirstSubrecord() != 'LLEC') return false;

    bool bDeleted = (m_uiObjectFlags >> 5) & 1;
    unsigned int uiFlags = pFile->m_kCurrentFormHeader.m_uiFlags;
    m_uiObjectFlags = uiFlags;
    SetDeleted(bDeleted);
    do {
        switch ((int)pFile->GetNextSubrecord()) {
        case '8MAN':   // what the player has uncovered of the map
            if (m_uiCellFlags & 1) {
                InteriorFogOfWarChunk kChunk;
                pFile->ReadChunkData(&kChunk, sizeof(kChunk));
                CopyFogOfWarBits(FindInteriorFogOfWar(kChunk.m_cX, kChunk.m_cY, true), kChunk.m_auiBits);
            } else {
                unsigned int auiBits[8];
                pFile->ReadChunkData(auiBits, sizeof(auiBits));
                if (!m_pFogOfWar) m_pFogOfWar = new FogOfWar;
                CopyFogOfWarBits(m_pFogOfWar, auiBits);
            }
            SetObjectModified(true);
            break;
        case '5MAN':
            if (!HasOwnWater()) pFile->ReadChunkData(&m_uiRegionMapColor, 4);
            break;
        case 'ATAD':
            ReportWarning("Attempting to reload data for cell '%s'. This cell may be corrupt!!", GetObjectID());
            break;
        case 'IBMA': {
            InteriorLightChunk kLight;
            pFile->ReadChunkData(&kLight, 0);
            m_uiAmbientColor = kLight.m_uiAmbientColor;
            m_uiSunColor = kLight.m_uiSunColor;
            m_uiFogColor = kLight.m_uiFogColor;
            m_fFogDensity = kLight.m_fFogDensity;
            break;
        }
        case 'FRVM':   // the next reference is in another cell now
            pMoved = new CellMovedReference;
            pMoved->m_ucFlags |= 2;
            pFile->ReadChunkData(&pMoved->m_uiSourceID, 4);
            if (FindMovedReferenceBySourceIDInline(this, pMoved->m_uiSourceID)) {
                DeleteMovedReferenceBySourceID(this, pMoved->m_uiSourceID);
            }
            if (pMoved) {
                if (!m_pMovedReferences) m_pMovedReferences = new IteratedList;
                m_pMovedReferences->AddTail(pMoved);
            }
            break;
        case 'DCPM': {
            NiPoint3 kPosition;
            pFile->ReadChunkData(&kPosition, sizeof(kPosition));
            kNote.m_fX = kPosition.x;
            kNote.m_fY = kPosition.y;
            kNote.m_iUnknown08 = (int)kPosition.z;
            break;
        }
        case 'MANC':   // the interior cell it moved to
            if (pMoved) {
                pMoved->m_ucFlags |= 4;
                pFile->ReadChunkData(pcBuffer, 260);
                char* pcName = (char*)malloc(strlen(pcBuffer) + 1);
                strcpy(pcName, pcBuffer);
                pMoved->m_pcUnknown0C = pcName;
            }
            break;
        case 'TDNC':   // or the grid position of the exterior cell
            if (pMoved) {
                void* pGrid = malloc(8);
                pFile->ReadChunkData(pGrid, 8);
                pMoved->m_pUnknown0C = pGrid;
            }
            break;
        case 'VTNI':
            if (HasOwnWater()) {
                int iWaterLevel = 0;
                pFile->ReadChunkData(&iWaterLevel, 0);
                m_fWaterLevel = (float)iWaterLevel;
            }
            break;
        case 'RMRF': {
            unsigned int uiID;
            bool bIsNew = true;
            bool bMissing = false;
            bool bNoMaster = false;
            bool bIsMovedHere = false;
            Reference* pReference = 0;
            pFile->ReadChunkData(&uiID, 0);
            unsigned int uiSourceID = 0;
            if (uiID & 0xff000000) {
                TES3File* pMaster = pFile->GetMaster(uiID >> 24);
                if (pMaster && pMaster->m_iLoadIndex) {
                    uiSourceID = ((pMaster->m_iLoadIndex << 24) + 0xffffff) & uiID;
                } else {
                    bNoMaster = true;
                }
                if (pMoved) {
                    unsigned int uiOther = pMoved->m_uiSourceID;
                    if (uiOther != uiSourceID && (uiOther & 0xffffff) != (uiSourceID & 0xffffff)) {
                        if (!bNoMaster) {
                            ReportWarning("MovedRef (%i) and LoadRef (%i) mismatch in load for Cell '%s' (%i, %i).",
                                pMoved->m_uiSourceID, uiSourceID, GetObjectID(), m_iGridX, m_iGridY);
                        }
                        RemoveMovedReferenceInline(this, pMoved);
                        delete pMoved;
                        pMoved = 0;
                    }
                }
                uiID &= 0xffffff;
                if (bNoMaster || !(pReference = GetBySourceID(this, uiSourceID))) {
                    pReference = GetByTargetID(this, uiID);
                }
                if (!pReference) bMissing = true;
                if (pReference && pReference->m_pBaseObject) {
                    if (pReference->m_pBaseObject->IsActorInstance()) pReference->m_pBaseObject->m_pReferenceToThis = 0;
                    pReference->SetEmptyInventory(false);
                    pReference->SetDisabled(false);
                    bIsNew = false;
                    pReference->RemoveAllAttachments();
                }
            }
            if (pMoved && bMissing) {
                pMoved->m_ucFlags |= 8;
                bMissing = false;
                bIsMovedHere = true;
            }

            bool bAddToCell = false;
            if (bIsNew) {
                bAddToCell = true;
                pReference = new Reference;
                DataHandler* const& pHandler = g_pDataHandler;
                TES3File* pSaveGame = SaveGameDuringLoad(pHandler);
                if (pFile != pSaveGame && !bMissing && !bIsMovedHere) {
                    pReference->m_uiTargetID = uiID;
                    unsigned int uiLoadIndex = pFile->m_iLoadIndex;
                    pReference->m_uiSourceID = (uiLoadIndex << 24) + uiID;
                    pReference->SetFlag01(true);
                } else if (pFile == pSaveGame && !bMissing && !bIsMovedHere) {
                    pReference->m_uiTargetID = 0;
                    pReference->m_uiSourceID = 0;
                    pReference->SetFlag01(false);
                } else {
                    pReference->m_uiTargetID = uiID;
                    pReference->m_uiSourceID = uiSourceID;
                    pReference->SetFlag01(true);
                }
                unsigned int uiHighest = pFile->m_i4EC;
                if (uiID > uiHighest) pFile->m_i4EC = uiID;
                pReference->SetSourceMod(pFile);
            } else if (pReference && !pFile->GetFlag08()) {
                pReference->SetSourceMod(pFile);
                unsigned int uiLoadIndex = pFile->m_iLoadIndex;
                pReference->m_uiSourceID = (uiLoadIndex << 24) + uiID;
            }

            if ((bMissing || bIsMovedHere) && bIsNew) {
                NonDynamicData* pData = g_pDataHandler->m_pNonDynamicData;
                if (pFile == pData->m_pSaveGameDuringLoadSave) bMissing = false;
            }
            if (bMissing && !bIsNew) {
                while (pFile->HasNextSubrecord()) {
                    int iTag = pFile->GetNextSubrecord();
                    if (iTag == 'ATAD' || iTag == 'ELED') break;
                    if (iTag == 'RCVL') {
                        char* pcID = g_kThreadSafeStringBuffer.Get();
                        Reference* pLeveled = new Reference;
                        pFile->HasNextSubrecord();
                        pFile->GetNextSubrecord();
                        pFile->ReadChunkData(pcID, 32);
                        LoadReference(pLeveled, pFile, false, true, this);
                    }
                }
            } else {
                if (pFile->GetFlag08()) pReference->SetObjectModified(true);
                if (pMoved) pMoved->m_pReference = pReference;
                bool bWasDeleted = (pReference->m_uiObjectFlags >> 5) & 1;
                if (LoadReference(pReference, pFile, bMissing, bAddToCell, this) && pFile->GetFlag20()) {
                    if (bWasDeleted) pReference->SetDeleted(true);
                    *(unsigned char*)&m_uiCellFlags |= 8;
                }
            }
            pMoved = 0;
            continue;
        }
        case 'NNGR':
            if (!HasOwnWater()) {
                pFile->ReadChunkData(pcBuffer, 32);
                m_pRegion = g_pDataHandler->m_pNonDynamicData->GetRegionById(pcBuffer);
                if (!m_pRegion) {
                    ReportWarning("Unable to find Region '%s' in Load for Cell '%s'.", pcBuffer, GetObjectID());
                }
            }
            break;
        case 'TGHW':
            if (HasOwnWater()) pFile->ReadChunkData(&m_fWaterLevel, 0);
            break;
        case 'TNPM': {
            unsigned int uiSize = pFile->GetChunkSize() + 1;
            kNote.m_pcText = (char*)malloc(uiSize);
            memset(kNote.m_pcText, 0, uiSize);
            pFile->ReadChunkData(kNote.m_pcText, uiSize);
            AddMapNote(&kNote.m_fX, kNote.m_iUnknown08, kNote.m_pcText);
            free(kNote.m_pcText);
            memset(&kNote, 0, sizeof(kNote));
            break;
        }
        case '0MAN':   // the temporary references are read when the cell is
            if (!g_pDataHandler->m_pNonDynamicData->IsSavingOrLoading()) {
                CellSourceMod* pMod = FindSourceMod(this, pFile);
                pMod->m_iUnknown08 = pFile->GetSubrecordFileOffset();
            }
            return true;
        }
    } while (pFile->HasNextSubrecord());
    return true;
}
