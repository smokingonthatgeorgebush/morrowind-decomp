// TES3::NonDynamicData: the loaded game data, and looking records up in it.
#include <string.h>
#include <game/activator.h>
#include <game/alchemy.h>
#include <game/apparatus.h>
#include <game/armor.h>
#include <game/birthsign.h>
#include <game/body_part.h>
#include <game/book.h>
#include <game/cell.h>
#include <game/class.h>
#include <game/clothing.h>
#include <game/container.h>
#include <game/creature.h>
#include <game/data_handler.h>
#include <game/debug.h>
#include <game/dialogue.h>
#include <game/door.h>
#include <game/faction.h>
#include <game/game_setting.h>
#include <game/global_variable.h>
#include <game/ingredient.h>
#include <game/kill_counter.h>
#include <game/land_texture.h>
#include <game/leveled_list.h>
#include <game/light.h>
#include <game/lockpick.h>
#include <game/magic.h>
#include <game/magic_effect.h>
#include <game/magic_instance.h>
#include <game/misc_item.h>
#include <game/mob_manager.h>
#include <game/mobile.h>
#include <game/npc.h>
#include <game/probe.h>
#include <game/projectile_manager.h>
#include <game/race.h>
#include <game/reference.h>
#include <game/region.h>
#include <game/repair_tool.h>
#include <game/script.h>
#include <game/skill.h>
#include <game/sound.h>
#include <game/sound_generator.h>
#include <game/start_script.h>
#include <game/static.h>
#include <game/stl_list.h>
#include <game/string_buffer.h>
#include <game/tes3_file.h>
#include <game/vfx_manager.h>
#include <game/weapon.h>
#include <game/weather_controller.h>
#include <game/world_controller.h>

static Dialogue* s_pLoadingDialogue;   // the topic its INFO records join
static Cell* s_pLoadingCell;           // the last cell read

void NonDynamicData::DeleteObject(Object* pObject) {
    if (pObject) {
        m_pAllObjectsById->Remove(pObject->GetObjectID());
        m_pObjects->Remove((Reference*)pObject);
        pObject->SetOwningCollection(0);
    }
}

BaseObject* NonDynamicData::ResolveObject(const char* pcID) {
    return m_pAllObjectsById->Find(pcID);
}

Skill* NonDynamicData::GetSkill(int iSkill) {
    if (iSkill < 0 || iSkill >= SKILL_COUNT) return 0;
    return &m_akSkills[iSkill];
}

MagicEffect* NonDynamicData::GetMagicEffect(int iEffectID) {
    if (iEffectID < 0 || iEffectID >= 143) return 0;
    return &m_akMagicEffects[iEffectID];
}

// Looks through every cell twice: first passing over deleted references.
Reference* NonDynamicData::ResolveReferenceBySourceID(unsigned int uiSourceID) {
    StlList::Node* p;
    for (p = m_pCells->GetHead(); p; p = m_pCells->GetNextNode(p)) {
        Cell* pCell = (Cell*)p->m_pData;
        Reference* pReference = pCell->GetReferenceBySourceID(uiSourceID, true);
        if (pReference) return pReference;
    }
    for (p = m_pCells->GetHead(); p; p = m_pCells->GetNextNode(p)) {
        Cell* pCell = (Cell*)p->m_pData;
        Reference* pReference = pCell->GetReferenceBySourceID(uiSourceID, false);
        if (pReference) return pReference;
    }
    return 0;
}

Race* NonDynamicData::FindRace(const char* pcID) {
    for (IteratedList::Node* p = m_pRaces->GetFirst(); p; p = m_pRaces->GetNext()) {
        Race* pRace = (Race*)p->m_pData;
        if (!_stricmp(pRace->m_szID, pcID)) return pRace;
    }
    return 0;
}

Region* NonDynamicData::GetRegionById(const char* pcID) {
    for (IteratedList::Node* p = m_pRegions->GetFirst(); p; p = m_pRegions->GetNext()) {
        Region* pRegion = (Region*)p->m_pData;
        if (!_stricmp(pRegion->GetObjectID(), pcID)) return pRegion;
    }
    return 0;
}

Birthsign* NonDynamicData::FindBirthsign(const char* pcID) {
    for (IteratedList::Node* p = m_pBirthsigns->GetFirst(); p; p = m_pBirthsigns->GetNext()) {
        Birthsign* pBirthsign = (Birthsign*)p->m_pData;
        if (!_stricmp(pBirthsign->GetObjectID(), pcID)) return pBirthsign;
    }
    return 0;
}

Class* NonDynamicData::FindClass(const char* pcID) {
    for (IteratedList::Node* p = m_pClasses->GetFirst(); p; p = m_pClasses->GetNext()) {
        Class* pClass = (Class*)p->m_pData;
        if (!_stricmp(pClass->m_szID, pcID)) return pClass;
    }
    return 0;
}

Script* NonDynamicData::FindScriptByName(const char* pcID) {
    for (IteratedList::Node* p = m_pScripts->GetFirst(); p; p = m_pScripts->GetNext()) {
        Script* pScript = (Script*)p->m_pData;
        if (!_stricmp(pScript->GetObjectID(), pcID)) return pScript;
    }
    return 0;
}

Faction* NonDynamicData::FindFaction(const char* pcID) {
    for (IteratedList::Node* p = m_pFactions->GetFirst(); p; p = m_pFactions->GetNext()) {
        Faction* pFaction = (Faction*)p->m_pData;
        if (!_stricmp(pFaction->m_acObjectID, pcID)) return pFaction;
    }
    return 0;
}

// The sound list is shared with the sound thread.
Sound* NonDynamicData::FindSound(const char* pcID) {
    m_kSoundsCriticalSection.Enter("GetSound");
    for (IteratedList::Node* p = m_pSounds->GetFirst(); p; p = m_pSounds->GetNext()) {
        Sound* pSound = (Sound*)p->m_pData;
        if (!_stricmp(pSound->m_szID, pcID)) {
            m_kSoundsCriticalSection.Leave();
            return pSound;
        }
    }
    m_kSoundsCriticalSection.Leave();
    return 0;
}

GlobalVariable* NonDynamicData::FindGlobalVariable(const char* pcID) {
    for (IteratedList::Node* p = m_pGlobals->GetFirst(); p; p = m_pGlobals->GetNext()) {
        GlobalVariable* pGlobal = (GlobalVariable*)p->m_pData;
        if (!_stricmp(pGlobal->GetObjectID(), pcID)) return pGlobal;
    }
    return 0;
}

Dialogue* NonDynamicData::FindDialogue(const char* pcID) {
    return (Dialogue*)m_pAllDialoguesById->Find(pcID);
}

void NonDynamicData::AddDialogue(Dialogue* pDialogue) {
    if (pDialogue && !m_pAllDialoguesById->Find(pDialogue->GetTopicName())) {
        m_pAllDialoguesById->Add(pDialogue->GetTopicName(), pDialogue);
        m_pDialogues->AddTail(pDialogue);
    }
}

Cell* NonDynamicData::GetCellByIndex(unsigned int uiIndex) {
    if (m_pCells->GetCount() < uiIndex) {
        ReportWarning("DataHandler: internal error");
        return 0;
    }
    StlList::Node* p = m_pCells->GetHead();
    for (unsigned int i = 0; i < uiIndex; i++) p = m_pCells->GetNextNode(p);
    if (!p) return 0;
    return (Cell*)p->m_pData;
}

void NonDynamicData::ShowLocationOnMap(const char* pcName) {
    unsigned int uiCount = m_pCells->GetCount();
    for (unsigned int i = 0; i < uiCount; i++) {
        Cell* pCell = GetCellByIndex(i);
        if (!pCell->IsInterior() && !_strnicmp(pCell->GetNameOrEmpty(), pcName, strlen(pcName))) {
            DrawCellMapMarker(pCell, 0);
        }
    }
}

