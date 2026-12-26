// The models of objects: loading them, with their animations and their bounding
// box, and letting them go.
#include <float.h>
#include <math.h>
#include <stdio.h>
#include <string.h>
#include <windows.h>
#include <game/actor.h>
#include <game/animation_group.h>
#include <game/body_part.h>
#include <game/bounding_box.h>
#include <game/data_handler.h>
#include <game/debug.h>
#include <game/empty_node.h>
#include <game/keyframe_sequence.h>
#include <game/node_cast.h>
#include <game/node_effects.h>
#include <game/node_properties.h>
#include <game/node_queries.h>
#include <game/node_transform.h>
#include <game/object.h>
#include <game/object_type.h>
#include <game/reference.h>
#include <game/static.h>
#include <game/string_buffer.h>
#include <game/util.h>
#include <game/world_controller.h>
#include <ni/NiCollisionGroup.h>
#include <ni/NiNode.h>

void DeleteAnimationGroups(AnimationGroup* pGroups);   // 0x004c3ae0

// Whether a model has an animation file, and the path of one of the two files
// that such a model is split into ("X" goes before the file name). Working names.
bool HasKeyframeFile(const char* pcModelPath);         // 0x0047d640
void GetSplitModelPath(const char* pcModelPath, const char* pcExtension, char* pcResult, bool bWithDataFiles);   // 0x0047d870

KeyframeDefinition::~KeyframeDefinition() {   // 0x004edcd0
    delete[] (char*)m_pcName;
    for (unsigned int i = 3; i-- > 0;) delete m_apSequences[i];
    DeleteAnimationGroups(m_pAnimationGroups);
}

bool MeshData::ReleaseKeyframes(KeyframeDefinition* pKeyframes) {   // 0x004ee720
    if (pKeyframes) {
        pKeyframes->m_usReferenceCount--;
        if (pKeyframes->m_usReferenceCount == 0) {
            if (!ForgetKeyframes(pKeyframes->m_pcName)) {
                ReportWarning("File \"%s\" not released from the ModelLoader.\r\n", pKeyframes->m_pcName);
            }
            delete pKeyframes;
        }
        return true;
    }
    return false;
}

bool BaseObject::IsActorInstance() {
    switch (m_kObjectType.m_iType) {
    case OBJECT_TYPE_CONTAINER_CLONE:
    case OBJECT_TYPE_NPC_CLONE:
    case OBJECT_TYPE_CREATURE_CLONE:
        return true;
    case OBJECT_TYPE_CONTAINER:
    case OBJECT_TYPE_NPC:
    case OBJECT_TYPE_CREATURE:
        if (((Actor*)this)->m_uiActorFlags & 8) return false;
        return true;
    }
    return false;
}

void SceneObject::ReleaseModelAnimation() {   // 0x004f02c0
    MeshData* pMeshData = g_pDataHandler->m_pNonDynamicData->m_pMeshData;
    pMeshData->ReleaseKeyframes(m_pKeyframes);
    m_pKeyframes = 0;
}

PhysicalObject::~PhysicalObject() {
    TES3_SetStringSlot(&m_pcObjectID, 0);
    if (m_pBoundingBox) {
        delete m_pBoundingBox;
        m_pBoundingBox = 0;
    }
}

// NOT MATCHING YET (0x004f0140): the original inlines the map's RemoveAt but calls
// ~KeyframeDefinition, and keeps the keyframes in a register instead of the hash
// index. Tried: the release written out here in 380 forms, every order of the
// functions above, and more or fewer calls to use up the inlining budget.
SceneObject::~SceneObject() {
    ReleaseModelAnimation();
}

bool Object::LoadMesh() {   // 0x004f1380
    char szPath[MAX_PATH];
    sprintf(szPath, "%s\\%s", "Meshes", GetModelPath());
    MeshData* pMeshData = g_pDataHandler->m_pNonDynamicData->m_pMeshData;
    m_spSceneNode = pMeshData->LoadMesh(szPath);
    return m_spSceneNode != 0;
}

// A model with an animation file is loaded from the "X" file, which has the mesh
// without the animations.
bool SceneObject::LoadMesh() {   // 0x004f0400
    char szPath[MAX_PATH];
    if (LoadKeyframes()) {
        GetSplitModelPath(GetModelPath(), "NIF", szPath, false);
        MeshData* pMeshData = g_pDataHandler->m_pNonDynamicData->m_pMeshData;
        m_spSceneNode = pMeshData->LoadMesh(szPath);
        if (!m_spSceneNode) {
            ReleaseModelAnimation();
            return false;
        }
    } else if (!Object::LoadMesh()) {
        ReleaseModelAnimation();
        return false;
    }
    return true;
}

bool SceneObject::ReloadBaseModel(const char* pcPath) {   // 0x004f0600
    if (IsActorInstance()) return false;
    ReleaseModelAnimation();
    return PhysicalObject::ReloadBaseModel(pcPath);
}

extern const char* g_apcSexNames[2];   // 0x00792674: working name

