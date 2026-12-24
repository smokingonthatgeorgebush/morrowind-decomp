// Cell::LoadReference reads one reference of a cell: from a plugin its object,
// place and item data, from a save game also everything an actor or a changed
// reference carries. MWSE name; the record layouts are named here.
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <list>
#include <ni/NiTMap.h>
#include <game/action_data_loader.h>
#include <game/actor.h>
#include <game/actor_animation_controller.h>
#include <game/ai_config.h>
#include <game/cell.h>
#include <game/cell_moved_references.h>
#include <game/container.h>
#include <game/creature.h>
#include <game/data_handler.h>
#include <game/debug.h>
#include <game/faction.h>
#include <game/item_data.h>
#include <game/iterated_list.h>
#include <game/magic.h>
#include <game/mob_manager.h>
#include <game/mobile.h>
#include <game/npc.h>
#include <game/object.h>
#include <game/reference.h>
#include <game/script.h>
#include <game/string_buffer.h>
#include <game/tes3_file.h>
#include <game/util.h>
#include <game/vector3.h>
#include <game/world_controller.h>

typedef std::list<NiPoint3> PointList;
typedef NiTMapBase<BaseObject*, double> PowerMap;   // a power and the game time it was last used

// Set while a cell keeps the references it loads in its temporary list.
extern bool g_bLoadIntoTemporaryRefs;                                    // 0x007ce054: working name

unsigned char RemapIndex(unsigned char ucIndex);                         // 0x004927d0
void AppendPoints(int iCount, const NiPoint3* pPoints, PointList* pList);   // 0x00576b60: working name

// The subrecords as they are in the file. Working names.
struct SavedPlace {                    // DATA, DODT, STPR
    NiPoint3 m_kPosition;
    NiPoint3 m_kOrientation;
};

struct SavedPlaceOld {                 // DATA of any size but 24
    int m_iUnknown00;
    float m_afOrientation[3];
    float m_afPosition[3];
};

struct SavedActorData {                // ACDT
    char m_acData[0x108];
};

struct SavedActivatePackage {          // AI_A
    char m_szTarget[32];
    unsigned char m_ucReset;
};

#pragma pack(push, 1)
struct SavedFollowPackage {            // AI_E and AI_F
    NiPoint3 m_kDestination;
    unsigned short m_usDuration;       // in hours, or in hundredths if above 24
    char m_szTarget[32];
    unsigned char m_ucReset;
    unsigned char m_ucPad;
};

struct SavedWanderPackage {            // AI_W
    short m_sDistance;
    unsigned short m_usDuration;       // as above
    unsigned char m_ucTimeOfDay;
    unsigned char m_aucIdles[8];
    unsigned char m_ucReset;
};
#pragma pack(pop)

struct SavedTravelPackage {            // AI_T
    NiPoint3 m_kDestination;
    unsigned char m_ucReset;
};

struct SavedCreatureSkills {           // CRED: current and base value of each
    int m_aiSkillGroups[3 * 2];
};

struct SavedSkills {                   // CHRD
    int m_aiSkills[27 * 2];
};

struct SavedCharacter {                // CHRD with what the NPC thinks of the player
    int m_iDisposition;
    int m_iReputation;
    SavedSkills m_kSkills;
};

struct SavedPower {                    // APUD
    char m_szPower[32];
    double m_dTimeUsed;
};

struct SavedAnimationState {           // ANIS
    unsigned char m_ucAnimGroup;
    char m_pad01[3];
    float m_fTiming;
};

struct LocalCounts {                   // SLCS
    unsigned int m_uiShorts;
    unsigned int m_uiLongs;
    unsigned int m_uiFloats;
};

struct LocalCountsOld {
    unsigned int m_uiShorts;
    unsigned int m_uiLongs;
    unsigned int m_uiFloats;
    unsigned int m_uiUnused;
};

static inline void TraceObjectChange(unsigned int uiSourceID, PhysicalObject* pOld, BaseObject* pNew,
    unsigned int uiTargetID) {
    DebugTrace("Reference %i (%i) changing from %s to %s.", uiSourceID, uiTargetID, pOld->GetObjectID(),
        pNew->GetObjectID());
}

static inline void AddLoadedReference(Cell* pCell, Reference* pReference) {
    if (g_bLoadIntoTemporaryRefs) {
        pCell->m_kTemporaryRefs.PushBack(pReference);
    } else if (pReference && pReference->m_pBaseObject) {
        switch (pReference->m_pBaseObject->m_kObjectType.Get()) {
        case 'AERC':
        case 'CERC':
        case 'CCPN':
        case '_CPN':
            pCell->m_kActors.PushBack(pReference);
            break;
        default:
            pCell->m_kPersistentRefs.PushBack(pReference);
            break;
        }
    }
}

static inline bool LoadActionData(TES3File* pFile, ActionData* pData) {
    ActionDataLoader kLoader;
    return kLoader.Load(pFile, pData);
}

static inline bool ReadLocalCounts(TES3File* pFile, LocalCounts& kCounts) {
    if (pFile->m_kCurrentChunkHeader.m_uiSize == sizeof(LocalCounts)) {
        pFile->ReadChunkData(&kCounts, 0);
        return true;
    }
    if (pFile->m_kCurrentChunkHeader.m_uiSize == sizeof(LocalCountsOld)) {
        LocalCountsOld kOld;
        pFile->ReadChunkData(&kOld, 0);
        kCounts.m_uiShorts = kOld.m_uiShorts;
        kCounts.m_uiLongs = kOld.m_uiLongs;
        kCounts.m_uiFloats = kOld.m_uiFloats;
        return true;
    }
    ReportWarning("Invalid local count data found on reference.");
    return false;
}

