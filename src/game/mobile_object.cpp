// TES3::MobileObject: the inventory accessor, the default collision responses
// and the light a mobile carries while a light effect is on it.
#include <float.h>
#include <game/debug.h>
#include <game/data_handler.h>
#include <game/game.h>
#include <math.h>
#include <game/ai_planner.h>
#include <game/ai_position.h>
#include <game/mob_manager.h>
#include <game/mobile_active.h>
#include <game/reference.h>
#include <game/world_controller.h>
#include <ni/NiCollisionGroup.h>
#include <ni/NiNode.h>
#include <ni/NiPoint3.h>
#include <ni/NiPointLight.h>

IteratedList* MobileObject::GetItemStacks() {
    if (!m_pReference) return 0;
    return m_pReference->m_pBaseObject->GetItemStacks();
}

// The default collision responses stop the reference's scene node.
void MobileObject::OnActorCollision(int) { m_pReference->m_spSceneNode->SetVelocity(NiPoint3::ZERO); }

bool MobileObject::OnObjectCollision(int, bool) {
    m_pReference->m_spSceneNode->SetVelocity(NiPoint3::ZERO);
    return true;
}

bool MobileObject::OnTerrainCollision(int) {
    m_pReference->m_spSceneNode->SetVelocity(NiPoint3::ZERO);
    return true;
}

float MobileObject::GetFacing() {
    if (!m_pReference) return 0.0f;
    return m_pReference->m_kOrientation.z;
}

void MobileObject::SetFootPoint(const NiPoint3& kPoint) {
    if (_isnan(kPoint.x)) {
        bool bSuppress = g_bSuppressWarningDialog;
        g_bSuppressWarningDialog = true;
        ReportWarning("SetFootPoint qnan %s.", m_pReference->GetObjectID());
        g_bSuppressWarningDialog = bSuppress;
        return;
    }
    if (!_finite(kPoint.x)) {
        bool bSuppress = g_bSuppressWarningDialog;
        g_bSuppressWarningDialog = true;
        ReportWarning("SetFootPoint  finite %s.", m_pReference->GetObjectID());
        g_bSuppressWarningDialog = bSuppress;
        return;
    }
    m_pReference->m_kPosition = kPoint;
}

void MobileObject::SetPosition(float* pPosition) {
    const NiPoint3* pFrom = &m_pReference->m_kPosition;
    if (IsBadPosition(pFrom, (const NiPoint3*)pPosition) && IsActor()) {
        bool bSuppress = g_bSuppressWarningDialog;
        g_bSuppressWarningDialog = true;
        ReportWarning("SetPos tried to move '%s' too far.", m_pReference->m_pBaseObject->GetObjectID());
        g_bSuppressWarningDialog = bSuppress;
        if (pPosition[0] == FLT_MAX || pPosition[1] == FLT_MAX || pPosition[0] == -FLT_MAX || pPosition[1] == -FLT_MAX) return;
    }
    SetFootPoint(*(const NiPoint3*)pPosition);
    UpdateVisuals();
}

// Takes the magic light out of the scene and deletes it.
void MobileObject::RemoveLight() {
    if (m_pLightMagicEffectData) {
        DetachAffectedNodes(m_pLightMagicEffectData->m_spLight);
        if (m_pReference) {
            NiNode* pNode = m_pReference->m_spSceneNode;
            if (pNode) pNode->DetachChild(m_pLightMagicEffectData->m_spLight);
        }
        m_pLightMagicEffectData->m_spLight = 0;
        delete m_pLightMagicEffectData;
        m_pLightMagicEffectData = 0;
    }
}

bool MobileObject::OnActivatorCollision(int iCollision) { return OnObjectCollision(iCollision, false); }

void MobileObject::SetLightEffectDiffuseCol(float fRed, float fGreen, float fBlue) {
    float fSum = fBlue;
    fSum += fGreen;
    fSum += fRed;
    if (fSum == 0.0f) {
        RemoveLight();
        return;
    }
    CreateSceneLight();
    if (m_pLightMagicEffectData && m_pLightMagicEffectData->m_spLight) {
        NiPointLight& kLight = *m_pLightMagicEffectData->m_spLight;
        kLight.m_kDiffuse.r = fRed;
        kLight.m_kDiffuse.g = fGreen;
        kLight.m_kDiffuse.b = fBlue;
        unsigned int* pRevisionID = &kLight.m_uiRevisionID;
        (*pRevisionID)++;
    }
}

void MobileObject::SetLightEffectFalloff(unsigned int uiRadius) {
    CreateSceneLight();
    if (m_pLightMagicEffectData) {
        m_pLightMagicEffectData->m_uiRadius = uiRadius;
        if (uiRadius) {
            NiPointLight* pLight = m_pLightMagicEffectData->m_spLight;
            pLight->m_fLinearAttenuation = 1.0f / uiRadius * 3.0f;
            pLight->m_uiRevisionID++;
        } else {
            NiPointLight* pLight = m_pLightMagicEffectData->m_spLight;
            pLight->m_fLinearAttenuation = 0.1f;
            pLight->m_uiRevisionID++;
        }
    }
}