Cell* NonDynamicData::GetCellByName(const char* pcName) {
    for (StlList::Node* p = m_pCells->GetHead(); p; p = m_pCells->GetNextNode(p)) {
        Cell* pCell = (Cell*)p->m_pData;
        if (!_stricmp(pCell->GetObjectID(), pcName)) return pCell;
    }
    return 0;
}

Cell* NonDynamicData::GetCellByGrid(int iX, int iY) {
    StlList::Node* p;
    for (p = m_pCells->GetHead(); p; p = m_pCells->GetNextNode(p)) {
        Cell* pCell = (Cell*)p->m_pData;
        if (!pCell->IsInterior() && pCell->GetExteriorGridX() == iX && pCell->GetExteriorGridY() == iY) break;
    }
    if (p) {
        Cell* pCell = (Cell*)p->m_pData;
        if (pCell) return pCell;
    }
    return 0;
}

void NonDynamicData::DeleteAllCellMapImages() {
    for (StlList::Node* p = m_pCells->GetHead(); p; p = m_pCells->GetNextNode(p)) ((Cell*)p->m_pData)->DeleteMapImage(0);
}

TES3File* NonDynamicData::GetGameFile(const char* pcName) {
    StlList::Node* p = m_pGameFiles->GetHead();
    if (pcName) {
        for (; p; p = m_pGameFiles->GetNextNode(p)) {
            TES3File* pFile = (TES3File*)p->m_pData;
            if (!_stricmp(pcName, pFile->m_szFileName)) return pFile;
        }
    }
    return 0;
}

// iSex 0 is the male base animation, 1 the female one; iFirstPerson 1 picks
// the ".1st" file.
const char* NonDynamicData::GetBaseAnimationFile(int iSex, int iFirstPerson) {
    switch (iSex) {
    case 0:
        return iFirstPerson == 1 ? "base_anim.1st.nif" : "base_anim.nif";
    case 1:
        if (iFirstPerson == 1) return "base_anim_female.1st.nif";
        return "base_anim_female.nif";
    }
    return 0;
}

// The record layouts ConstructObject reads straight from a file.
struct CellRecordData {
    unsigned int m_uiFlags;
    int m_iGridX;
    int m_iGridY;
};
struct OldCellRecordData {
    unsigned int m_uiFlags;
    int m_iGridX;
    int m_iGridY;
    int m_aiUnknown[3];
};
struct PathGridRecordData {
    int m_iGridX;
    int m_iGridY;
    short m_sGranularity;
    unsigned short m_usNodeCount;
};
struct OldPathGridRecordData {
    int m_iGridX;
    int m_iGridY;
    char m_szCellName[32];
    short m_sGranularity;
    unsigned short m_usNodeCount;
};
struct SaveGameData {
    char m_szCellName[64];
    int m_iGridX;
    int m_iGridY;
    int m_iCurrentWeather;
    int m_iNextWeather;
    signed char m_cTransition;
    float m_fHoursRemaining;
    int m_iDaysRemaining;
    bool m_bSecundaRed;
};
struct CellMapHeader {
    bool m_bInterior;
    char m_szCellName[0x43];
    int m_iGridX;
    int m_iGridY;
    int m_aiUnknown[2];
};
struct ScriptRecordHeader {
    char m_szName[32];
    int m_aiCounts[5];
};

// Every record load ends the same way: the object reads itself, then takes
// its source file and flags from the file.
static inline bool LoadRecord(BaseObject* pObject, TES3File* pFile) {
    bool bFromMaster = pObject->GetFromMaster();
    bool bLoaded = pObject->LoadObjectSpecific(pFile);
    pObject->SetSourceMod(pFile);
    if (!bFromMaster) {
        pObject->SetFlag01(pFile->GetFlag01());
    } else {
        pObject->SetFlag01(true);
    }
    if (pFile->GetFlag08()) pObject->SetObjectModified(true);
    return bLoaded;
}

static inline StartScript* FindStartScript(NonDynamicData* pData, const char* pcID) {
    for (IteratedList::Node* p = pData->m_pStartScripts->GetFirst(); p; p = pData->m_pStartScripts->GetNext()) {
        StartScript* pScript = (StartScript*)p->m_pData;
        if (!_stricmp(pScript->GetObjectID(), pcID)) return pScript;
    }
    return 0;
}

static inline LandTexture* FindLandTexture(NonDynamicData* pData, const char* pcID) {
    for (IteratedList::Node* p = pData->m_pLandTextures->GetFirst(); p; p = pData->m_pLandTextures->GetNext()) {
        LandTexture* pTexture = (LandTexture*)p->m_pData;
        if (!_stricmp(pTexture->GetObjectID(), pcID)) return pTexture;
    }
    return 0;
}

static inline SoundGenerator* FindSoundGenerator(NonDynamicData* pData, const char* pcID) {
    pData->m_kSoundsCriticalSection.Enter("GetSoundGen");
    for (IteratedList::Node* p = pData->m_pSoundGenerators->GetFirst(); p; p = pData->m_pSoundGenerators->GetNext()) {
        SoundGenerator* pGenerator = (SoundGenerator*)p->m_pData;
        if (!_stricmp(pGenerator->m_szID, pcID)) {
            pData->m_kSoundsCriticalSection.Leave();
            return pGenerator;
        }
    }
    pData->m_kSoundsCriticalSection.Leave();
    return 0;
}

static inline const char* GetObjectTypeName(BaseObject* pObject) {
    for (int i = 0; i < 25; i++) {
        if (g_aiObjectTypeTags[i] == pObject->m_kObjectType.Get()) return g_apcObjectTypeNames[i];
    }
    return 0;
}

