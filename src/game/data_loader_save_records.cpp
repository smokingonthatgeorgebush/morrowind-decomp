// TES3::NonDynamicData: loading the records of a save game over those of the
// plugins, and setting up what they changed.
#include <stdlib.h>
#include <game/actor.h>
#include <game/actor_animation_controller.h>
#include <game/cell.h>
#include <game/creature.h>   // its declarations keep the compiler's load order
#include <game/data_loader.h>
#include <game/debug.h>
#include <game/dialogue.h>
#include <game/fader.h>
#include <game/faction.h>
#include <game/iterated_list.h>
#include <game/loading_bar.h>
#include <game/magic_instance.h>
#include <game/mob_manager.h>
#include <game/mobile.h>
#include <game/ni_matrix.h>
#include <game/node_transform.h>
#include <game/object_type.h>
#include <game/program_flow.h>
#include <game/projectile_manager.h>
#include <game/quest.h>
#include <game/record_type.h>
#include <game/reference.h>
#include <game/region.h>
#include <game/static.h>
#include <game/stl_list.h>
#include <game/tes3_file.h>
#include <game/ui.h>
#include <game/vector3.h>
#include <game/world_controller.h>
#include <ni/NiNode.h>
#include <game/action_data_copy.h>   // its declarations keep the compiler's load order

enum SaveGameSetting {
    GMST_sLoadingMessage4 = 0x256,
    GMST_sLoadingErrorsMsg = 0x25D
};

void UI_SetLoadingText(const char* pcText);   // 0x005deef0

const int QUICK_KEY_COUNT = 11;     // the first is not used

// The steps on the loading bar besides the records.
const int EXTRA_LOADING_STEPS = 20;

// Counts records as loaded, and returns the percentage that is done.
static inline int CountRecords(int iCount) {
    g_pDataHandler->IncrementLoadedRecords(iCount);
    return (int)(g_pDataHandler->GetTotalLoadedRecordsFraction() * 100.0f);
}

static inline void SetFieldOfView(WorldControllerRenderCamera::CameraData* pCamera, float fDegrees) {
    pCamera->m_fFOVDegrees = fDegrees;
    pCamera->UpdateFrustum();
}

static inline Cell* GetCellAt(NonDynamicData* pData, int iGridX, int iGridY) {
    StlList::Node* pNode = pData->FindExteriorCellNode(iGridX, iGridY);
    if (pNode) {
        Cell* pCell = (Cell*)pNode->m_pData;
        if (pCell) return pCell;
    }
    return 0;
}

static inline Cell* GetFirstCell(NonDynamicData* pData) {
    pData->m_pCells->GetCount();
    StlList::Node* pNode = pData->m_pCells->GetHead();
    if (!pNode) return 0;
    return (Cell*)pNode->m_pData;
}

// Whether the cell is the one that the player starts in, or next to it.
static inline bool IsCellNearStart(Cell* pCell) {
    if (pCell && g_pWorldController->m_pStartingCell) {
        if (g_pWorldController->m_pStartingCell->IsInterior()) return pCell == g_pWorldController->m_pStartingCell;
        int iStartX = g_pWorldController->m_pStartingCell->GetExteriorGridX();
        int iStartY = g_pWorldController->m_pStartingCell->GetExteriorGridY();
        int iX = pCell->GetExteriorGridX();
        int iY = pCell->GetExteriorGridY();
        if (abs(iStartX - iX) > 1) return false;
        return abs(iStartY - iY) <= 1;
    }
    return false;
}

// The byte at +0x5BF of the player's mobile: the game was saved in third person.
static inline bool WasInThirdPerson(MobilePlayer* pPlayer) {
    return pPlayer->m_pad5BF != 0;
}