// Rebuilds this mobile's collision group, and takes its scene graph out of
// the other actors' groups.
void MobileObject::ResetCollisionGroup() {
    if (m_pCollisionGroup) {
        m_pCollisionGroup->RemoveAll();
        ProcessManager* pProcessManager = g_pWorldController->m_pMobManager->m_pProcessManager;
        if (pProcessManager) {
            IteratedList* pPlanners = &pProcessManager->m_kAIPlanners;
            pProcessManager->Lock("MobileObject::ResetCollisionGroup");
            IteratedList::Node* pCursor = pPlanners->m_pCursor;
            for (IteratedList::Node* p = pPlanners->GetFirst(); p; p = pPlanners->GetNext()) {
                MobileActor* pMobile = ((AIPlanner*)p->m_pData)->m_pMobileActor;
                if (pMobile && pMobile != this && pMobile->m_pCollisionGroup && m_pReference->m_spSceneNode) {
                    NiNode* pRoot = FindRootCollisionNode(m_pReference->m_spSceneNode);
                    if (pRoot) pMobile->m_pCollisionGroup->FUN_006fd610(pRoot);
                }
            }
            pPlanners->m_pCursor = pCursor;
            pProcessManager->Unlock();
            if (m_pReference->m_spSceneNode) m_pCollisionGroup->AddCollider(m_pReference->m_spSceneNode, -1, 1);
            SetActorFlag40(true);
        }
    }
}

// Whether a point equals NiPoint3::ZERO.
inline bool IsZeroPoint(const NiPoint3& kPoint) {
    return kPoint.x == NiPoint3::ZERO.x && kPoint.y == NiPoint3::ZERO.y && kPoint.z == NiPoint3::ZERO.z;
}

// The node's velocity, or zero when it has none.
inline const NiPoint3& GetWorldVelocity(NiAVObject* pNode) {
    return pNode->m_pkVelocities ? *(const NiPoint3*)pNode->m_pkVelocities : NiPoint3::ZERO;
}

// What the node moves by: the constant (falling, floating) and the instant
// (walking, being pushed) velocity together.
static inline void SumVelocities(NiPoint3& kTotal, const float* pfConstant, const float* pfInstant) {
    kTotal.x = pfConstant[0] + pfInstant[0];
    kTotal.y = pfConstant[1] + pfInstant[1];
    kTotal.z = pfConstant[2] + pfInstant[2];
}

static inline void CopyVelocity(float* pfVelocity, const NiPoint3& kVelocity) {
    pfVelocity[0] = kVelocity.x;
    pfVelocity[1] = kVelocity.y;
    pfVelocity[2] = kVelocity.z;
}

static inline void AddToVelocity(float* pfVelocity, const NiPoint3& kAdded) {
    pfVelocity[0] += kAdded.x;
    pfVelocity[1] += kAdded.y;
    pfVelocity[2] += kAdded.z;
}

void MobileObject::SetConstantVelocity(const NiPoint3& kVelocity) {
    if (GetActorBit(9)) return;
    if (_isnan(kVelocity.x)) ReportWarning("MobileObject SetConstantVelocity Velocity qnan %s", m_pReference->GetObjectID());
    if (!_finite(kVelocity.x)) ReportWarning("MobileObject SetConstantVelocity finite %s", m_pReference->GetObjectID());
    NiAVObject* pNode = m_pReference->m_spSceneNode;
    if (!pNode) return;
    CopyVelocity(m_afVelocity, kVelocity);
    MobManager* pMobManager = g_pWorldController->m_pMobManager;
    if (m_afVelocity[2] < pMobManager->m_afTerminalVelocity[2]) m_afVelocity[2] = pMobManager->m_afTerminalVelocity[2];
    NiPoint3 kTotal;
    SumVelocities(kTotal, m_afVelocity, m_afImpulseVelocity);
    pNode->SetVelocity(kTotal);
    SetActorFlag8(!IsZeroPoint(GetWorldVelocity(pNode)));
}

void MobileObject::UpdateInstantVelocity(const NiPoint3& kVelocity) {
    NiAVObject* pNode = m_pReference->m_spSceneNode;
    if (_isnan(kVelocity.x)) ReportWarning("UpdateInstantVelocity qnan %s", m_pReference->GetObjectID());
    if (!_finite(kVelocity.x)) ReportWarning("UpdateInstantVelocity  finite %s", m_pReference->GetObjectID());
    AddToVelocity(m_afImpulseVelocity, kVelocity);
    NiPoint3 kTotal;
    SumVelocities(kTotal, m_afVelocity, m_afImpulseVelocity);
    pNode->SetVelocity(kTotal);
    SetActorFlag8(!IsZeroPoint(GetWorldVelocity(pNode)));
}