int NonDynamicData::ConstructObject(TES3File* pFile, bool bCheck, IteratedList* pLoadedList) {
    char* pcBuffer = g_kThreadSafeStringBuffer.Get();
    char* pcPathGridCell = g_kThreadSafeStringBuffer.GetSecondary();
    BaseObject* pObject;
    int iTag = pFile->GetFirstSubrecord();
    switch (iTag) {
    case 0x33534554 /* TES3 */:
        return 1;
    case 0x52464552 /* REFR */: {
        if (m_pPlayerSaveGame) delete m_pPlayerSaveGame;
        m_pPlayerSaveGame = new Reference;
        if (pFile->GetNextSubrecord() == 0x524D5246 /* FRMR */) {
            unsigned int uiFormID;
            pFile->ReadChunkData(&uiFormID, 4);
        }
        Cell::LoadReference(m_pPlayerSaveGame, pFile, false, false, 0);
        return 1;
    }
    case 0x4C4C4543 /* CELL */: {
        if (!pFile->m_i21C) {
            unsigned int uiNext = pFile->m_uiFileOffsetNextForm;
            pFile->m_i21C = uiNext;
        }
        unsigned int uiOffset = pFile->m_uiFileOffsetNextForm;
        Cell* pCell = 0;
        bool bDeleted = false;
        CellRecordData kData;
        memset(&kData, 0, sizeof(kData));
        char szName[64];
        bool bDone = false;
        do {
            switch (pFile->GetNextSubrecord()) {
            case 0x454D414E /* NAME */:
                pFile->ReadChunkData(szName, 64);
                break;
            case 0x454C4544 /* DELE */:
                bDeleted = true;
                break;
            case 0x41544144 /* DATA */:
                if (pFile->m_kCurrentChunkHeader.m_uiSize == 12) {
                    pFile->ReadChunkData(&kData, 12);
                } else if (pFile->m_kCurrentChunkHeader.m_uiSize == 24) {
                    OldCellRecordData kOld;
                    pFile->ReadChunkData(&kOld, 24);
                    kData.m_uiFlags = kOld.m_uiFlags;
                    kData.m_iGridX = kOld.m_iGridX;
                    kData.m_iGridY = kOld.m_iGridY;
                }
                if (kData.m_uiFlags > 0xFF) {
                    kData.m_uiFlags |= 1;
                    ReportWarning("File '%s' contains corrupt data for cell '%s'.", pFile->m_szFileName, szName);
                } else if (!(kData.m_uiFlags & 1) || (kData.m_uiFlags & 0x80)) {
                    kData.m_uiFlags |= 2;
                }
                bDone = true;
                break;
            }
        } while (!bDone && pFile->HasNextSubrecord());
        pFile->HasNextSubrecord();
        if (!bCheck) {
            if (kData.m_uiFlags & 1) {
                pCell = GetCellByName(szName);
                if (pCell && !pCell->IsInterior()) {
                    ReportWarning("Interior Cell '%s' trying to become Exterior Cell (%d, %d)!", szName, pCell->GetExteriorGridX(), pCell->GetExteriorGridY());
                    if (m_bIsSavingOrLoading) return 0;
                }
            } else {
                pCell = GetCellByGrid(kData.m_iGridX, kData.m_iGridY);
                if (pCell && pCell->IsInterior()) {
                    ReportWarning("Exterior Cell (%d, %d) trying to become Interior Cell '%s'!\n", kData.m_iGridX, kData.m_iGridY, pCell->GetObjectID());
                    if (m_bIsSavingOrLoading) return 0;
                }
            }
        }
        bool bNewInSave = false;
        if (!pCell) {
            if (m_bIsSavingOrLoading) {
                if (kData.m_uiFlags & 1) {
                    ReportWarning("Could not find Interior Cell '%s' during SaveGame load.", szName);
                    return 0;
                }
                bNewInSave = true;
            }
            pCell = new Cell;
            StlList::Node* pNode = new StlList::Node;
            pNode->m_pData = pCell;
            m_pCells->AddNodeTail(pNode);
        }
        bool bFlag10 = pCell->GetFlag10();
        if (!m_bIsSavingOrLoading || bNewInSave) {
            pCell->Cell::SetName(szName);
            if (bDeleted) pCell->SetDeleted(true);
            if (!pCell->BehavesAsExterior() && (kData.m_uiFlags & 1) && (kData.m_uiFlags & 0x80)) pCell->SetWaterLevel(0.0f);
            pCell->SetCellFlags(kData.m_uiFlags);
            pCell->SetGridX(kData.m_iGridX);
            pCell->SetGridY(kData.m_iGridY);
            if (!m_bIsSavingOrLoading) {
                CellSourceMod* pMod = new CellSourceMod;
                pMod->m_uiFileOffset = uiOffset;
                pMod->m_pFile = pFile;
                pMod->m_iUnknown08 = -1;
                pCell->m_kAllSourceMods.AddTail(pMod);
            }
        } else {
            if (!pCell->BehavesAsExterior() && (kData.m_uiFlags & 1) && (kData.m_uiFlags & 0x80)) pCell->SetWaterLevel(0.0f);
            pCell->SetCellFlags(kData.m_uiFlags);
        }
        pCell->SetFlag10(bFlag10);
        LoadRecord(pCell, pFile);
        if (m_bIsSavingOrLoading) pCell->SetObjectModified(true);
        pCell->SetFlag01(true);
        s_pLoadingCell = pCell;
        return 1;
    }
    case 0x444E414C /* LAND */: {
        int aiGrid[2];
        aiGrid[0] = 0;
        aiGrid[1] = 0;
        bool bLooking = true;
        do {
            if (pFile->GetNextSubrecord() == 0x56544E49 /* INTV */) {
                pFile->ReadChunkData(aiGrid, 8);
                bLooking = false;
            }
        } while (pFile->HasNextSubrecord() && bLooking);
        Cell* pCell = 0;
        if (s_pLoadingCell && s_pLoadingCell->GetExteriorGridX() == aiGrid[0] && s_pLoadingCell->GetExteriorGridY() == aiGrid[1]) pCell = s_pLoadingCell;
        if (!pCell) pCell = GetCellByGrid(aiGrid[0], aiGrid[1]);
        if (pCell) {
            Landscape* pLand = new Landscape;
            if (pLand) {
                pLand->m_iGridX = aiGrid[0];
                pLand->m_iGridY = aiGrid[1];
                LoadRecord(pLand, pFile);
                if (!(pLand->m_uiDataFlags & 7)) {
                    delete pLand;
                    return 1;
                }
                pCell->SetLandscape(pLand);
            }
        }
        return 1;
    }
    case 0x5845544C /* LTEX */: {
        LandTexture* pTexture = new LandTexture;
        LoadRecord(pTexture, pFile);
        LandTexture* pExisting = FindLandTexture(this, pTexture->GetObjectID());
        if (pExisting) {
            if (pTexture->GetDeleted()) pExisting->SetDeleted(true);
            int iIndex = pExisting->m_iUnknown138;
            pExisting->CopyFrom(pTexture, 0);
            pExisting->m_iUnknown138 = iIndex;
            if (!pFile->GetFlag20()) pExisting->SetSourceMod(pFile);
            if (pFile->GetFlag08()) pExisting->SetObjectModified(true);
            if (pTexture) delete pTexture;
        } else {
            pTexture->m_iUnknown138 = m_pLandTextures->m_uiCount;
            m_pLandTextures->AddTail(pTexture);
        }
        return 1;
    }
    case 0x44524750 /* PGRD */: {
        PathGridRecordData kData;
        *pcPathGridCell = 0;
        unsigned int uiOffset = pFile->m_uiFileOffsetNextForm;
        memset(&kData, 0, sizeof(kData));
        bool bNamed = false;
        do {
            switch (pFile->GetNextSubrecord()) {
            case 0x41544144 /* DATA */: {
                unsigned int uiSize = pFile->m_kCurrentChunkHeader.m_uiSize;
                if (uiSize == 0x2C) {
                    OldPathGridRecordData kOld;
                    pFile->ReadChunkData(&kOld, 0x2C);
                    kData.m_iGridX = kOld.m_iGridX;
                    kData.m_iGridY = kOld.m_iGridY;
                    kData.m_usNodeCount = kOld.m_usNodeCount;
                    kData.m_sGranularity = kOld.m_sGranularity;
                    strcpy(pcPathGridCell, kOld.m_szCellName);
                } else {
                    pFile->ReadChunkData(&kData, 12);
                }
                break;
            }
            case 0x454D414E /* NAME */:
                pFile->ReadChunkData(pcPathGridCell, 0x200);
                if (!strlen(pcPathGridCell)) {
                    ReportWarning("Invalid PathGrid data.");
                    return 0;
                }
                bNamed = true;
                break;
            }
        } while (!bNamed && pFile->HasNextSubrecord());
        Cell* pCell = 0;
        if (s_pLoadingCell) {
            if (!s_pLoadingCell->IsInterior() && s_pLoadingCell->GetExteriorGridX() == kData.m_iGridX && s_pLoadingCell->GetExteriorGridY() == kData.m_iGridY) pCell = s_pLoadingCell;
            else if (!_stricmp(s_pLoadingCell->GetObjectID(), pcPathGridCell) && !kData.m_iGridX && !kData.m_iGridY) pCell = s_pLoadingCell;
        }
        if (!pCell) {
            pCell = GetCellByName(pcPathGridCell);
            if (!pCell || !pCell->IsInterior()) pCell = GetCellByGrid(kData.m_iGridX, kData.m_iGridY);
        }
        if (pCell) {
            g_pcAnimGroupListName = "PathGrid - ConstructObject";
            PathGrid* pGrid = new PathGrid;
            if (pGrid) {
                pGrid->m_pCell = pCell;
                pGrid->SetSourceMod(pFile);
                pGrid->m_uiFileOffset = uiOffset;
                pGrid->m_usNodeCount = kData.m_usNodeCount;
                pGrid->m_sGranularity = kData.m_sGranularity;
                pCell->SetPathGrid(pGrid);
            }
            return 1;
        }
        ReportWarning("Could not locate cell '%s' ( %i, %i ) for PathGrid load.", pcPathGridCell, kData.m_iGridX, kData.m_iGridY);
        return 0;
    }
    case 0x45434152 /* RACE */: {
        Race* pRace = new Race;
        LoadRecord(pRace, pFile);
        if (bCheck) {
            m_pRaces->AddTail(pRace);
            return 1;
        }
        Race* pExisting = FindRace(pRace->m_szID);
        if (pExisting) {
            pExisting->CopyFrom(pRace);
            if (pRace->GetDeleted()) pExisting->SetDeleted(true);
            if (pFile->GetFlag08()) pExisting->SetObjectModified(true);
            if (!pFile->GetFlag20()) pExisting->SetSourceMod(pFile);
            if (pRace) delete pRace;
        } else {
            m_pRaces->AddTail(pRace);
        }
        return 1;
    }
    case 0x4E474552 /* REGN */: {
        if (m_bIsSavingOrLoading) {
            Region kRegion;
            LoadRecord(&kRegion, pFile);
            Region* pExisting = GetRegionById(kRegion.m_szID);
            if (!pExisting) {
                ReportWarning("Unable to find region '%s'.", kRegion.m_szID);
            } else {
                pExisting->CopyFrom(&kRegion);
                pExisting->SetObjectModified(true);
                if (pLoadedList && !pLoadedList->FindData(pExisting)) pLoadedList->AddTail(pExisting);
            }
            return 1;
        }
        Region* pRegion = new Region;
        LoadRecord(pRegion, pFile);
        if (bCheck) {
            m_pRegions->AddTail(pRegion);
            return 1;
        }
        Region* pExisting = GetRegionById(pRegion->GetObjectID());
        if (pExisting) {
            pExisting->CopyFrom(pRegion);
            if (pRegion->GetDeleted()) pExisting->SetDeleted(true);
            if (pFile->GetFlag08()) pExisting->SetObjectModified(true);
            if (!pFile->GetFlag20()) pExisting->SetSourceMod(pFile);
            if (pRegion) delete pRegion;
        } else {
            m_pRegions->AddTail(pRegion);
        }
        return 1;
    }
    case 0x4E475342 /* BSGN */: {
        Birthsign* pBirthsign = new Birthsign;
        LoadRecord(pBirthsign, pFile);
        if (bCheck) {
            m_pBirthsigns->AddTail(pBirthsign);
            return 1;
        }
        Birthsign* pExisting = FindBirthsign(pBirthsign->GetObjectID());
        if (pExisting) {
            pExisting->CopyFrom(pBirthsign);
            if (pBirthsign->GetDeleted()) pExisting->SetDeleted(true);
            if (pFile->GetFlag08()) pExisting->SetObjectModified(true);
            if (!pFile->GetFlag20()) pExisting->SetSourceMod(pFile);
            if (pBirthsign) delete pBirthsign;
        } else {
            m_pBirthsigns->AddTail(pBirthsign);
        }
        return 1;
    }
    case 0x52435353 /* SSCR */: {
        StartScript* pScript = new StartScript;
        LoadRecord(pScript, pFile);
        if (bCheck) {
            m_pStartScripts->AddTail(pScript);
            return 1;
        }
        StartScript* pExisting = FindStartScript(this, pScript->GetObjectID());
        if (pExisting) {
            pExisting->CopyFrom(pScript);
            if (pScript->GetDeleted()) pExisting->SetDeleted(true);
            if (pFile->GetFlag08()) pExisting->SetObjectModified(true);
            if (!pFile->GetFlag20()) pExisting->SetSourceMod(pFile);
            if (pScript) delete pScript;
        } else {
            m_pStartScripts->AddTail(pScript);
        }
        return 1;
    }
    case 0x4C455053 /* SPEL */: {
        Spell* pSpell = new Spell;
        LoadRecord(pSpell, pFile);
        if (bCheck) {
            m_pSpells->PushBack((Reference*)pSpell);
            m_pAllObjectsById->Add(pSpell->GetObjectID(), pSpell);
        } else {
            Spell* pExisting = (Spell*)m_pAllObjectsById->Find(pSpell->GetObjectID());
            if (pExisting) {
                pExisting->Copy(pSpell, 0);
                if (pSpell->GetDeleted()) pExisting->SetDeleted(true);
                if (pFile->GetFlag08()) pExisting->SetObjectModified(true);
                if (!pFile->GetFlag20()) pExisting->SetSourceMod(pFile);
                if (pSpell) delete pSpell;
                pSpell = pExisting;
            } else {
                m_pSpells->PushBack((Reference*)pSpell);
                m_pAllObjectsById->Add(pSpell->GetObjectID(), pSpell);
            }
        }
        if (pLoadedList && !pLoadedList->FindData(pSpell)) pLoadedList->AddTail(pSpell);
        return 1;
    }
    case 0x53414C43 /* CLAS */: {
        Class* pClass = new Class;
        LoadRecord(pClass, pFile);
        if (bCheck) {
            m_pClasses->AddTail(pClass);
            return 1;
        }
        Class* pExisting = FindClass(pClass->m_szID);
        if (pExisting) {
            pExisting->Copy(pClass);
            if (pClass->GetDeleted()) pExisting->SetDeleted(true);
            if (pFile->GetFlag08()) pExisting->SetObjectModified(true);
            if (!pFile->GetFlag20()) pExisting->SetSourceMod(pFile);
            if (pClass) delete pClass;
        } else {
            m_pClasses->AddTail(pClass);
        }
        return 1;
    }
    case 0x54504353 /* SCPT */: {
        if (m_bIsSavingOrLoading) {
            ScriptRecordHeader kHeader;
            bool bLooking = true;
            do {
                switch (pFile->GetNextSubrecord()) {
                case 0x44484341 /* ACHD */:
                case 0x44484353 /* SCHD */:
                    pFile->ReadChunkData(&kHeader, sizeof(kHeader));
                    bLooking = false;
                    break;
                }
            } while (pFile->HasNextSubrecord() && bLooking);
            Script* pScript = FindScriptByName(kHeader.m_szName);
            if (!pScript) {
                ReportWarning("Could not locate global script '%s'.", kHeader.m_szName);
                return 0;
            }
            pScript->LoadObjectSpecific(pFile);
        } else {
            Script* pScript = new Script;
            LoadRecord(pScript, pFile);
            if (!bCheck) {
                Script* pExisting = FindScriptByName(pScript->GetObjectID());
                if (pExisting) {
                    if (pExisting->GetFromMaster()) pScript->SetFlag01(true);
                    m_pScripts->RemoveData(pExisting);
                    delete pExisting;
                }
            }
            m_pScripts->AddTail(pScript);
        }
        return 1;
    }
    case 0x54434146 /* FACT */: {
        Faction* pNew = new Faction;
        Faction* pFaction = pNew;
        LoadRecord(pNew, pFile);
        if (bCheck) {
            m_pFactions->AddTail(pNew);
        } else {
            Faction* pExisting = FindFaction(pNew->m_acObjectID);
            if (pExisting) {
                pExisting->CopyFrom(pNew);
                if (pNew->GetDeleted()) pExisting->SetDeleted(true);
                if (pFile->GetFlag08()) pExisting->SetObjectModified(true);
                if (!pFile->GetFlag20()) pExisting->SetSourceMod(pFile);
                if (pNew) delete pNew;
                pFaction = pExisting;
            } else {
                m_pFactions->AddTail(pNew);
            }
        }
        if (m_bIsSavingOrLoading) pFaction->SetObjectModified(true);
        if (pLoadedList && !pLoadedList->FindData(pFaction)) pLoadedList->AddTail(pFaction);
        return 1;
    }
    case 0x4E554F53 /* SOUN */: {
        Sound* pSound = new Sound;
        LoadRecord(pSound, pFile);
        if (!bCheck) {
            Sound* pExisting = FindSound(pSound->m_szID);
            if (pExisting) {
                pExisting->Copy(pSound);
                if (pSound->GetDeleted()) pExisting->SetDeleted(true);
                if (pFile->GetFlag08()) pExisting->SetObjectModified(true);
                if (!pFile->GetFlag20()) pExisting->SetSourceMod(pFile);
                if (pSound) delete pSound;
                pSound = 0;
            }
        }
        if (pSound) {
            m_kSoundsCriticalSection.Enter("na");
            m_pSounds->AddTail(pSound);
            m_kSoundsCriticalSection.Leave();
        }
        return 1;
    }
    case 0x47444E53 /* SNDG */: {
        SoundGenerator* pGenerator = new SoundGenerator;
        LoadRecord(pGenerator, pFile);
        if (!pGenerator->m_pSound) ReportWarning("SoundGen '%s' has no TES3Sound!", pGenerator->m_szID);
        if (!bCheck) {
            SoundGenerator* pExisting = FindSoundGenerator(this, pGenerator->m_szID);
            if (pExisting) {
                pExisting->Copy(pGenerator);
                if (pGenerator->GetFromMaster()) pExisting->SetFlag01(true);
                if (pGenerator->GetDeleted()) pExisting->SetDeleted(true);
                if (pFile->GetFlag08()) pExisting->SetObjectModified(true);
                if (!pFile->GetFlag20()) pExisting->SetSourceMod(pFile);
                if (pGenerator) delete pGenerator;
                pGenerator = 0;
            }
        }
        if (pGenerator) m_pSoundGenerators->AddTail(pGenerator);
        return 1;
    }
    case 0x424F4C47 /* GLOB */: {
        GlobalVariable* pGlobal = new GlobalVariable;
        LoadRecord(pGlobal, pFile);
        if (bCheck) {
            m_pGlobals->AddTail(pGlobal);
        } else {
            GlobalVariable* pExisting = FindGlobalVariable(pGlobal->GetObjectID());
            if (pExisting) {
                pExisting->CopyFrom(pGlobal);
                pExisting->SetDeleted(pGlobal->GetDeleted());
                pExisting->SetObjectModified(pGlobal->GetModified());
                if (pGlobal->GetFromMaster()) pExisting->SetFlag01(true);
                if (!pFile->GetFlag20()) pExisting->SetSourceMod(pFile);
                if (pGlobal) delete pGlobal;
            } else {
                m_pGlobals->AddTail(pGlobal);
            }
        }
        return 1;
    }
    case 0x4C414944 /* DIAL */: {
        if (m_bIsSavingOrLoading) {
            bool bNamed = false;
            do {
                if (pFile->GetNextSubrecord() == 0x454D414E /* NAME */) {
                    pFile->ReadChunkData(pcBuffer, 0);
                    bNamed = true;
                }
            } while (pFile->HasNextSubrecord() && !bNamed);
            Dialogue* pDialogue = FindDialogue(pcBuffer);
            if (!pDialogue) {
                s_pLoadingDialogue = 0;
                ReportWarning("Could not locate dialogue '%s'.", pcBuffer);
                return 0;
            }
            pDialogue->LoadObjectSpecific(pFile);
            pDialogue->LoadInfoIDs();
            pDialogue->SetObjectModified(true);
            s_pLoadingDialogue = pDialogue;
            return 1;
        }
        Dialogue* pDialogue = new Dialogue(DIALOGUE_TOPIC);
        s_pLoadingDialogue = pDialogue;
        LoadRecord(pDialogue, pFile);
        int iType = (signed char)s_pLoadingDialogue->m_ucType;
        if (bCheck && (iType == DIALOGUE_TOPIC || iType == DIALOGUE_JOURNAL)) {
            AddDialogue(s_pLoadingDialogue);
        } else {
            Dialogue* pExisting = FindDialogue(s_pLoadingDialogue->GetTopicName());
            if (pExisting) {
                pExisting->Copy(s_pLoadingDialogue);
                if (s_pLoadingDialogue->GetFromMaster()) pExisting->SetFlag01(true);
                if (!pFile->GetFlag20()) pExisting->SetSourceMod(pFile);
                if (s_pLoadingDialogue) delete s_pLoadingDialogue;
                s_pLoadingDialogue = pExisting;
                if (pFile->GetFlag08()) s_pLoadingDialogue->SetObjectModified(true);
            } else {
                AddDialogue(s_pLoadingDialogue);
            }
        }
        return 1;
    }
    case 0x4F464E49 /* INFO */: {
        if (s_pLoadingDialogue) {
            if (m_bIsSavingOrLoading) {
                bool bNamed = false;
                int iIndex = -1;
                do {
                    switch (pFile->GetNextSubrecord()) {
                    case 0x4D414E49 /* INAM */:
                        pFile->ReadChunkData(pcBuffer, 0);
                        bNamed = true;
                        if (pFile->GetFlag10()) {
                            ReportWarning("Found Info ID in a SaveGame that should not contain one.");
                            return 0;
                        }
                        break;
                    case 0x4D414E58 /* XNAM */:
                        pFile->ReadChunkData(&iIndex, 4);
                        if (!pFile->GetFlag10()) {
                            ReportWarning("Found Info Index in a SaveGame that should not contain one.");
                            return 0;
                        }
                        break;
                    }
                } while (!bNamed && iIndex == -1 && pFile->HasNextSubrecord());
                DialogueInfo* pInfo = 0;
                if (bNamed) {
                    pInfo = s_pLoadingDialogue->FindInfo(pcBuffer);
                } else if (iIndex != -1) {
                    IteratedList::Node* pNode = s_pLoadingDialogue->m_kInfos.GetAt(iIndex);
                    if (pNode) pInfo = (DialogueInfo*)pNode->m_pData;
                }
                if (!pInfo) {
                    if (bNamed) {
                        ReportWarning("Could not locate Info '%s' for Dialogue '%s'.", pcBuffer, s_pLoadingDialogue->GetTopicName());
                        return 0;
                    }
                    if (iIndex != -1) {
                        ReportWarning("Could not locate Info index %i for Dialogue '%s'.", iIndex, s_pLoadingDialogue->GetTopicName());
                        return 0;
                    }
                    ReportWarning("Could not locate unknown Info for Dialogue '%s'.", s_pLoadingDialogue->GetTopicName());
                    return 0;
                }
                pInfo->LoadObjectSpecific(pFile);
                pInfo->SetObjectModified(true);
                return 1;
            }
            DialogueInfo* pInfo = new DialogueInfo;
            pInfo->m_ucType = s_pLoadingDialogue->m_ucType;
            LoadRecord(pInfo, pFile);
            pInfo->m_ucType = s_pLoadingDialogue->m_ucType;
            if (bCheck) {
                s_pLoadingDialogue->AddInfo(pInfo, true);
            } else {
                DialogueInfo* pExisting = s_pLoadingDialogue->FindInfo(pInfo->m_pLoadLinkNode ? pInfo->m_pLoadLinkNode->m_pcName : 0);
                if (pExisting) {
                    if (strcmp(pInfo->m_pLoadLinkNode ? pInfo->m_pLoadLinkNode->m_pcPrevious : 0,
                               pExisting->m_pLoadLinkNode ? pExisting->m_pLoadLinkNode->m_pcPrevious : 0)) {
                        IteratedList::Node* pPrevious = 0;
                        if (*(pInfo->m_pLoadLinkNode ? pInfo->m_pLoadLinkNode->m_pcPrevious : 0)) {
                            pPrevious = s_pLoadingDialogue->FindInfoNode(pInfo->m_pLoadLinkNode ? pInfo->m_pLoadLinkNode->m_pcPrevious : 0);
                        }
                        if (!pPrevious || !pPrevious->m_pNext || pPrevious->m_pNext->m_pData != pExisting) {
                            s_pLoadingDialogue->m_kInfos.RemoveData(pExisting);
                            if (pPrevious) {
                                void* pPreviousInfo = pPrevious->m_pData;
                                s_pLoadingDialogue->m_kInfos.InsertAt(pExisting, s_pLoadingDialogue->m_kInfos.IndexOf(pPreviousInfo) + 1);
                            } else {
                                s_pLoadingDialogue->m_kInfos.InsertAt(pExisting, 0);
                            }
                        }
                    }
                    pExisting->Merge(pInfo, true);
                    if (pInfo) delete pInfo;
                    if (!pFile->GetFlag20()) pExisting->SetSourceMod(pFile);
                    if (pFile->GetFlag08()) pExisting->SetObjectModified(true);
                } else {
                    s_pLoadingDialogue->AddInfo(pInfo, false);
                }
            }
        }
        return 1;
    }
    case 0x53455551 /* QUES */: {
        if (!g_pWorldController->m_pJournalController) g_pWorldController->m_pJournalController = new QuestList;
        if (pFile->GetNextSubrecord() == 0x454D414E /* NAME */) {
            pFile->ReadChunkData(pcBuffer, 0);
            BaseObject* pQuest = g_pWorldController->m_pJournalController->FindQuest(pcBuffer);
            pFile->HasNextSubrecord();
            if (pQuest) pQuest->LoadObjectSpecific(pFile);
        }
        return 1;
    }
    case 0x4C494B53 /* SKIL */: {
        int iSkill;
        if (pFile->GetNextSubrecord() == 0x58444E49 /* INDX */) {
            pFile->ReadChunkData(&iSkill, 0);
            if (iSkill < SKILL_COUNT) {
                if (!pFile->GetFlag01()) {
                    Skill kSkill;
                    LoadRecord(&kSkill, pFile);
                    m_akSkills[iSkill].Copy(&kSkill);
                    if (!pFile->GetFlag20()) m_akSkills[iSkill].SetSourceMod(pFile);
                    m_akSkills[iSkill].SetDeleted(kSkill.GetDeleted());
                    if (pFile->GetFlag08()) m_akSkills[iSkill].SetObjectModified(true);
                    return 1;
                }
                m_akSkills[iSkill].Clear();
                m_akSkills[iSkill].SetDeleted(false);
                LoadRecord(&m_akSkills[iSkill], pFile);
                m_akSkills[iSkill].m_iSkill = iSkill;
            }
        }
        return 1;
    }
    case 0x454D4147 /* GAME */: {
        do {
            switch (pFile->GetNextSubrecord()) {
            case 0x54444D47 /* GMDT */: {
                SaveGameData kData;
                memset(&kData, 0, sizeof(kData));
                pFile->ReadChunkData(&kData, sizeof(kData));
                g_pWorldController->m_pStartingCell = GetCellByName(kData.m_szCellName);
                if (g_pWorldController->m_pStartingCell && !g_pWorldController->m_pStartingCell->IsInterior()) {
                    g_pWorldController->m_pStartingCell = GetCellByGrid(kData.m_iGridX, kData.m_iGridY);
                }
                if (kData.m_iCurrentWeather != -1) g_pWorldController->m_pWeatherController->SwitchWeather(kData.m_iCurrentWeather, 1.0f);
                if (kData.m_iNextWeather != -1) g_pWorldController->m_pWeatherController->SwitchWeather(kData.m_iNextWeather, kData.m_cTransition * 0.01f);
                if ((kData.m_iNextWeather != -1 || kData.m_iCurrentWeather != -1) && g_pWorldController->m_pStartingCell) {
                    g_pWorldController->m_pWeatherController->m_pLastActiveRegion = g_pWorldController->m_pStartingCell->GetRegion();
                }
                float fHours = kData.m_fHoursRemaining;
                g_pWorldController->m_pWeatherController->m_fHoursRemaining = fHours;
                g_pWorldController->m_pWeatherController->m_iDaysRemaining = kData.m_iDaysRemaining;
                GlobalVariable* pGameHour = FindGlobalVariable("GameHour");
                WeatherController* pWeather = g_pWorldController->m_pWeatherController;
                if (!pWeather->m_iDaysRemaining && pGameHour && pGameHour->m_fValue - kData.m_fHoursRemaining > (double)pWeather->m_fHoursBetweenWeatherChanges) {
                    pWeather->m_iDaysRemaining = 1;
                }
                g_pWorldController->m_pWeatherController->m_bUnknown010 = true;
                if (kData.m_bSecundaRed) {
                    g_pWorldController->m_pWeatherController->GetMoonSecunda()->TurnRed();
                } else {
                    g_pWorldController->m_pWeatherController->GetMoonSecunda()->TurnWhite();
                }
                break;
            }
            }
        } while (pFile->HasNextSubrecord());
        return 1;
    }
    case 0x4A4F5250 /* PROJ */:
        g_pWorldController->m_pMobManager->m_pProjectileManager->LoadProjectiles(pFile);
        return 1;
    case 0x4D4C5053 /* SPLM */:
        g_pWorldController->m_pMagicInstanceController->Load(pFile);
        return 1;
    case 0x4D584656 /* VFXM */:
        g_pWorldController->m_pVFXManager->Load(pFile);
        return 1;
    case 0x52554F4A /* JOUR */:
        g_pWorldController->m_pJournalHTML->Load(pFile);
        return 1;
    case 0x54534C4B /* KLST */:
        g_pWorldController->m_pPlayerKills->Load(pFile);
        return 1;
    case 0x54444350 /* PCDT */: {
        MobileObject* pMobile = m_pPlayerSaveGame->GetAttachedMobileObject();
        if (pMobile) ((MobilePlayer*)pMobile)->LoadPlayerData(pFile);
        return 1;
    }
    case 0x54534D47 /* GMST */: {
        if (pFile->GetNextSubrecord() == 0x454D414E /* NAME */) {
            pcBuffer[pFile->m_kCurrentChunkHeader.m_uiSize] = 0;
            pFile->ReadChunkData(pcBuffer, 0);
            int i;
            for (i = 0; i < 1521; i++) {
                if (!_stricmp(g_akGameSettingInfo[i].m_pcName, pcBuffer)) break;
            }
            if (i != 1521) LoadRecord(m_ppGameSettings[i], pFile);
        }
        return 1;
    }
    case 0x4E4C5453 /* STLN */: {
        IteratedList* pStolenList = 0;
        char* pcID = g_kThreadSafeStringBuffer.Get();
        for (unsigned int uiSubrecord = pFile->GetNextSubrecord(); uiSubrecord; uiSubrecord = pFile->GetNextSubrecord()) {
            switch (uiSubrecord) {
            case 0x454D414E /* NAME */: {
                pFile->ReadChunkData(pcID, 32);
                BaseObject* pStolen = m_pAllObjectsById->Find(pcID);
                if (!pStolen) {
                    ReportWarning("Unable to find StolenObject '%s'.", pcID);
                    return 0;
                }
                pStolenList = pStolen->GetStolenList();
                if (!pStolenList) {
                    ReportWarning("Error loading StolenObject.");
                    return 0;
                }
                break;
            }
            case 0x4D414E46 /* FNAM */: {
                if (!pStolenList) {
                    ReportWarning("Error loading StolenObject.");
                    return 0;
                }
                pFile->ReadChunkData(pcID, 32);
                Faction* pFaction = FindFaction(pcID);
                if (pFaction) {
                    pStolenList->AddUnique(pFaction);
                } else {
                    ReportWarning("Unable to find stolen object owner faction '%s'.", pcID);
                }
                break;
            }
            case 0x4D414E4F /* ONAM */: {
                if (!pStolenList) {
                    ReportWarning("Error loading StolenObject.");
                    return 0;
                }
                pFile->ReadChunkData(pcID, 32);
                BaseObject* pOwner = m_pAllObjectsById->Find(pcID);
                if (pOwner) {
                    pStolenList->AddUnique(pOwner);
                } else {
                    ReportWarning("Unable to find stolen object owner '%s'.", pcID);
                }
                break;
            }
            }
            if (!pFile->HasNextSubrecord()) return 1;
        }
        return 1;
    }
    case 0x50414D43 /* CMAP */: {
        unsigned int uiOffset = pFile->m_uiFileOffsetNextForm;
        Cell* pFound = 0;
        bool bHeaderRead = false;
        if (!g_pMapLoadCellNode) {
            g_pMapLoadCellNode = m_pCells->GetHead();
            s_pLoadingCell = (Cell*)g_pMapLoadCellNode->m_pData;
        }
        CellMapHeader kHeader;
        memset(&kHeader, 0, sizeof(kHeader));
        unsigned int uiSubrecord = pFile->GetNextSubrecord();
        while (uiSubrecord) {
            switch (uiSubrecord) {
            case 0x52444548 /* HEDR */:
                if (!bHeaderRead) {
                    pFile->ReadChunkData(&kHeader, sizeof(kHeader));
                    if (s_pLoadingCell) {
                        if (kHeader.m_bInterior) {
                            if (!_stricmp(s_pLoadingCell->GetObjectID(), kHeader.m_szCellName)) pFound = s_pLoadingCell;
                        } else if (s_pLoadingCell->GetExteriorGridX() == kHeader.m_iGridX && s_pLoadingCell->GetExteriorGridY() == kHeader.m_iGridY) {
                            pFound = s_pLoadingCell;
                        }
                    }
                    if (!pFound) {
                        DebugTrace("Slow search for cell in Map Load...");
                        if (kHeader.m_bInterior) {
                            pFound = GetCellByName(kHeader.m_szCellName);
                        } else {
                            pFound = GetCellByGrid(kHeader.m_iGridX, kHeader.m_iGridY);
                        }
                        g_pMapLoadCellNode = m_pCells->FindNode(pFound);
                    }
                    if (g_pMapLoadCellNode) {
                        g_pMapLoadCellNode = g_pMapLoadCellNode->m_pNext;
                        s_pLoadingCell = g_pMapLoadCellNode ? (Cell*)g_pMapLoadCellNode->m_pData : 0;
                    }
                    if (!pFound) return 1;
                    bHeaderRead = true;
                }
                break;
            case 0x41544144 /* DATA */:
                if (pFound && uiOffset) {
                    pFound->SetLastModifyingFile(pFile, uiOffset);
                    return 1;
                }
                break;
            }
            if (!pFile->HasNextSubrecord()) return 1;
            uiSubrecord = pFile->GetNextSubrecord();
        }
        return 1;
    }
    case 0x50414D46 /* FMAP */:
        LoadMapImage(pFile, 0);
        return 1;
    case 0x50414D58 /* XMAP */:
        return 1;
    case 0x4645474D /* MGEF */: {
        int iEffect;
        if (pFile->GetNextSubrecord() == 0x58444E49 /* INDX */) {
            pFile->ReadChunkData(&iEffect, 0);
            if (iEffect < 143) {
                if (!pFile->GetFlag01()) {
                    MagicEffect kEffect;
                    LoadRecord(&kEffect, pFile);
                    m_akMagicEffects[iEffect].CopyFromLoading(&kEffect);
                    if (!pFile->GetFlag20()) m_akMagicEffects[iEffect].SetSourceMod(pFile);
                    m_akMagicEffects[iEffect].SetDeleted(kEffect.GetDeleted());
                    if (pFile->GetFlag08()) m_akMagicEffects[iEffect].SetObjectModified(true);
                    return 1;
                }
                m_akMagicEffects[iEffect].ClearData();
                m_akMagicEffects[iEffect].SetDeleted(false);
                LoadRecord(&m_akMagicEffects[iEffect], pFile);
                m_akMagicEffects[iEffect].m_iID = iEffect;
            }
        }
        return 1;
    }
    case 0x48434E45 /* ENCH */: pObject = new Enchantment; break;
    case 0x48434C41 /* ALCH */: pObject = new Alchemy; break;
    case 0x5F43504E /* NPC_ */: pObject = new NPC; break;
    case 0x41455243 /* CREA */: pObject = new Creature; break;
    case 0x49544341 /* ACTI */: pObject = new Activator; break;
    case 0x41505041 /* APPA */: pObject = new Apparatus; break;
    case 0x4F4D5241 /* ARMO */: pObject = new Armor; break;
    case 0x59444F42 /* BODY */: pObject = new BodyPart; break;
    case 0x4B4F4F42 /* BOOK */: pObject = new Book; break;
    case 0x544F4C43 /* CLOT */: pObject = new Clothing; break;
    case 0x544E4F43 /* CONT */: pObject = new Container; break;
    case 0x524F4F44 /* DOOR */: pObject = new Door; break;
    case 0x52474E49 /* INGR */: pObject = new Ingredient; break;
    case 0x4847494C /* LIGH */: pObject = new Light; break;
    case 0x4B434F4C /* LOCK */: pObject = new Lockpick; break;
    case 0x4356454C /* LEVC */: pObject = new LeveledCreature; break;
    case 0x4956454C /* LEVI */: pObject = new LeveledItem; break;
    case 0x4353494D /* MISC */: pObject = new Misc; break;
    case 0x424F5250 /* PROB */: pObject = new Probe; break;
    case 0x41504552 /* REPA */: pObject = new RepairTool; break;
    case 0x54415453 /* STAT */: pObject = new Static; break;
    case 0x50414557 /* WEAP */: pObject = new Weapon; break;
    case 0x4343504E /* NPCC */: pObject = new NPCInstance; break;
    case 0x43455243 /* CREC */: pObject = new CreatureInstance; break;
    case 0x43544E43 /* CNTC */: pObject = new ContainerInstance; break;
    default: {
        bool bSuppress = g_bSuppressWarningDialog;
        g_bSuppressWarningDialog = true;
        if (!iTag) {
            ReportWarning("NO_FORM trying to load in ConstructObject.");
        } else {
            pcBuffer[0] = (char)iTag;
            pcBuffer[1] = (char)(iTag >> 8);
            pcBuffer[2] = (char)(iTag >> 16);
            pcBuffer[3] = (char)((unsigned int)iTag >> 24);
            pcBuffer[4] = 0;
            ReportWarning("Unknown %s_ID in ConstructObject.", pcBuffer);
        }
        g_bSuppressWarningDialog = bSuppress;
        return 0;
    }
    }

    if (LoadRecord(pObject, pFile)) {
        BaseObject* pAdded;
        if (!bCheck || IsBuiltInObject(pObject)) {
            BaseObject* pExisting = m_pAllObjectsById->Find(pObject->GetObjectID());
            if (pExisting) {
                // AMMO and WEAP records share their IDs' namespace.
                int iExistingType = pExisting->m_kObjectType.Get();
                int iNewType = pObject->m_kObjectType.Get();
                if (iExistingType == 0x4F4D4D41 /* AMMO */) iExistingType = 0x50414557 /* WEAP */;
                if (iNewType == 0x4F4D4D41 /* AMMO */) iNewType = 0x50414557 /* WEAP */;
                if (iExistingType != iNewType) {
                    if (IsSourcelessObject(pExisting)) {
                        if (pObject) delete pObject;
                        goto done;
                    }
                    const char* pcNewType = GetObjectTypeName(pObject);
                    const char* pcOldType = GetObjectTypeName(pExisting);
                    const char* pcOldFile = pExisting->GetSourceMod()->m_szFileName;
                    ReportError("Matching IDs: %s\r\n\n%s: type %s\r\n%s: type %s\r\n", pObject->GetObjectID(),
                                pcOldFile, pcOldType, pObject->GetSourceMod()->m_szFileName, pcNewType);
                } else {
                    if (pObject->GetDeleted()) {
                        pExisting->SetDeleted(true);
                        if (iTag == 0x5845544C /* LTEX */) {
                            ((LandTexture*)pObject)->m_iUnknown138 = ((LandTexture*)pExisting)->m_iUnknown138;
                            pExisting->Copy(pObject, 0);
                            if (!pFile->GetFlag20()) pExisting->SetSourceMod(pFile);
                        }
                    } else {
                        pExisting->SetDeleted(false);
                        if (iTag == 0x5845544C /* LTEX */) ((LandTexture*)pObject)->m_iUnknown138 = ((LandTexture*)pExisting)->m_iUnknown138;
                        pExisting->Copy(pObject, 0);
                        if (pObject->GetFromMaster()) pExisting->SetFlag01(true);
                        if (!IsSourcelessObject(pExisting)) pExisting->SetFlag400(pObject->GetPersistent());
                        if (!pFile->GetFlag20()) pExisting->SetSourceMod(pFile);
                    }
                    if (pObject) delete pObject;
                    if (pFile->GetFlag08()) pExisting->SetObjectModified(true);
                    if (pLoadedList && !pLoadedList->FindData(pExisting)) pLoadedList->AddTail(pExisting);
                    goto done;
                }
            }
        }
        m_pAllObjectsById->Add(pObject->GetObjectID(), pObject);
        pAdded = (BaseObject*)m_pObjects->PushBack((Reference*)pObject);
        if (iTag == 0x4847494C /* LIGH */) m_pLights->AddTail(pAdded);
        if (pLoadedList && !pLoadedList->FindData(pAdded)) pLoadedList->AddTail(pAdded);
done:
        return 1;
    }
    if (pObject) delete pObject;
    return 0;
}