bool SceneObject::LoadKeyframes() {   // 0x004f0790
    const char* pcPath = GetModelPath();
    bool bLoaded = HasKeyframeFile(pcPath);
    if (pcPath && bLoaded) {
        char szName[MAX_PATH];
        if (!_stricmp(pcPath, g_pDataHandler->m_pNonDynamicData->GetBaseAnimationFile(0, 0))) sprintf(szName, "%s Base Anim", g_apcSexNames[0]);
        else if (!_stricmp(pcPath, g_pDataHandler->m_pNonDynamicData->GetBaseAnimationFile(1, 0))) sprintf(szName, "%s Base Anim", g_apcSexNames[1]);
        else strcpy(szName, "Special Anim");
        MeshData* pMeshData = g_pDataHandler->m_pNonDynamicData->m_pMeshData;
        m_pKeyframes = pMeshData->LoadKeyframes(pcPath, szName);
        bLoaded = m_pKeyframes != 0;
    }
    return bLoaded;
}

void SceneObject::ResetVisualNode(NiNode* pNode) {   // 0x004f0a90
    ReleaseModelAnimation();
    PhysicalObject::ResetVisualNode(pNode);
}

void Object::ResetVisualNode(NiNode* pNode) {   // 0x004f1230
    if (m_spSceneNode) {
        m_spSceneNode->DestroyWorldVertices();
        NiNode* pParent = NODE_TRANSFORM(m_spSceneNode)->GetParent();
        if (pParent) {
            NiMatrix3 kRotation(NODE_TRANSFORM(m_spSceneNode)->GetLocalRotation());
            pParent->DetachChild(m_spSceneNode);
        }
        g_pDataHandler->m_pNonDynamicData->m_pMeshData->ReleaseMesh(AsNode(m_spSceneNode));
        m_spSceneNode = 0;
        m_spSceneCollisionRoot = 0;
    }
    m_spSceneNode = pNode;
    if (pNode) m_spSceneCollisionRoot = FindRootCollisionNode(pNode);
}

bool PhysicalObject::ReloadBaseModel(const char* pcPath) {   // 0x004efd70
    if (IsActorInstance()) return false;
    g_pDataHandler->m_pNonDynamicData->m_pMeshData->ReleaseMesh(AsNode(m_spSceneNode));
    m_spSceneNode = 0;
    LoadMesh();
    if (m_pBoundingBox) {
        m_pBoundingBox->m_kMinimum = NiPoint3::ZERO;
        m_pBoundingBox->m_kMaximum = NiPoint3::ZERO;
    }
    AddToCollisionGroup(0);
    UpdateBoundingBox();
    NODE_PROPERTIES(m_spSceneNode)->SetName(pcPath);
    m_spSceneNode->UpdateProperties();
    m_spSceneNode->UpdateEffects();
    m_spSceneNode->Update(0.0f, false, true);
    return true;
}

// Both widen a box by what is under a node. Working names.
void AddBoundingVolume(NiAVObject* pObject, NiPoint3* pMinimum, NiPoint3* pMaximum);   // 0x004ef1d0
void AddVertices(NiAVObject* pObject, NiPoint3* pMinimum, NiPoint3* pMaximum, const NiPoint3& kPosition,
                 const NiMatrix3& kRotation, const float& fScale);                     // 0x004ef410

static inline bool IsSamePoint(const NiPoint3& kA, const NiPoint3& kB) {
    return kA.x == kB.x && kA.y == kB.y && kA.z == kB.z;
}

void PhysicalObject::UpdateBoundingBox() {   // 0x004eefc0
    if (!m_spSceneNode) return;
    NiAVObject* pBoxNode = m_spSceneNode->GetObjectByName("Bounding Box");
    if (pBoxNode) pBoxNode->SetAppCulled(true);
    if (m_pBoundingBox) delete m_pBoundingBox;
    m_pBoundingBox = new BoundingBox;
    if (!IsSamePoint(m_pBoundingBox->m_kMinimum, m_pBoundingBox->m_kMaximum) || !IsSamePoint(m_pBoundingBox->m_kMinimum, NiPoint3::ZERO)) return;
    m_pBoundingBox->m_kMinimum.x = m_pBoundingBox->m_kMinimum.y = m_pBoundingBox->m_kMinimum.z = FLT_MAX;
    m_pBoundingBox->m_kMaximum.x = m_pBoundingBox->m_kMaximum.y = m_pBoundingBox->m_kMaximum.z = -FLT_MAX;
    if (pBoxNode) AddBoundingVolume(pBoxNode, &m_pBoundingBox->m_kMinimum, &m_pBoundingBox->m_kMaximum);
    else AddVertices(m_spSceneNode, &m_pBoundingBox->m_kMinimum, &m_pBoundingBox->m_kMaximum, NiPoint3::ZERO, g_kIdentityMatrix, 1.0f);
    if (!IsLocationMarker()) {
        // Nothing was measured on at least one axis.
        if (m_pBoundingBox->m_kMinimum.x == FLT_MAX || m_pBoundingBox->m_kMinimum.y == FLT_MAX || m_pBoundingBox->m_kMinimum.z == FLT_MAX ||
            m_pBoundingBox->m_kMaximum.x == -FLT_MAX || m_pBoundingBox->m_kMaximum.y == -FLT_MAX || m_pBoundingBox->m_kMaximum.z == -FLT_MAX) {
            m_pBoundingBox->m_kMinimum = NiPoint3::ZERO;
            m_pBoundingBox->m_kMaximum = NiPoint3::ZERO;
        }
    } else {
        m_pBoundingBox->m_kMinimum = NiPoint3::ZERO;
        m_pBoundingBox->m_kMaximum = NiPoint3::ZERO;
    }
}