void DataLoader::LoadSaveGameRecords(bool bUnused) {   // 0x004c54c0
    if (!m_pSaveGameDuringLoadSave) return;
    int iPercent;
    IteratedList kLoaded;
    IteratedList kOwners;      // of an inventory
    delete g_pWorldController->m_pJournalController;
    g_pWorldController->m_pJournalController = 0;
    g_pDataHandler->SetTotalRecords(0, true);
    UI_ShowLoadingMenu("Loading...", 100.0f);
    unsigned int uiCount = m_pSaveGameDuringLoadSave->m_uiCountRecords;
    g_pDataHandler->SetTotalRecords(uiCount, true);
    LogProgramFlow("Loading...Loading Objects from file...");
    if (!LoadRecords(m_pSaveGameDuringLoadSave, false, &kLoaded)) {
        ReportWarning((const char*)g_pWorldController->GetGameSettingValue(GMST_sLoadingErrorsMsg), m_pSaveGameDuringLoadSave->m_szFileName);
    }
    FreeAllLoadLinks();

    int iTotal = EXTRA_LOADING_STEPS;
    IteratedList::Node* p;
    for (p = kLoaded.GetFirst(); p; p = kLoaded.GetNext()) {
        BaseObject* pObject = (BaseObject*)p->m_pData;
        switch (pObject->m_kObjectType.Get()) {
        case OBJECT_TYPE_CREATURE:
        case OBJECT_TYPE_CONTAINER:
        case OBJECT_TYPE_NPC:
            kOwners.AddTail(pObject);
            iTotal++;
            break;
        }
    }
    for (StlList::Node* pNode = m_pCells->GetHead(); pNode; pNode = pNode->m_pNext) {
        Cell* pCell = (Cell*)pNode->m_pData;
        if (pCell->GetCellModified()) {
            kLoaded.AddTail(pCell);
            iTotal += pCell->GetReferenceCount();
        }
    }
    iTotal += kLoaded.GetCount();
    g_pDataHandler->SetTotalRecords(0, true);
    UI_ShowLoadingMenu("Loading...", 100.0f);
    g_pDataHandler->SetTotalRecords(iTotal, true);
    UI_SetLoadingText((const char*)g_pWorldController->GetGameSettingValue(GMST_sLoadingMessage4));
    MoveLoadingBar(0.0f);

    LogProgramFlow("Loading...Initializing Loaded Objects...");
    for (p = kLoaded.GetFirst(); p; p = kLoaded.GetNext()) {
        BaseObject* pObject = (BaseObject*)p->m_pData;
        int iType = pObject->m_kObjectType.Get();
        if (iType == OBJECT_TYPE_CELL) break;
        switch (iType) {
        default:
            m_pInitiallyLoadedObjects->RemoveData(pObject);
            pObject->ResolveInternalIDs(this);
            kLoaded.RemoveNode(p);
            iPercent = CountRecords(1);
            MoveLoadingBar(iPercent);
            break;
        case OBJECT_TYPE_FACTION:
            ((Faction*)pObject)->ResolveReactions(this);
            kLoaded.RemoveNode(p);
            iPercent = CountRecords(1);
            MoveLoadingBar(iPercent);
            break;
        case OBJECT_TYPE_REGION:
            ((Region*)pObject)->ResolveSleepCreature(this);
            kLoaded.RemoveNode(p);
            break;
        }
    }
    for (p = kOwners.GetFirst(); p; p = kOwners.GetNext()) {
        Actor* pOwner = (Actor*)p->m_pData;
        switch (pOwner->m_kObjectType.Get()) {
        case OBJECT_TYPE_CONTAINER:
            pOwner->m_kInventory.ResolveItems(this, pOwner);
            break;
        case OBJECT_TYPE_CREATURE:
        case OBJECT_TYPE_NPC:
            pOwner->m_kInventory.ResolveItems(this, pOwner);
            if (pOwner->m_kEquipment.GetCount()) pOwner->ResolveEquipment(this);
            break;
        }
        iPercent = CountRecords(1);
        MoveLoadingBar(iPercent);
    }

    if (!g_pWorldController->m_pStartingCell) {
        m_pPlayerSaveGame->m_kPosition = NiPoint3::ZERO;
        Reference* pMarker = FindNearestMarker(g_pDivineMarker, &m_pPlayerSaveGame->m_kPosition, 0, -1);
        if (pMarker) {
            g_pWorldController->m_pStartingCell = pMarker->GetCell();
            m_pPlayerSaveGame->m_kPosition = pMarker->m_kPosition;
        } else {
            NonDynamicData* pData = g_pDataHandler->m_pNonDynamicData;
            g_pWorldController->m_pStartingCell = GetCellAt(pData,
                (int)m_pPlayerSaveGame->m_kPosition.x >> 13, (int)m_pPlayerSaveGame->m_kPosition.y >> 13);
        }
        if (!g_pWorldController->m_pStartingCell) {
            g_pWorldController->m_pStartingCell = GetFirstCell(g_pDataHandler->m_pNonDynamicData);
            if (!g_pWorldController->m_pStartingCell) {
                ReportError("No starting cell found!");
                return;
            }
            if (g_pWorldController->m_pStartingCell->IsInterior()) {
                Reference* pPlace = g_pWorldController->m_pStartingCell->GetFirstReferenceOfType(OBJECT_TYPE_STATIC, true);
                if (!pPlace) pPlace = g_pWorldController->m_pStartingCell->GetFirstReference();
                if (pPlace) m_pPlayerSaveGame->m_kPosition = pPlace->m_kPosition;
            } else {
                float fX = g_pWorldController->m_pStartingCell->GetExteriorGridX() << 13;
                float fY = g_pWorldController->m_pStartingCell->GetExteriorGridY() << 13;
                m_pPlayerSaveGame->m_kPosition.x = fX;
                m_pPlayerSaveGame->m_kPosition.y = fY;
                m_pPlayerSaveGame->m_kPosition.z = -2048.0f;
            }
        }
    }

    LogProgramFlow("Loading...Initializing Player 3D...");
    m_pPlayerSaveGame->ResolveInternalIDs(this);
    Vector3 kOrientation = m_pPlayerSaveGame->m_kOrientation;
    NiNode* pPlayerNode = m_pPlayerSaveGame->GetSceneGraphNode();
    pPlayerNode->UpdateProperties();
    pPlayerNode->UpdateEffects();
    pPlayerNode->Update(0.0f, false, true);
    NiMatrix3 kRotation(g_kIdentityMatrix);
    NiMatrix3 kAxisRotation;
    kAxisRotation.MakeXRotation(kOrientation.x);
    kRotation = kRotation * kAxisRotation;
    kAxisRotation.MakeYRotation(kOrientation.y);
    kRotation = kRotation * kAxisRotation;
    kAxisRotation.MakeZRotation(kOrientation.z);
    kRotation = kRotation * kAxisRotation;
    NODE_TRANSFORM(pPlayerNode)->SetLocalPosition(m_pPlayerSaveGame->m_kPosition);
    NODE_TRANSFORM(pPlayerNode)->SetLocalRotation(kRotation);

    LogProgramFlow("Loading...Initializing Player Mob...");
    g_pWorldController->InitializePlayer();
    if (WasInThirdPerson(g_pWorldController->GetMobilePlayer())) {
        ((PlayerAnimationController*)g_pWorldController->GetMobilePlayer()->GetAnimationController())->m_ucSwitchPOVMode = 2;
        SetFieldOfView(&g_pWorldController->m_kShadowCamera.m_kCameraData, 75.0f);
        SetFieldOfView(&g_pWorldController->m_kWorldCamera.m_kCameraData, 75.0f);
        g_pWorldController->m_pSunglareFader->Activate();
        g_pWorldController->m_pWerewolfFader->Deactivate();
    } else if (g_pWorldController->GetMobilePlayer()->GetFlagWerewolf()) {
        SetFieldOfView(&g_pWorldController->m_kShadowCamera.m_kCameraData, (float)g_pWorldController->m_uiWerewolfFOV);
        SetFieldOfView(&g_pWorldController->m_kWorldCamera.m_kCameraData, (float)g_pWorldController->m_uiWerewolfFOV);
        g_pWorldController->m_pWerewolfFader->UpdateMaterialProperty(1.0f);
        g_pWorldController->m_pSunglareFader->Deactivate();
        g_pWorldController->m_pWerewolfFader->Activate();
    } else {
        g_pWorldController->m_pSunglareFader->Activate();
        SetFieldOfView(&g_pWorldController->m_kShadowCamera.m_kCameraData, 75.0f);
        SetFieldOfView(&g_pWorldController->m_kWorldCamera.m_kCameraData, 75.0f);
        g_pWorldController->m_pWerewolfFader->Deactivate();
    }
    iPercent = CountRecords(5);
    MoveLoadingBar(iPercent);
    if (g_pWorldController->GetMobilePlayer()->GetFlagWeaponDrawn() && g_pWorldController->GetMobilePlayer()->m_pReadiedWeapon
        && g_pWorldController->GetMobilePlayer()->m_kActionData.m_pNockedProjectile) {
        g_pWorldController->GetMobilePlayer()->LoadReadiedAmmo();
    }
    g_pWorldController->InitGlobals();
    g_pWorldController->ResolveScriptReferences();

    LogProgramFlow("Loading...Initializing Loaded References...");
    for (p = kLoaded.GetFirst(); p; p = kLoaded.GetNext()) {
        Cell* pCell = (Cell*)p->m_pData;
        if (pCell->m_kObjectType.Get() == OBJECT_TYPE_CELL) {
            bool bShown = IsCellNearStart(pCell);
            pCell->ResolveCell004dc610();
            ((ReferenceLoader*)this)->InitializeReferences(pCell->GetTemporaryRefs(), pCell, bShown);
            ((ReferenceLoader*)this)->InitializeReferences(&pCell->m_kPersistentRefs, pCell, bShown);
            ((ReferenceLoader*)this)->InitializeReferences(&pCell->m_kActors, pCell, bShown);
            iPercent = CountRecords(1);
            MoveLoadingBar(iPercent);
        }
        kLoaded.RemoveNode(p);
    }
    iPercent = CountRecords(5);
    MoveLoadingBar(iPercent);

    LogProgramFlow("Loading...Resetting projectiles...");
    g_pWorldController->m_pMobManager->m_pProjectileManager->InitProjectiles(this);
    LogProgramFlow("Loading...Resetting Spellmanager...");
    g_pWorldController->m_pMagicInstanceController->ProcessInstances(0.0f);
    iPercent = CountRecords(5);
    MoveLoadingBar(iPercent);

    // The quick keys were saved with the position of the item's data.
    for (int i = 1; i < QUICK_KEY_COUNT; i++) {
        BaseObject* pItem = (BaseObject*)g_akQuickKeys[i].m_pObject;
        if (pItem && pItem->m_kObjectType.Get() != OBJECT_TYPE_SPELL) {
            int iItemData = (int)g_akQuickKeys[i].m_pItemData;
            if (iItemData != -1) {
                Actor* pActor = g_pWorldController->GetMobilePlayer()->GetActorBase();
                if (pActor && pActor->IsActorInstance()) {
                    g_akQuickKeys[i].m_pItemData = pActor->m_kInventory.GetItemData((BaseObject*)g_akQuickKeys[i].m_pObject, iItemData);
                }
            } else {
                g_akQuickKeys[i].m_pItemData = 0;
            }
        }
    }
    while (m_pInitiallyLoadedObjects->GetCount()) {
        p = m_pInitiallyLoadedObjects->GetFirst();
        ((BaseObject*)p->m_pData)->ResetVisualNode(0);
        m_pInitiallyLoadedObjects->RemoveNode(p);
    }
    iPercent = CountRecords(5);
    MoveLoadingBar(iPercent);

    LogProgramFlow("Loading...Parsing Quests...");
    if (!g_pWorldController->m_pJournalController) {
        g_pWorldController->m_pJournalController = new QuestList;
        g_pWorldController->m_pJournalController->RebuildFromJournal();
    }
    LogProgramFlow("Loading...Done.");
}