bool NonDynamicData::IsSourcelessObject(BaseObject* pObject) {
    if (pObject == g_pDoorMarker) return true;
    if (pObject == g_pPrisonMarker) return true;
    if (pObject == g_pTempleMarker) return true;
    if (pObject == g_pDivineMarker) return true;
    if (pObject == g_pNorthMarker) return true;
    if (pObject == g_pTravelMarker) return true;
    if (pObject == g_pVFXDefaultCast) return true;
    if (pObject == g_pVFXDefaultBolt) return true;
    if (pObject == g_pVFXDefaultHit) return true;
    if (pObject == g_pVFXDefaultArea) return true;
    if (pObject == (BaseObject*)g_pLootBag) return true;
    int i;
    for (i = 0; i < 5; i++) {
        if (pObject == g_akGoldData[i].m_pObject) return true;
    }
    for (i = 0; i < 6; i++) {
        if (pObject == g_akSoulGemData[i].m_pObject) return true;
    }
    return false;
}

// The world map is 512 pixels wide with nine pixels to a cell; cell 0, 0
// starts at its centre.
Cell* NonDynamicData::GetCellAtMapPixel(int iX, int iY) {
    float fX = (iX - 256.0f) * (1.0f / 9.0f);
    float fY = (256.0f - iY) * (1.0f / 9.0f);
    int iGridX = (int)(fX < 0.0f ? fX - 1.0f : fX);
    int iGridY = (int)(fY > 0.0f ? fY + 1.0f : fY);
    Cell* pCell = GetCellByGrid(iGridX, iGridY);
    if (pCell && pCell->m_uiCellFlags & 0x20) return pCell;
    return 0;
}