void MobileObject::SetInstantVelocity(const NiPoint3& kVelocity) {
    NiAVObject* pNode = m_pReference->m_spSceneNode;
    if (!pNode) return;
    if (_isnan(kVelocity.x)) ReportWarning("SetInstantVelocity qnan %s", m_pReference->GetObjectID());
    if (!_finite(kVelocity.x)) ReportWarning("SetInstantVelocity  finite %s", m_pReference->GetObjectID());
    *(NiPoint3*)m_afImpulseVelocity = kVelocity;
    NiPoint3 kTotal;
    SumVelocities(kTotal, m_afVelocity, m_afImpulseVelocity);
    pNode->SetVelocity(kTotal);
    SetActorFlag8(!IsZeroPoint(GetWorldVelocity(pNode)));
}

// The reference's height.
static inline float GetPositionZ(Reference* pReference) { return pReference->m_kPosition.z; }

void MobileObject::UpdateConstantVelocity(const NiPoint3& kVelocity) {
    NiAVObject* pNode = m_pReference->GetSceneNode();
    NiPoint3 kTotal;
    if (GetActorBit(9)) {
        m_uiActorFlags &= ~0x200;
        if (m_afVelocity[2] < 0.0f) {
            const float* pfConstant = m_afVelocity;
            kTotal.x = pfConstant[0] + m_afImpulseVelocity[0];
            kTotal.y = pfConstant[1] + m_afImpulseVelocity[1];
            kTotal.z = pfConstant[2] + m_afImpulseVelocity[2];
            pNode->SetVelocity(kTotal);
            return;
        }
    }
    if (_isnan(kVelocity.x)) ReportWarning("UpdateConstantVelocity Velocity qnan %s", m_pReference->GetObjectID());
    if (!_finite(kVelocity.x)) ReportWarning("UpdateConstantVelocity Velocity finite %s", m_pReference->GetObjectID());
    if (m_afVelocity[2] > 0.0f && kVelocity.z + m_afVelocity[2] < 0.0f && IsActor()) {
        ((MobileActor*)this)->m_fLastGroundZ = GetPositionZ(m_pReference);
    }
    AddToVelocity(m_afVelocity, kVelocity);
    MobManager* pMobManager = g_pWorldController->m_pMobManager;
    if (m_afVelocity[2] < pMobManager->m_afTerminalVelocity[2]) m_afVelocity[2] = pMobManager->m_afTerminalVelocity[2];
    SumVelocities(kTotal, m_afVelocity, m_afImpulseVelocity);
    pNode->SetVelocity(kTotal);
    SetActorFlag8(!IsZeroPoint(GetWorldVelocity(pNode)));
}

// In the simulation, and not on a disabled reference.
inline bool IsActiveAndEnabled(MobileObject* pMobile) {
    if (IsInSimulation(pMobile) && pMobile->m_pReference && pMobile->m_pReference->GetDisabled()) return false;
    return IsInSimulation(pMobile);
}

// NOT MATCHING YET (0x0055ffc0): 384 bytes against 388. Only the distance
// differs: the original keeps z and y on the x87 stack across the square root
// (fld st(0); fmul st,st(1)), ours multiplies them from memory. Tried: locals,
// arrays, structs and by-value parameters for the difference, every order of
// the sum, a running sum, and inline length and dot product helpers.
void MobileObject::EnterLeaveSimulationByDistance() {
    if (!g_pWorldController->GetMobilePlayer()) {
        EnterLeaveSimulation(false);
        return;
    }
    if (this == (MobileObject*)g_pWorldController->GetMobilePlayer()) {
        if (!IsActiveAndEnabled(this)) EnterLeaveSimulation(true);
        return;
    }
    Cell* pInterior = g_pDataHandler->m_pCurrentInteriorCell;
    if (pInterior && pInterior != m_pReference->GetCell()) {
        if (IsActiveAndEnabled(this)) EnterLeaveSimulation(false);
        return;
    }
    Reference* pPlayer = g_pWorldController->GetMobilePlayer()->m_pReference;
    const NiPoint3* pTo = &pPlayer->m_kPosition;
    const NiPoint3* pFrom = &m_pReference->m_kPosition;
    NiPoint3 kDiff;
    kDiff.x = pTo->x - pFrom->x;
    kDiff.y = pTo->y - pFrom->y;
    kDiff.z = pTo->z - pFrom->z;
    float fLimit = g_pGame->m_fRenderDistance;
    float fDistance = sqrt(kDiff.y * kDiff.y + kDiff.z * kDiff.z + kDiff.x * kDiff.x);
    m_fSimulationDistance = fDistance;
    if (fLimit < 4912.0f) fLimit = 4912.0f;
    if (fDistance > fLimit) {
        if (IsActiveAndEnabled(this)) EnterLeaveSimulation(false);
    } else {
        if (!IsActiveAndEnabled(this)) EnterLeaveSimulation(true);
    }
}
