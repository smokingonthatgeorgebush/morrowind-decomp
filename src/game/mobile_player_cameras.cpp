// MobilePlayer::SetupCameras (MWSE name).
#include <game/actor_animation_controller.h>
#include <game/debug.h>
#include <game/mobile.h>
#include <game/node_cast.h>
#include <game/node_transform.h>
#include <game/npc.h>
#include <game/race.h>
#include <game/reference.h>
#include <game/world_controller.h>
#include <ni/NiNode.h>

extern float g_fPlayerEyeHeight;   // 0x007d1558

// Puts the player's two bodies into their scenes, and the first-person one at
// eye level: 124 units, by the height of the race. The casts are written out at
// each use, as a call in between changes the order things are loaded in.
void MobilePlayer::SetupCameras() {   // 0x00566500
    if (m_pPlayerAnimationController) m_pPlayerAnimationController->m_pFirstPersonHeadCameraNode = 0;
    m_pReference->GetSceneGraphNode();
    m_pFirstPersonReference->GetSceneGraphNode();
    CreateAnimationController();
    NiNode* pWorldRoot = (NiNode*)g_pWorldController->m_kWorldCamera.m_spRoot.m_pObject->GetObjectByName("WorldObjectRoot");
    pWorldRoot->AttachChild(m_pReference->GetSceneGraphNode(), true);
    NiNode* pArmRoot = AsNode(g_pWorldController->m_kArmCamera.m_spRoot.m_pObject->GetObjectByName("WorldArmRoot"));
    pArmRoot->AttachChild(m_pFirstPersonReference->GetSceneGraphNode(), true);
    NiPoint3 kPosition;
    kPosition = m_pReference->m_kPosition;
    NODE_TRANSFORM(g_pWorldController->m_kWorldCamera.m_spCameraRoot.m_pObject)->m_kLocalPosition = kPosition;
    SetPosition(&kPosition.x);
    kPosition = NODE_TRANSFORM(m_pFirstPersonReference->GetSceneGraphNode())->m_kLocalPosition;
    g_fPlayerEyeHeight = m_pNPCInstance->GetRace()->GetHeight(m_pNPCInstance->IsFemale()) * 124.0f;
    kPosition.z += g_fPlayerEyeHeight;
    NODE_TRANSFORM(m_pFirstPersonReference->GetSceneGraphNode())->m_kLocalPosition = kPosition;
    m_pFirstPersonReference->GetSceneGraphNode()->UpdateProperties();
    m_pFirstPersonReference->GetSceneGraphNode()->UpdateEffects();
    NiNode* pCamera = AsNode(m_pFirstPersonReference->GetSceneGraphNode()->GetObjectByName("Camera"));
    if (pCamera) m_pPlayerAnimationController->m_pFirstPersonHeadCameraNode = pCamera;
    else ReportError("\"Camera\" node not found on %s.", m_pFirstPerson->GetModelPath());
    NiAVObject* pModelRoot = m_pFirstPersonReference->GetSceneGraphNode()->GetObjectByName("ModelRoot");
    if (pModelRoot) {
        kPosition = NODE_TRANSFORM(pModelRoot)->m_kLocalPosition;
        kPosition.z -= 124.0f;
        NODE_TRANSFORM(pModelRoot)->m_kLocalPosition = kPosition;
    }
    EnterLeaveSimulation(true);
}