static inline const char* GetBaseBeastAnimationFile(int iIndex) {
    switch (iIndex) {
    case 0: return "base_animKnA.nif";
    case 1: return "base_animKnA.1st.nif";
    case 2: return "argonian_swimKnA.nif";
    }
    return 0;
}

void NonDynamicData::ClearBaseSkeleton(NiNode* pSkeleton) {
    if (!pSkeleton) return;
    for (int iSex = 0; iSex < 2; iSex++) {
        for (int iFirstPerson = 0; iFirstPerson < 2; iFirstPerson++) {
            if (m_aspBaseSkeletons[iSex * 2 + iFirstPerson] == pSkeleton) {
                DebugTrace("Clearing 3D for baseanim '%s'.", GetBaseAnimationFile(iSex, iFirstPerson));
                m_pMeshData->ReleaseMesh(m_aspBaseSkeletons[iSex * 2 + iFirstPerson]);
                m_aspBaseSkeletons[iSex * 2 + iFirstPerson] = 0;
                return;
            }
        }
    }
    for (int i = 0; i < 3; i++) {
        if (m_aspBaseBeastSkeletons[i] == pSkeleton) {
            DebugTrace("Clearing 3D for baseanim '%s'.", GetBaseBeastAnimationFile(i));
            m_pMeshData->ReleaseMesh(m_aspBaseBeastSkeletons[i]);
            m_aspBaseBeastSkeletons[i] = 0;
        }
    }
}