static inline int GetGridX(Cell* pCell) { return pCell->m_iGridX; }
static inline int GetGridY(Cell* pCell) { return pCell->m_iGridY; }

// Gives the reference's actor instance its package; nothing if it has none.
#define SET_AI_PACKAGE(pPackage) \
    { \
        PhysicalObject* pBase = pPlacement->m_pBaseObject; \
        if (pBase && pBase->IsActorInstance()) ((Actor*)pBase)->SetAIPackage((int)pPackage, pReference); \
    }

// The part escort and follow packages share. CNDT may add the cell's name.
#define READ_FOLLOW_PACKAGE(iPackageType) \
    { \
        if (!pReference->GetAttachedMobileObject()) break; \
        AIFollowConfig* pFollow = new AIFollowConfig; \
        pConfig = pFollow; \
        SavedFollowPackage kSaved; \
        memset(&kSaved, 0, sizeof(kSaved)); \
        pFile->ReadChunkData(&kSaved, 0); \
        pFollow->m_iType = iPackageType; \
        pFollow->m_kDestination = kSaved.m_kDestination; \
        if (kSaved.m_usDuration > 24) kSaved.m_usDuration = kSaved.m_usDuration / 100; \
        pFollow->m_ucDuration = ClampInt(kSaved.m_usDuration, 0, 24); \
        pFollow->m_ucReset = kSaved.m_ucReset; \
        pFollow->m_pcTargetID = (char*)malloc(32); \
        strcpy(pFollow->m_pcTargetID, kSaved.m_szTarget); \
        pFollow->m_pcCellName = 0; \
        SET_AI_PACKAGE(pConfig) \
        break; \
    }

// Reads the ID of an object an actor (pMobile) refers to and, if the object
// (pFound) exists, runs xAction.
#define READ_ACTOR_OBJECT(pcWarning, xAction) \
    { \
        MobileActor* pMobile = (MobileActor*)pReference->GetAttachedMobileObject(); \
        if (!pMobile) break; \
        pFile->ReadChunkData(pcBuffer, 260); \
        if (!strlen(pcBuffer)) break; \
        BaseObject* pFound = g_pDataHandler->GetNonDynamicData()->ResolveObject(pcBuffer); \
        if (pFound) xAction; \
        else ReportWarning(pcWarning, pcBuffer, pPlacement->m_pBaseObject->GetObjectID()); \
        break; \
    }

