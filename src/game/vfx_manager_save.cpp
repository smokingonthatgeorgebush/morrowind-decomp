// VFXManager: the VFXM record of a saved game, with a VNAM chunk for each
// effect.
#include <string.h>
#include <game/cell.h>
#include <game/data_handler.h>
#include <game/debug.h>
#include <game/magic_instance.h>
#include <game/node_transform.h>
#include <game/object.h>
#include <game/reference.h>
#include <game/tes3_file.h>
#include <game/vfx_manager.h>
#include <game/world_controller.h>

static const unsigned int TAG_VFXM = 'MXFV';
static const unsigned int TAG_VNAM = 'MANV';

// NOT MATCHING YET (0x00469cc0): 566 of 566 bytes, 9 different. The original
// copies the node's scale through the x87 stack (fld/fstp), ours through EAX,
// which also changes the register of the serial after it. Tried: a getter, a
// setter and a helper that takes the float by value, a conditional expression
// (then both branches use fld) and a local.
//
// Effects on a scene object, expired ones and textures are not saved. The
// target is known by its id if it is an actor, else by its source id and cell.
void VFXManager::Save(TES3File* pFile) {   // 0x00469cc0
    if (!m_kEffects.size()) return;
    BaseObject kRecord;
    kRecord.m_kObjectType.Set(TAG_VFXM);
    kRecord.WriteFileHeader(pFile);
    for (std::list<VisualEffect*>::iterator it = m_kEffects.begin(); it != m_kEffects.end(); ++it) {
        VisualEffect* pEffect = *it;
        if (!pEffect->m_pTargetObject && !pEffect->m_bExpired && pEffect->m_pEffectObject) {
            SavedVisualEffect kSaved;
            memset(&kSaved, 0, sizeof(kSaved));
            kSaved.m_fMaxAge = pEffect->m_fMaxAge;
            kSaved.m_fAge = pEffect->m_fAge;
            kSaved.m_bExpired = pEffect->m_bExpired;
            kSaved.m_fBeginKeyTime = pEffect->m_fBeginKeyTime;
            kSaved.m_fEndKeyTime = pEffect->m_fEndKeyTime;
            kSaved.m_fKeyTime = pEffect->m_fKeyTime;
            if (pEffect->m_spNode) {
                kSaved.m_fScale = NODE_TRANSFORM(pEffect->m_spNode)->m_fLocalScale;
            } else {
                kSaved.m_fScale = 1.0f;
            }
            kSaved.m_uiSourceSerial = pEffect->m_uiSourceSerial;
            kSaved.m_uiSerial = pEffect->m_uiSerial;
            kSaved.m_fVerticalOffset = pEffect->m_fVerticalOffset;
            strcpy(kSaved.m_acEffectObjectID, pEffect->m_pEffectObject->GetObjectID());
            if (pEffect->m_pTarget) {
                BaseObject* pBase = pEffect->m_pTarget->m_pBaseObject;
                if (pBase && pBase->IsActorInstance()) {
                    strcpy(kSaved.m_acTargetActorID, pBase->GetObjectID());
                } else {
                    Cell* pCell = pEffect->m_pTarget->GetCell();
                    if (pCell) {
                        kSaved.m_uiTargetSourceID = pEffect->m_pTarget->m_uiSourceID;
                        if (pCell->IsInterior()) {
                            strcpy(kSaved.m_acTargetCellID, pEffect->m_pTarget->GetCell()->GetObjectID());
                        }
                    }
                }
                kSaved.m_kPosition = pEffect->m_pTarget->m_kPosition;
            } else {
                kSaved.m_kPosition = pEffect->m_kPosition;
            }
            pFile->WriteChunkData(TAG_VNAM, &kSaved, sizeof(kSaved));
        }
    }
    pFile->EndRecord();
}

// The cell an exterior position is in.
static inline Cell* GetCellAt(const NiPoint3& kPosition) {
    return g_pDataHandler->GetNonDynamicData()->GetCellByGrid((int)kPosition.x >> 13, (int)kPosition.y >> 13);
}

// An effect whose object, target or magic source is gone is left out.
void VFXManager::Load(TES3File* pFile) {   // 0x00469f00
    if (pFile->GetFirstSubrecord() != TAG_VFXM) return;
    for (unsigned int uiTag = pFile->GetNextSubrecord(); uiTag; uiTag = pFile->HasNextSubrecord() ? pFile->GetNextSubrecord() : 0) {
        if (uiTag == TAG_VNAM) {
            SavedVisualEffect kSaved;
            memset(&kSaved, 0, sizeof(kSaved));
            pFile->ReadChunkData(&kSaved, sizeof(kSaved));
            if (!kSaved.m_acEffectObjectID[0]) continue;
            PhysicalObject* pEffectObject =
                (PhysicalObject*)g_pDataHandler->GetNonDynamicData()->ResolveObject(kSaved.m_acEffectObjectID);
            if (!pEffectObject) continue;

            Reference* pTarget = 0;
            if (kSaved.m_acTargetActorID[0] || kSaved.m_uiTargetSourceID) {
                if (kSaved.m_uiTargetSourceID) {
                    Cell* pCell;
                    if (kSaved.m_acTargetCellID[0]) {
                        pCell = g_pDataHandler->GetNonDynamicData()->GetCellByName(kSaved.m_acTargetCellID);
                    } else {
                        pCell = GetCellAt(kSaved.m_kPosition);
                    }
                    if (!pCell) continue;
                    pTarget = pCell->GetReferenceBySourceID(kSaved.m_uiTargetSourceID, false);
                } else {
                    Object* pActor = (Object*)g_pDataHandler->GetNonDynamicData()->ResolveObject(kSaved.m_acTargetActorID);
                    if (!pActor || !pActor->IsActorInstance()) continue;
                    pTarget = (Reference*)pActor->m_pReferenceToThis;
                }
                if (!pTarget) continue;
            }
            if (!kSaved.m_uiSourceSerial ||
                g_pWorldController->m_pMagicInstanceController->GetInstanceFromSerial(kSaved.m_uiSourceSerial)) {
                CreateFromSaveData(pEffectObject, pTarget, &kSaved, 0.0f);
            }
        } else {
            ReportWarning("Invalid chunk data found in VFXManager form!");
        }
    }
}