void NonDynamicData::ClearBaseAnimation(KeyframeDefinition* pAnimation) {
    if (!pAnimation) return;
    for (int iSex = 0; iSex < 2; iSex++) {
        for (int iFirstPerson = 0; iFirstPerson < 2; iFirstPerson++) {
            if (m_apBaseAnimations[iSex * 2 + iFirstPerson] == pAnimation) {
                DebugTrace("Clearing Anim Sequence for baseanim '%s'.", GetBaseAnimationFile(iSex, iFirstPerson));
                m_pMeshData->ReleaseKeyframes(m_apBaseAnimations[iSex * 2 + iFirstPerson]);
                m_apBaseAnimations[iSex * 2 + iFirstPerson] = 0;
                memset(m_apBaseAnimationGroups[iSex * 2 + iFirstPerson], 0, sizeof(m_apBaseAnimationGroups[0]));
                return;
            }
        }
    }
    for (int i = 0; i < 3; i++) {
        if (m_apBaseBeastAnimations[i] == pAnimation) {
            DebugTrace("Clearing Anim Sequence for baseanim '%s'.", GetBaseBeastAnimationFile(i));
            m_pMeshData->ReleaseKeyframes(m_apBaseBeastAnimations[i]);
            m_apBaseBeastAnimations[i] = 0;
            memset(m_apBaseBeastAnimationGroups[i], 0, sizeof(m_apBaseBeastAnimationGroups[0]));
        }
    }
}