// Reads pReference's subrecords up to DATA (or DELE), which ends it. With
// bMustBeInMaster its object has to be one of a master file; bAddToCell puts it
// in pCell's lists. A reference whose object is missing is deleted, the rest of
// its record skipped and false returned.
bool __cdecl Cell::LoadReference(Reference* pReference, TES3File* pFile, bool bMustBeInMaster, bool bAddToCell,
    Cell* pCell) {
    ReferencePlacement* pPlacement = pReference->GetPlacement();
    TravelDestination* pDestination = 0;
    LockData* pLock = 0;
    int iDeleted;
    PhysicalObject* pOldBase = pPlacement->m_pBaseObject;
    int iPoints = 0;
    pReference->GetAttachedMobileObject();
    AIPackageConfig* pConfig = 0;
    char* pcBuffer = g_kThreadSafeStringBuffer.Get();
    char* pcSecond = g_kThreadSafeStringBuffer.GetSecondary();
    pReference->SetSharedStrings(false);
    bool bMissing = false;
    bool bLoaded = false;
    bool bHaveTag = false;
    int iTag = 0;
    while (bHaveTag || pFile->HasNextSubrecord()) {
        if (!bHaveTag) iTag = pFile->GetNextSubrecord();
        bHaveTag = false;
        if (bMissing && iTag != 'ATAD' && iTag != 'ELED') {
            if (iTag == 'RCVL') {
                Reference* pLeveled = new Reference;
                Reference kReference;
                kReference.SetDeleted(true);
                int iNextTag;
                if (!LoadLeveledReference(&kReference, pLeveled, pFile, bMustBeInMaster, true, pCell, &iNextTag) &&
                    iNextTag != 'ATAD' && iNextTag != 'ELED') {
                    iTag = iNextTag;
                    bHaveTag = true;
                }
                kReference.SetLeveledBaseReference(0, true);
            }
            continue;
        }
        switch (iTag) {
        case 'EMAN': {   // the object
            bLoaded = true;
            pFile->ReadChunkData(pcBuffer, 32);
            char szName[32];
            strcpy(szName, pFile->FindAlias(pcBuffer));
            ObjectMapContainer* pMap = g_pDataHandler->GetNonDynamicData()->m_pAllObjectsById;
            BaseObject* pObject = pMap->Find(szName);
            if (pObject && !pObject->IsBoundObject()) {
                ReportWarning("Trying to load in reference for non-BoundObject '%s'.", pObject->GetObjectID());
            }
            if (pPlacement->m_pBaseObject && pObject && pPlacement->m_pBaseObject != pObject
                && !(pPlacement->m_pBaseObject->IsActorInstance() &&
                    ((Actor*)pPlacement->m_pBaseObject)->GetBaseActor() == pObject)
                && !(pObject->IsActorInstance() && ((Actor*)pObject)->GetBaseActor() == pPlacement->m_pBaseObject)) {
                TraceObjectChange(pReference->m_uiSourceID, pPlacement->m_pBaseObject, pObject, pReference->m_uiTargetID);
            }
            pPlacement->m_pBaseObject = (PhysicalObject*)pObject;
            if (pObject) {
                switch (pObject->m_kObjectType.Get()) {
                case 'TNOC':
                    if (pOldBase) {
                        if (pReference->m_spSceneNode) {
                            PhysicalObject* pNew = pPlacement->m_pBaseObject;
                            pPlacement->m_pBaseObject = pOldBase;
                            ResetReferenceToContainer((Actor*)pNew, pReference);
                            pPlacement->m_pBaseObject = pNew;
                        }
                        if (pOldBase->IsActorInstance()) pOldBase->m_pReferenceToThis = 0;
                    }
                case 'AERC':
                case '_CPN':
                    if (pPlacement->m_pBaseObject->IsActorInstance()) {
                        Reference* pOther = (Reference*)pPlacement->m_pBaseObject->m_pReferenceToThis;
                        if (pOther && pOther != pReference) {
                            DebugTrace("Duplicate reference found for clone '%s'.",
                                pPlacement->m_pBaseObject->GetObjectID());
                            pPlacement->m_pBaseObject = 0;
                        } else {
                            pPlacement->m_pBaseObject->m_pReferenceToThis = pReference;
                        }
                    }
                    break;
                }
            }
            if (pPlacement->m_pBaseObject && bAddToCell && pCell) {
                AddLoadedReference(pCell, pReference);
            }
            if (!_stricmp(szName, "PlayerSaveGame")) {
                g_pDataHandler->GetNonDynamicData()->m_pPlayerSaveGame = pReference;
                break;
            }
            if (bMustBeInMaster && (!pPlacement->m_pBaseObject || !pPlacement->m_pBaseObject->GetPersistent())) {
                ReportWarning("Object reference \"%s\"\r\nmissing in master file.\r\n\r\nCurrent file \"%s\"\r\nCell \"%s\"\r\n",
                    szName, pFile->m_szFileName, pCell->GetObjectID());
            }
            if (!pPlacement->m_pBaseObject) {
                CellMovedReference* pMoved = FindMovedReferenceInline(pCell, pReference);
                if (pMoved) {
                    RemoveMovedReferenceInline(pCell, pMoved);
                    delete pMoved;
                }
                delete pReference;
                ReportWarning("Missing object \"%s\" for reference during cell \"%s\" load.\r\n", szName,
                    pCell->GetObjectID());
                bMissing = true;
                bLoaded = false;
            } else if (!pCell->GetDeleted()) {
                pPlacement->m_pBaseObject->VirtualSlot128();
            }
            break;
        }
        case 'ATAD': {   // the place; the last subrecord
            if (bMissing) goto done;
            pReference->SetDeleted(false);
            SavedPlace kPlace;
            if (pFile->m_kCurrentChunkHeader.m_uiSize == 24) {
                pFile->ReadChunkData(&kPlace, 0);
            } else {
                SavedPlaceOld kOld;
                pFile->ReadChunkData(&kOld, 0);
                kPlace.m_kPosition = NiPoint3(kOld.m_afPosition[0], kOld.m_afPosition[1], kOld.m_afPosition[2]);
                kPlace.m_kOrientation = NiPoint3(kOld.m_afOrientation[0], kOld.m_afOrientation[1], kOld.m_afOrientation[2]);
            }
            pPlacement->m_kPosition = kPlace.m_kPosition;
            pPlacement->m_kOrientation = kPlace.m_kOrientation;
            if (pPlacement->m_pBaseObject->IsActorInstance()) pPlacement->m_pBaseObject->m_pReferenceToThis = pReference;
            goto done;
        }
        case 'ELED':   // deleted; also the last
            if (bMissing) goto done;
            {
                pFile->ReadChunkData(&iDeleted, 0);
                if (pReference->GetAttachedTravelDestination()) pReference->DeleteAttachedTravelDestination();
                pReference->SetDeleted(true);
                pReference->VirtualSlot12C();
                if (pPlacement->m_pBaseObject) pPlacement->m_pBaseObject->VirtualSlot12C();
                goto done;
            }
        case 'RCVL': {   // spawned by a leveled list
            bool b;
            pFile->ReadChunkData(&b, 0);
            bool bNew = false;
            Reference* pLeveled = pReference->GetLeveledBaseReference();
            if (!pLeveled) {
                pLeveled = new Reference;
                bNew = true;
            } else if (pLeveled->m_spSceneNode) {
                pLeveled->ResetVisualNode(false);
            }
            pLeveled->SetObjectModified(true);
            int iNextTag;
            if (!LoadLeveledReference(pReference, pLeveled, pFile, bMustBeInMaster, bNew, pCell, &iNextTag)) {
                pReference->SetLeveledBaseReference(0, true);
                if (iNextTag != 'ATAD' && iNextTag != 'ELED') {
                    iTag = iNextTag;
                    bHaveTag = true;
                }
                ReportWarning("Error encountered loading reference for Leveled Creature '%s'.",
                    pPlacement->m_pBaseObject->GetObjectID());
            }
            break;
        }
        case 'TDCA': {   // the state of an actor
            bool bInvalid = true;
            SavedActorData kActor;
            if (pFile->m_kCurrentChunkHeader.m_uiSize <= sizeof(SavedActorData)) {
                memset(&kActor, 0, sizeof(kActor));
                pFile->ReadChunkData(&kActor, sizeof(kActor));
                bInvalid = false;
            }
            MobileObject* pOld = pReference->GetAttachedMobileObject();
            if (pOld) {
                delete pOld;
                pReference->SetMobile(0);
            }
            MobileObject* pNew;
            if (pReference == g_pDataHandler->GetNonDynamicData()->m_pPlayerSaveGame) pNew = new MobilePlayer;
            else pNew = g_pWorldController->m_pMobManager->CreateMobile(pReference, false);
            if (pNew) {
                pNew = pReference->SetMobile(pNew);
                if (!bInvalid) ((MobileActor*)pNew)->LoadActorData(&kActor);
                else ReportWarning("Invalid ActorData for Actor '%s'.", pPlacement->m_pBaseObject->GetObjectID());
            } else {
                ReportWarning("Could not create mob for reference '%s'.", pPlacement->m_pBaseObject->GetObjectID());
            }
            break;
        }
        case 'TDAA': {   // its animation
            MobileActor* pMobile = (MobileActor*)pReference->GetAttachedMobileObject();
            if (!pMobile) break;
            ActorAnimationController* pAnim = pMobile->GetAnimationController();
            if (!pAnim) {
                pAnim = pMobile->m_cActorType == 2 ? new PlayerAnimationController : new ActorAnimationController;
                pAnim->m_pMobileActor = pMobile;
            }
            pFile->ReadChunkData(&pAnim->m_cAnimGroupUnknown, 0x2C);   // up to m_fAttachTiming
            pMobile->SetAnimationController(pAnim);
            break;
        }
        case 'TDRP': {   // its pursuit
            MobileActor* pMobile = (MobileActor*)pReference->GetAttachedMobileObject();
            if (pMobile) {
                SavedPursuit kSaved;
                pFile->ReadChunkData(&kSaved, sizeof(kSaved));
                if (pMobile->m_pPursuit) delete pMobile->m_pPursuit;
                pMobile->m_pPursuit = new PursuitData(&kSaved, pMobile);
            }
            iPoints = 0;
            break;
        }
        case 'CPWP':   // the number of path points
            pFile->ReadChunkData(&iPoints, 4);
            break;
        case 'SPWP': {   // the path points
            MobileActor* pMobile = (MobileActor*)pReference->GetAttachedMobileObject();
            if (pMobile) {
                char* pcPoints = g_kThreadSafeStringBuffer.GetForThread();
                pFile->ReadChunkData(pcPoints, iPoints * sizeof(NiPoint3));
                if (pMobile->m_pPursuit) {
                    AppendPoints(iPoints, (NiPoint3*)pcPoints, &pMobile->m_pPursuit->m_kPath);
                } else {
                    PointList* pList = new PointList;
                    AppendPoints(iPoints, (NiPoint3*)pcPoints, pList);
                    pMobile->SetList3A0(pList);
                }
            }
            iPoints = 0;
            break;
        }
        case 'MANZ': {   // disabled
            pReference->SetDisabled(true);
            bool b;
            pFile->ReadChunkData(&b, 1);
            break;
        }
        case 'MANT':   // a lock's trap
            if (pLock) {
                pFile->ReadChunkData(pcBuffer, 0);
                pLock->m_pTrap = (Object*)g_pDataHandler->GetNonDynamicData()->ResolveObject(pcBuffer);
                if (pLock->m_pTrap && !((Spell*)pLock->m_pTrap)->HasOnlyUnflaggedTouchEffects()) {
                    if (pCell->GetInteriorFlag()) {
                        ReportWarning("Trap spell '%s' is invalid trap.\nObject '%s' in cell '%s'.", pcBuffer,
                            pPlacement->m_pBaseObject->GetObjectID(), pCell->GetObjectID());
                    } else {
                        ReportWarning("Trap spell '%s' is invalid trap.\nObject '%s' in cell '%s' (%i, %i).", pcBuffer,
                            pPlacement->m_pBaseObject->GetObjectID(), pCell->GetObjectID(), GetGridX(pCell),
                            GetGridY(pCell));
                    }
                    pLock->m_pTrap = 0;
                }
            }
            break;
        case 'A_IA': {   // activate package
            if (!pReference->GetAttachedMobileObject()) break;
            AIActivateConfig* pActivate = new AIActivateConfig;
            SavedActivatePackage kSaved;
            memset(&kSaved, 0, sizeof(kSaved));
            pFile->ReadChunkData(&kSaved, 0);
            pActivate->m_iType = AI_CONFIG_ACTIVATE;
            pActivate->m_ucReset = kSaved.m_ucReset;
            pActivate->m_pcTargetID = (char*)malloc(32);
            strcpy(pActivate->m_pcTargetID, kSaved.m_szTarget);
            SET_AI_PACKAGE(pActivate)
            break;
        }
        case 'E_IA': READ_FOLLOW_PACKAGE(AI_CONFIG_ESCORT)
        case 'F_IA': READ_FOLLOW_PACKAGE(AI_CONFIG_FOLLOW)
        case 'T_IA': {   // travel package
            if (!pReference->GetAttachedMobileObject()) break;
            AITravelConfig* pTravel = new AITravelConfig;
            SavedTravelPackage kSaved;
            memset(&kSaved, 0, sizeof(kSaved));
            pFile->ReadChunkData(&kSaved, 0);
            pTravel->m_iType = AI_CONFIG_TRAVEL;
            pTravel->m_kDestination = kSaved.m_kDestination;
            pTravel->m_ucReset = kSaved.m_ucReset;
            SET_AI_PACKAGE(pTravel)
            break;
        }
        case 'W_IA': {   // wander package
            if (!pReference->GetAttachedMobileObject()) break;
            AIWanderConfig* pWander = new AIWanderConfig;
            SavedWanderPackage kSaved;
            memset(&kSaved, 0, sizeof(kSaved));
            pFile->ReadChunkData(&kSaved, 0);
            pWander->m_iType = AI_CONFIG_WANDER;
            pWander->m_sDistance = kSaved.m_sDistance;
            if (kSaved.m_usDuration > 24) kSaved.m_usDuration = kSaved.m_usDuration / 100;
            pWander->m_ucDuration = ClampInt(kSaved.m_usDuration, 0, 24);
            pWander->m_ucTimeOfDay = kSaved.m_ucTimeOfDay;
            pWander->m_ucReset = kSaved.m_ucReset;
            memcpy(pWander->m_aucIdles, kSaved.m_aucIdles, 8);
            SET_AI_PACKAGE(pWander)
            break;
        }
        case '9MAN':   // item data
            if (!pReference->GetAttachedItemData()) pReference->GetOrAddAttachedItemData();
            if (pReference->GetAttachedItemData()) pFile->ReadChunkData(pReference->GetAttachedItemData(), 0);
            break;
        case 'VTNI':   // condition
            if (!pReference->GetAttachedItemData()) pReference->GetOrAddAttachedItemData();
            if (pReference->GetAttachedItemData()) pFile->ReadChunkData(&pReference->GetAttachedItemData()->m_iCondition, 0);
            break;
        case 'XDNI':   // rank needed to use it
            if (pReference->GetAttachedItemData()) {
                pFile->ReadChunkData(&pReference->GetAttachedItemData()->m_pRequirement, 32);
            }
            break;
        case 'DERC':   // skills of a creature
            if (pFile->m_kCurrentChunkHeader.m_uiSize == sizeof(SavedCreatureSkills)) {
                SavedCreatureSkills kSaved;
                pFile->ReadChunkData(&kSaved, sizeof(SavedCreatureSkills));
                MobileActor* pMobile = (MobileActor*)pReference->GetAttachedMobileObject();
                if (pMobile && pMobile->m_cActorType == 0) {
                    ((MobileCreature*)pMobile)->SetSkillValues(kSaved.m_aiSkillGroups);
                }
            } else {
                ReportWarning("Invalid CreatureData for Creature '%s'.", pPlacement->m_pBaseObject->GetObjectID());
            }
            break;
        case 'DRHC':   // skills of an NPC
            {
                SavedSkills kSkills;
                if (pFile->m_kCurrentChunkHeader.m_uiSize == sizeof(SavedSkills)) {
                    pFile->ReadChunkData(&kSkills, sizeof(SavedSkills));
                    MobileActor* pMobile = (MobileActor*)pReference->GetAttachedMobileObject();
                    if (pMobile && pMobile->m_cActorType) ((MobileNPC*)pMobile)->SetSkillValues(kSkills.m_aiSkills);
                } else if (pFile->m_kCurrentChunkHeader.m_uiSize == sizeof(SavedCharacter)) {
                    SavedCharacter kSaved;
                    pFile->ReadChunkData(&kSaved, sizeof(SavedCharacter));
                    kSkills = kSaved.m_kSkills;
                    MobileActor* pMobile = (MobileActor*)pReference->GetAttachedMobileObject();
                    if (pMobile && pMobile->m_cActorType) {
                        ((MobileNPC*)pMobile)->SetSkillValues(kSkills.m_aiSkills);
                        PhysicalObject* pBase = pPlacement->m_pBaseObject;
                        if (pBase && pBase->m_kObjectType.Get() == '_CPN' && pBase->IsActorInstance()) {
                            ((NPCInstance*)pBase)->SetReputationClamped(kSaved.m_iReputation);
                            ((NPCInstance*)pBase)->SetDispositionClamped(kSaved.m_iDisposition);
                        }
                    }
                } else {
                    ReportWarning("Invalid CharacterData for Character '%s'.", pPlacement->m_pBaseObject->GetObjectID());
                }
            }
            break;
        case 'D3DN': {   // no 3D model
            bool b;
            pFile->ReadChunkData(&b, 0);
            pReference->SetFlag200(true);
            break;
        }
        case 'MANM':   // the inventory is empty
            pReference->SetEmptyInventory(true);
            break;
        case 'CSCA': {   // current action
            MobileActor* pMobile = (MobileActor*)pReference->GetAttachedMobileObject();
            if (!pMobile) break;
            if (!LoadActionData(pFile, &pMobile->m_kActionData)) {
                ReportWarning("Invalid current ActorState data for Actor '%s'.",
                    pPlacement->m_pBaseObject->GetObjectID());
            }
            break;
        }
        case 'LSCA': {   // action before the fight
            MobileActor* pMobile = (MobileActor*)pReference->GetAttachedMobileObject();
            if (!pMobile) break;
            if (!LoadActionData(pFile, &pMobile->m_kActionBeforeCombat)) {
                ReportWarning("Invalid last ActorState data for Actor '%s'.",
                    pPlacement->m_pBaseObject->GetObjectID());
            }
            break;
        }
        case 'DSLS': {   // the script's short locals
            ItemData* pData = pReference->GetAttachedItemData();
            if (!pData || !pData->m_pScript || !pData->m_pVariables || !pData->m_pVariables->m_psShortValues) break;
            ScriptHeader* pHeader = &((Script*)pData->m_pScript)->m_kHeader;
            if (pHeader) pFile->ReadChunkData(pData->m_pVariables->m_psShortValues, pHeader->m_uiShortCount * 2);
            break;
        }
        case 'DLLS': {   // long locals
            ItemData* pData = pReference->GetAttachedItemData();
            if (!pData || !pData->m_pScript || !pData->m_pVariables || !pData->m_pVariables->m_plLongValues) break;
            ScriptHeader* pHeader = &((Script*)pData->m_pScript)->m_kHeader;
            if (pHeader) pFile->ReadChunkData(pData->m_pVariables->m_plLongValues, pHeader->m_uiLongCount * 4);
            break;
        }
        case 'DFLS': {   // float locals
            ItemData* pData = pReference->GetAttachedItemData();
            if (!pData || !pData->m_pScript || !pData->m_pVariables || !pData->m_pVariables->m_pfFloatValues) break;
            ScriptHeader* pHeader = &((Script*)pData->m_pScript)->m_kHeader;
            if (pHeader) pFile->ReadChunkData(pData->m_pVariables->m_pfFloatValues, pHeader->m_uiFloatCount * 4);
            break;
        }
        case 'DULS':
            break;
        case 'SCLS': {   // how many locals
            ItemData* pData = pReference->GetAttachedItemData();
            if (!pData || !pData->m_pScript) break;
            ScriptHeader* pHeader = &((Script*)pData->m_pScript)->m_kHeader;
            if (!pHeader) break;
            LocalCounts kCounts;
            memset(&kCounts, 0, sizeof(kCounts));
            if (!ReadLocalCounts(pFile, kCounts)) break;
            if (kCounts.m_uiShorts != pHeader->m_uiShortCount || kCounts.m_uiLongs != pHeader->m_uiLongCount ||
                kCounts.m_uiFloats != pHeader->m_uiFloatCount) {
                if (kCounts.m_uiShorts > pHeader->m_uiShortCount || kCounts.m_uiLongs > pHeader->m_uiLongCount ||
                    kCounts.m_uiFloats > pHeader->m_uiFloatCount) {
                    ReportWarning("Local count for script '%s' differs from local count for saved reference data. Variables will be reinitialized.\r\n",
                        ((Script*)pData->m_pScript)->GetObjectID());
                    break;
                }
                ReportWarning("Local count for script '%s' differs from local count for saved reference data.\r\n",
                    ((Script*)pData->m_pScript)->GetObjectID());
            }
            pData->m_pVariables = ((Script*)pData->m_pScript)->FUN_004ff600();
            break;
        }
        case 'DUPA': {   // a power used
            MobileActor* pMobile = (MobileActor*)pReference->GetAttachedMobileObject();
            if (!pMobile) break;
            SavedPower kPower;
            pFile->ReadChunkData(&kPower, sizeof(kPower));
            Spell* pSpell = (Spell*)g_pDataHandler->GetNonDynamicData()->ResolveObject(kPower.m_szPower);
            if (pSpell) ((PowerMap*)pMobile->m_aPowers)->SetAt(pSpell, kPower.m_dTimeUsed);
            break;
        }
        case 'FSSC': {   // faction last stolen from
            MobileActor* pMobile = (MobileActor*)pReference->GetAttachedMobileObject();
            if (!pMobile) break;
            pFile->ReadChunkData(pcBuffer, 260);
            if (!strlen(pcBuffer)) break;
            Faction* pFaction = g_pDataHandler->GetNonDynamicData()->FindFaction(pcBuffer);
            if (pFaction) pMobile->m_kActionData.m_pStolenFromFactionOrNPC = (BaseObject*)pFaction;
            else {
                ReportWarning("Unable to find StolenFrom Faction '%s' in Load for REFR '%s'.", pcBuffer,
                    pPlacement->m_pBaseObject->GetObjectID());
            }
            break;
        }
        case 'FSSL': {   // the same before the fight
            MobileActor* pMobile = (MobileActor*)pReference->GetAttachedMobileObject();
            if (!pMobile) break;
            pFile->ReadChunkData(pcBuffer, 260);
            if (!strlen(pcBuffer)) break;
            Faction* pFaction = g_pDataHandler->GetNonDynamicData()->FindFaction(pcBuffer);
            if (pFaction) pMobile->m_kActionBeforeCombat.m_pStolenFromFactionOrNPC = (BaseObject*)pFaction;
            else {
                ReportWarning("Unable to find StolenFrom Faction '%s' in Load for REFR '%s'.", pcBuffer,
                    pPlacement->m_pBaseObject->GetObjectID());
            }
            break;
        }
        case 'GHCX': {   // charge left
            if (!pReference->GetAttachedItemData()) pReference->GetOrAddAttachedItemData();
            if (!pReference->GetAttachedItemData()) break;
            float fCharge;
            pFile->ReadChunkData(&fCharge, 0);
            pReference->GetAttachedItemData()->m_fCharge = fCharge;
            break;
        }
        case 'LCSX': {   // scale
            float fScale;
            pFile->ReadChunkData(&fScale, 0);
            pReference->SetScale(fScale, true);
            break;
        }
        case 'LOSX': {   // trapped soul
            pFile->ReadChunkData(pcBuffer, 0);
            BaseObject* pSoul = g_pDataHandler->GetNonDynamicData()->ResolveObject(pcBuffer);
            if (pSoul) {
                ItemData* pData = pReference->GetAttachedItemData();
                if (!pData) {
                    pData = pReference->GetOrAddAttachedItemData();
                    if (!pData) break;
                }
                if (!pSoul->IsActorInstance() && ((Creature*)pSoul)->m_kData.m_iSoul) {
                    pData->m_iSoul = (int)pSoul;
                } else if (pCell->GetInteriorFlag()) {
                    ReportWarning("Invalid trapped soul cleared for soul gem '%s' in cell '%s'.",
                        pPlacement->m_pBaseObject->GetObjectID(), pCell->GetObjectID());
                } else {
                    ReportWarning("Invalid trapped soul cleared for soul gem '%s' in cell '%s' (%i, %i).",
                        pPlacement->m_pBaseObject->GetObjectID(), pCell->GetObjectID(), GetGridX(pCell),
                        GetGridY(pCell));
                }
            } else {
                ReportWarning("Unable to locate soul trapped creature '%s'.", pcBuffer);
            }
            break;
        }
        case 'MANA': {   // owner
            pFile->ReadChunkData(pcBuffer, 32);
            if (!strlen(pcBuffer)) break;
            BaseObject* pOwner = g_pDataHandler->GetNonDynamicData()->ResolveObject(pcBuffer);
            if (!pOwner) {
                if (pCell) {
                    ReportWarning("Unable to locate Ownership NPC '%s' for object '%s' in Cell '%s'.", pcBuffer,
                        pPlacement->m_pBaseObject->GetObjectID(), pCell->GetObjectID());
                }
                else {
                    ReportWarning("Unable to locate Ownership NPC '%s' for object '%s' in Unknown Cell.", pcBuffer,
                        pPlacement->m_pBaseObject->GetObjectID());
                }
            } else if (pOwner->m_kObjectType.Get() == '_CPN') {
                pReference->GetOrAddAttachedItemData();
                pReference->GetAttachedItemData()->m_pOwner = pOwner;
            }
            break;
        }
        case 'MANB': {   // global variable that allows its use
            if (!pReference->GetAttachedItemData()) break;
            pFile->ReadChunkData(pcBuffer, 32);
            if (!strlen(pcBuffer)) break;
            GlobalVariable* pGlobal = g_pDataHandler->GetNonDynamicData()->FindGlobalVariable(pcBuffer);
            pReference->GetAttachedItemData()->m_pRequirement = pGlobal;
            break;
        }
        case 'MANC': {   // owning faction
            pFile->ReadChunkData(pcBuffer, 32);
            if (!strlen(pcBuffer)) break;
            pReference->GetOrAddAttachedItemData();
            pReference->GetAttachedItemData()->m_pOwner = g_pDataHandler->GetNonDynamicData()->FindFaction(pcBuffer);
            break;
        }
        case 'MAND':   // a door's destination cell
            if (pDestination) {
                unsigned int uiSize = pFile->m_kCurrentChunkHeader.m_uiSize;
                pDestination->m_pcCellName = (char*)calloc(1, uiSize + 1);
                pFile->ReadChunkData(pDestination->m_pcCellName, 0);
            }
            break;
        case 'MANK':   // a lock's key
            if (pLock) {
                pFile->ReadChunkData(pcBuffer, 0);
                pLock->m_pKey = (Object*)g_pDataHandler->GetNonDynamicData()->ResolveObject(pcBuffer);
                if (!g_pDataHandler->GetNonDynamicData()->m_bIsSavingOrLoading && pLock->m_pKey) pLock->m_iLocked |= 1;
            }
            break;
        case 'MANU':
            break;
        case 'MANW': {   // readied magic
            MobileActor* pMobile = (MobileActor*)pReference->GetAttachedMobileObject();
            if (!pMobile) break;
            pFile->ReadChunkData(pcBuffer, 0);
            BaseObject* pMagic = g_pDataHandler->GetNonDynamicData()->ResolveObject(pcBuffer);
            if (pMagic) {
                MagicSourceCombo* pCurrent = &pMobile->m_kCurrentSpell;
                memset(pCurrent, 0, sizeof(*pCurrent));
                switch (pMagic->m_kObjectType.Get()) {
                case 'LEPS': pCurrent->SetSpell((Spell*)pMagic); break;
                case 'HCNE': pCurrent->SetEnchantment((Enchantment*)pMagic); break;
                case 'HCLA': pCurrent->SetAlchemy((Alchemy*)pMagic); break;
                }
            } else {
                ReportWarning("Unable to find readied magic '%s' for Actor '%s'.", pcBuffer,
                    pPlacement->m_pBaseObject->GetObjectID());
            }
            break;
        }
        case 'MANX': {   // the item it is cast from
            MobileActor* pMobile = (MobileActor*)pReference->GetAttachedMobileObject();
            if (!pMobile) break;
            MagicSourceCombo* pCurrent = &pMobile->m_kCurrentSpell;
            if (!pCurrent->m_pGeneric) break;
            EquipmentStack* pItem = &pMobile->m_kCurrentEnchantedItem;
            pFile->ReadChunkData(pcBuffer, 0);
            BaseObject* pObject = g_pDataHandler->GetNonDynamicData()->ResolveObject(pcBuffer);
            if (pObject) {
                pItem->m_pObject = pObject;
                pItem->m_pItemData = (ItemData*)-1;
            } else {
                memset(pCurrent, 0, sizeof(*pCurrent));
                memset(pItem, 0, sizeof(*pItem));
                ReportWarning("Unable to find object '%s' for readied magic on Actor '%s'.", pcBuffer,
                    pPlacement->m_pBaseObject->GetObjectID());
            }
            break;
        }
        case 'MANY': {   // that item's data
            MobileActor* pMobile = (MobileActor*)pReference->GetAttachedMobileObject();
            if (!pMobile) break;
            if (pMobile->m_kCurrentSpell.m_pGeneric && pMobile->m_kCurrentEnchantedItem.m_pObject) {
                pFile->ReadChunkData(&pMobile->m_kCurrentEnchantedItem.m_pItemData, 4);
            }
            break;
        }
        case 'NHSC': READ_ACTOR_OBJECT("Unable to find Hit Clone '%s' in Load for REFR '%s'.",
            pMobile->m_kActionData.SetHitTarget((MobileActor*)pFound, 1))
        case 'NHSL': READ_ACTOR_OBJECT("Unable to find Hit Clone '%s' in Load for REFR '%s'.",
            pMobile->m_kActionBeforeCombat.SetHitTarget((MobileActor*)pFound, 1))
        case 'NSSC': READ_ACTOR_OBJECT("Unable to find StolenFrom NPC '%s' in Load for REFR '%s'.",
            pMobile->m_kActionData.m_pStolenFromFactionOrNPC = (BaseObject*)pFound)
        case 'NSSL': READ_ACTOR_OBJECT("Unable to find StolenFrom NPC '%s' in Load for REFR '%s'.",
            pMobile->m_kActionBeforeCombat.m_pStolenFromFactionOrNPC = (BaseObject*)pFound)
        case 'NTGF': READ_ACTOR_OBJECT("Unable to find Friendly Group Clone '%s' in Load for REFR '%s'.",
            pMobile->m_kListFriendlyActors.AddTail(pFound))
        case 'NTGT': READ_ACTOR_OBJECT("Unable to find Target Group Clone '%s' in Load for REFR '%s'.",
            pMobile->m_kListTargetActors.AddTail(pFound))
        case 'NTSC': READ_ACTOR_OBJECT("Unable to find Target Clone '%s' in Load for REFR '%s'.",
            pMobile->m_kActionData.SetTarget((MobileActor*)pFound, 1))
        case 'NTSL': READ_ACTOR_OBJECT("Unable to find Target Clone '%s' in Load for REFR '%s'.",
            pMobile->m_kActionBeforeCombat.SetTarget((MobileActor*)pFound, 1))
        case 'NTCA': {   // activation flags
            unsigned int uiFlags;
            pFile->ReadChunkData(&uiFlags, 0);
            pReference->SetActionFlags(uiFlags);
            break;
        }
        case 'RPTS': {   // where it started
            SavedPlace kStart;
            pFile->ReadChunkData(&kStart, 0);
            pReference->SetAttachedPosition(kStart.m_kPosition);
            pReference->SetAttachedOrientation(kStart.m_kOrientation);
            break;
        }
        case 'SINA': {   // animation it plays
            SavedAnimationState kState;
            pFile->ReadChunkData(&kState, sizeof(kState));
            AnimationStateAttachment* pState = pReference->GetAttachedAnimationStateAttachment();
            if (!pState) pState = pReference->AddAnimationStateAttachment();
            if (pFile->m_fVersion < 1.3f) kState.m_ucAnimGroup = RemapIndex(kState.m_ucAnimGroup);
            pState->m_cAnimGroup = kState.m_ucAnimGroup;
            pState->m_fTiming = kState.m_fTiming;
            break;
        }
        case 'TDNC': {   // the cell of an escort or follow package
            char* pcText = g_kThreadSafeStringBuffer.Get();
            pFile->ReadChunkData(pcText, 0);
            int iLength = strlen(pcText);
            if (pConfig && iLength && pConfig->m_iType >= AI_CONFIG_ESCORT && pConfig->m_iType <= AI_CONFIG_FOLLOW) {
                char* pcName = (char*)malloc(iLength + 1);
                strcpy(pcName, pcText);
                if (pConfig->m_iType == AI_CONFIG_ESCORT) ((AIFollowConfig*)pConfig)->m_pcCellName = pcName;
                else ((AIFollowConfig*)pConfig)->m_pcCellName = pcName;
            }
            break;
        }
        case 'TDOD': {   // a door's destination
            SavedPlace kPlace;
            pFile->ReadChunkData(&kPlace, 0);
            pDestination = pReference->SetTravelDestination(kPlace.m_kPosition, kPlace.m_kOrientation);
            break;
        }
        case 'VTLF':   // the lock
            pLock = pReference->GetOrAddLockData();
            pFile->ReadChunkData(pLock, 0);
            if (pLock->m_iLevel > 0) {
                pLock->m_iLocked |= 1;
            } else {
                pLock->m_iLocked &= ~1;
                pLock->m_iLevel = -pLock->m_iLevel;
            }
            if (pLock->m_iLevel == 0x7FFFFFFF) pLock->m_iLevel = 0;
            break;
        case 'IRCS':
        case 'ITCA': {   // the script
            pFile->ReadChunkData(pcBuffer, 0);
            Script* pScript = g_pDataHandler->GetNonDynamicData()->FindScriptByName(pcBuffer);
            if (pPlacement->m_pBaseObject) {
                bool bShared = pPlacement->m_pBaseObject->GetSharedStrings();
                if (pPlacement->m_pBaseObject->IsActorInstance() && ((Actor*)pPlacement->m_pBaseObject)->GetBaseActor()) {
                    bShared = ((Actor*)pPlacement->m_pBaseObject)->GetBaseActor()->GetSharedStrings();
                }
                if (bShared) {
                    if (pScript != pPlacement->m_pBaseObject->GetScript()) break;
                } else {
                    if (!pPlacement->m_pBaseObject->GetScript()) break;
                    if (_stricmp(pcBuffer, (char*)pPlacement->m_pBaseObject->GetScript())) break;
                }
                {
                    ItemData* pData = pReference->GetAttachedItemData();
                    if (!pData) pData = pReference->GetOrAddAttachedItemData();
                    pData->m_pScript = pScript;
                    if (!pScript) ReportWarning("Could not locate script '%s' for reference.", pcBuffer);
                }
            }
            break;
        }
        default:
            sprintf(pcBuffer, "LoadReference abnormally terminated.\n\n");
            if (pPlacement && pPlacement->m_pBaseObject) {
                sprintf(pcSecond, "Reference '%s' in Load for cell '%s'.", pPlacement->m_pBaseObject->GetObjectID(),
                    pCell->GetObjectID());
            }
            else sprintf(pcSecond, "Unknown Reference in Load for cell '%s'.", pCell->GetObjectID());
            strcat(pcBuffer, pcSecond);
            ReportWarning(pcBuffer);
            goto done;
        }
        if (iTag == 'ATAD') break;
    }
done:
    return bLoaded;
}
