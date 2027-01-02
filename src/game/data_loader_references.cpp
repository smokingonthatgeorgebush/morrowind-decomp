// TES3::NonDynamicData: the references of a save game, once everything is
// loaded, and those of the game that is being left.
#include <math.h>
#include <game/animation_data.h>
#include <game/attack_state.h>
#include <game/cell.h>
#include <game/data_loader.h>
#include <game/debug.h>
#include <game/empty_node.h>
#include <game/iterated_list.h>
#include <game/loading_bar.h>
#include <game/mob_manager.h>
#include <game/mobile.h>
#include <game/node_transform.h>
#include <game/npc.h>
#include <game/object_type.h>
#include <game/pointer_assign.h>
#include <game/reference.h>
#include <game/util.h>
#include <game/world_controller.h>
#include <ni/NiNode.h>

// The flag of a reference whose model is still to be made or taken down.
static inline bool GetModelPending(Reference* pReference) {
    return (pReference->m_uiObjectFlags >> 9) & 1;
}

// Whether the reference has moved to another cell; it then keeps the first one.
static inline bool GetHasMoved(Reference* pReference) {
    return (pReference->m_uiObjectFlags >> 8) & 1;
}

void ReferenceLoader::InitializeReferences(ReferenceList* pList, Cell* pCell, bool bShown) {   // 0x004c6690
    for (Reference* pReference = pList->GetHead(); pReference; pReference = pList->GetNext(pReference)) {
        g_pDataHandler->IncrementLoadedRecords(1);
        int iPercent = (int)(g_pDataHandler->GetTotalLoadedRecordsFraction() * 100.0f);
        MoveLoadingBar(iPercent);
        if (pReference->GetModified() || (GetModelPending(pReference) && !pReference->m_spSceneNode)) {
            if (pReference->GetModified()) pReference->ResolveInternalIDs(this);
            if (GetModelPending(pReference) && !pReference->GetDeleted()) {
                pReference->SetFlag200(false);
                if (bShown) {
                    m_pInitiallyLoadedObjects->RemoveData(pReference);
                    if (!pReference->m_spSceneNode) {
                        if (pReference->m_pBaseObject->m_kObjectType.Get() == OBJECT_TYPE_LEVELED_CREATURE) {
                            PhysicalObject* pBase = pReference->m_pBaseObject;
                            if (pBase->GetSceneGraphNode()) {
                                AssignPointer(pReference->m_spSceneNode, pBase->GetSceneGraphNode());
                            } else {
                                NiNode* pNode = new EmptyNode;
                                pBase->ResetVisualNode(pNode);
                                pReference->ResetVisualNode(pNode);
                            }
                        } else {
                            NiNode* pStatics = pCell->GetOrCreateStaticObjectsRoot();
                            NiNode* pPicks = pCell->GetOrCreatePickObjectsRoot();
                            g_pDataHandler->AttachReferenceToCellRoots(pReference, pStatics, pPicks, 0);
                        }
                    } else if (pReference->GetAttachedAnimationStateAttachment()) {
                        pReference->SetupAnimation();
                    }
                    NiNode* pNode = pReference->m_spSceneNode;
                    NiPoint3* pPosition = pReference->GetPositionFromAttachment();
                    if (pPosition && !pReference->GetAttachedMobileObject()) {
                        NODE_TRANSFORM(pNode)->SetLocalPosition(*pPosition);
                    } else {
                        NODE_TRANSFORM(pNode)->SetLocalPosition(pReference->m_kPosition);
                    }
                    NODE_TRANSFORM(pNode)->SetLocalRotation(pReference->GetRotationMatrix(false));
                    float fBaseScale = pReference->m_pBaseObject->GetScale();
                    NODE_TRANSFORM(pNode)->m_fLocalScale = fabs(pReference->GetScale() * fBaseScale);
                    if (pReference->GetAttachedMobileObject()) {
                        MobileActor* pActor = (MobileActor*)pReference->GetAttachedMobileObject();
                        g_pWorldController->m_pMobManager->AddMob(pReference);
                        AnimationData* pAnimation = pReference->GetAttachedAnimationData();
                        if (pAnimation) {
                            pAnimation->UpdatePose(false);
                            if (pActor->m_kActionData.m_ucAnimStateAttack == ATTACK_STATE_DEAD) {
                                // The last frame of the death.
                                pAnimation->m_fMovementSpeed = 1.0f;
                                unsigned char ucGroup = pActor->m_kActionData.m_ucAnimGroupCurrentAction;
                                pAnimation->PlayAnimationGroupForIndex(ucGroup, ANIM_PART_UPPER_BODY, 1, 0);
                                pAnimation->PlayAnimationGroupForIndex(ucGroup, ANIM_PART_LEFT_ARM, 1, 0);
                                pAnimation->PlayAnimationGroupForIndex(ucGroup, ANIM_PART_LOWER_BODY, 1, 0);
                                float fTiming = pAnimation->GetActionTiming(ucGroup, 1);
                                pAnimation->m_afTiming[ANIM_PART_UPPER_BODY] = fTiming;
                                pAnimation->m_afTiming[ANIM_PART_LOWER_BODY] = fTiming;
                                pAnimation->m_afTiming[ANIM_PART_LEFT_ARM] = fTiming;
                                pAnimation->Update(pReference, GetDeltaTime(), fTiming, 0, 1);
                            }
                        }
                        pActor->CalculateNPCWidth();
                        pActor->CalculateNPCHeight();
                    } else {
                        pNode->UpdateProperties();
                        pNode->UpdateEffects();
                        pNode->Update(0.0f, false, true);
                    }
                }
            }
            if (pReference->GetDeleted() && pReference->m_spSceneNode) {
                pReference->ResetVisualNode(0);
                pReference->SetFlag200(false);
            }
            if (pReference->GetDisabled() && pReference->m_spSceneNode) pReference->m_spSceneNode->SetAppCulled(true);
        }
    }
}