// Holds the copies that CloneModelForReference makes. Working name.
extern EmptyNode g_kCopyParent;   // 0x007ce2d0

static inline unsigned int GetRefCount(NiNode* pNode) { return pNode->m_uiRefCount; }
static inline void SetLocalScale(NiNode* pNode, float fScale) { NODE_TRANSFORM(pNode)->m_fLocalScale = (float)fabs(fScale); }

// NOT MATCHING YET (0x004ef8d0): 933 bytes against 937, and one register: the
// original reads pcName from the stack again (into ebx) for "CLONE %s", where this
// keeps it in ebp. Tried: 9 ways to chain the two branches, every order of the
// cases, direct jumps to the cloning, and other locals and helpers.
NiNode* PhysicalObject::CloneModelForReference(Reference* pReference, bool bOwnGeometry) {
    char* pcName = g_kThreadSafeStringBuffer.Get();
    if (this == g_pDoorMarker || this == g_pTravelMarker) pReference = 0;
    bool bInstance = IsActorInstance();
    if (!m_spSceneNode && LoadMesh()) {
        // Only the model loader has the mesh, so it can be named after this object.
        if (GetRefCount(m_spSceneNode) == 2) {
            sprintf(pcName, "BASE %s", GetObjectID());
            NODE_PROPERTIES(m_spSceneNode)->SetName(pcName);
        }
        AddToCollisionGroup(0);
        UpdateBoundingBox();
    }
    if (m_spSceneNode) {
        if (GetBlocked() && pReference) {
            pReference->m_uiObjectFlags |= OBJECT_FLAG_BLOCKED;
            if (GetNoCollision()) pReference->m_uiObjectFlags |= OBJECT_FLAG_NO_COLLISION;
        }
        if (bInstance) {
            if (!m_pReferenceToThis) m_pReferenceToThis = pReference;
        } else {
            m_iReferenceCount++;
        }

        // The first reference can use the model itself, unless it is one that moves.
        NiNode* pNode = 0;
        if (!bOwnGeometry && GetRefCount(m_spSceneNode) == 2) {
            switch (m_kObjectType.m_iType) {
            case OBJECT_TYPE_ACTIVATOR:
            case OBJECT_TYPE_CREATURE:
            case OBJECT_TYPE_NPC:
                break;
            case OBJECT_TYPE_BODY_PART:
                if (!HasSkinnedGeometry(AsNode(m_spSceneNode))) pNode = m_spSceneNode;
                break;
            case OBJECT_TYPE_AMMO:
                if (IsMagicBoltObject()) {
                    bOwnGeometry = true;
                    break;
                }
                // fall through
            default:
                pNode = m_spSceneNode;
                break;
            }
        }
        if (!pNode) {
            if (bOwnGeometry) {
                NiPointer<NiNode> spCopy = g_pDataHandler->CopyNode(m_spSceneNode);
                if (spCopy && IsNode(spCopy)) {
                    pNode = spCopy;
                    g_kCopyParent.AttachChild(spCopy, true);
                } else {
                    NiNode* pParent = new EmptyNode;
                    pParent->AttachChild(spCopy, true);
                    pNode = pParent;
                }
                sprintf(pcName, "COPY %s", GetObjectID());
                NODE_PROPERTIES(pNode)->SetName(pcName);
            } else {
                pNode = g_pDataHandler->CloneNode(m_spSceneNode);
                sprintf(pcName, "CLONE %s", GetObjectID());
                NODE_PROPERTIES(pNode)->SetName(pcName);
            }
        }
        if (pNode) {
            SetLocalScale(pNode, 1.0f);
            pNode->SetAppCulled(false);
            NODE_TRANSFORM(pNode)->SetLocalRotation(g_kIdentityMatrix);
            NODE_TRANSFORM(pNode)->SetLocalPosition(NiPoint3::ZERO);
        }
        if (FindEffect(&((NodeEffects*)pNode)->m_kEffects, g_pWorldController->m_pKeptLight)) ClearGlowColor(pNode);
        g_pWorldController->RemoveEffectTexture(pNode);
        if (GetEnchantment()) g_pWorldController->AddEnchantmentGlow(pNode, GetEnchantment());
        return pNode;
    }
    return 0;
}

// Without a model there is no use for the mirrored one either.
void BodyPart::ResetVisualNode(NiNode* pNode) {   // 0x004a1e10
    PhysicalObject::ResetVisualNode(pNode);
    if (!pNode && m_spMirroredNode) {
        NiNode* pParent = NODE_TRANSFORM(m_spMirroredNode)->GetParent();
        if (pParent) pParent->DetachChild(m_spMirroredNode);
        m_spMirroredNode = 0;
    }
}