void ReferenceLoader::ReloadReferences(ReferenceList* pList) {   // 0x004c6af0
    Reference* pNext;
    for (Reference* pReference = pList->GetHead(); pReference; pReference = pNext) {
        pNext = pReference->GetNextInList();
        g_pDataHandler->IncrementLoadedRecords(1);
        int iPercent = (int)(g_pDataHandler->GetTotalLoadedRecordsFraction() * 100.0f);
        MoveLoadingBar(iPercent);
        if (!pReference->GetModified()) continue;
        pReference->SetObjectModified(false);
        if (pReference->IsLocationMarker() && pReference->m_pBaseObject->m_kObjectType.Get() != OBJECT_TYPE_ACTIVATOR) continue;
        TES3File* pFile = pReference->GetSourceMod();
        if (pFile && pFile != m_pSaveGameDuringLoadSave) {
            MobileActor* pMobile = (MobileActor*)pReference->GetAttachedMobileObject();
            if (pMobile) {
                if (pMobile->IsActor() && pMobile->m_cActorType && pMobile->GetFlagWerewolf()) {
                    ((NPCInstance*)((MobileNPC*)pMobile)->m_pNPCInstance)->m_pNPC->SetModelPath(g_szEmptyString);
                }
                delete pMobile;
                pReference->SetMobile(0);
            }
            Cell* pCell = pList->m_pCell;
            if (GetHasMoved(pReference)) pCell = (Cell*)pReference->m_pReferenceToThis;
            bool bWasDeleted = false;
            if (pReference->GetDeleted()) bWasDeleted = true;
            pReference->SetFlag200(false);
            if (pReference->m_spSceneNode) {
                pReference->ResetVisualNode(0);
                pReference->SetFlag200(true);
                pCell->SetModified(true);
            }
            unsigned int uiID = pReference->m_uiTargetID;
            if (pCell->ReloadReference(pFile, pReference, uiID)) {
                pReference->ResolveInternalIDs(this);
                if (!GetModelPending(pReference)) {
                    pReference->SetObjectModified(false);
                    if (bWasDeleted && !pReference->GetDeleted()) {
                        pReference->SetFlag200(true);
                        pCell->SetModified(true);
                    }
                }
            } else {
                DebugTrace("Failed to reload reference to '%s' in cell '%s' (%i, %i). This reference will be deleted.",
                           pReference->m_pBaseObject->GetObjectID(), pCell->GetObjectID(), pCell->GetExteriorGridX(), pCell->GetExteriorGridY());
                delete pReference;
            }
        } else {
            delete pReference;
        }
    }
}
