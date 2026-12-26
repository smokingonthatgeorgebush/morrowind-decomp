// Loading an object's model again and preparing it for collisions.
#include <string.h>
#include <game/data_handler.h>
#include <game/light.h>
#include <game/node_cast.h>
#include <game/node_children.h>
#include <game/node_properties.h>
#include <game/node_transform.h>
#include <game/object.h>
#include <game/object_type.h>
#include <game/pointer_assign.h>
#include <ni/NiClasses.h>
#include <ni/NiCollisionGroup.h>

#define PROPERTY_WIREFRAME 6

// The extra data of a scene object that holds a text; ni/ does not declare its
// fields yet.
struct StringExtraData {
    bool IsKindOf(const NiRTTI* pKind) const;   // 0x004113d0

    char m_pad00[0x10];
    StringExtraData* m_pNext;        // +0x10
    const char* m_pcString;          // +0x14
};

struct NamedNode {
    StringExtraData* GetFirstExtraData();   // 0x004eee40 (folded)
    const char* GetName();                  // 0x006ea1b0
};

// The first child that is an AvoidNode, at any depth. Working name.
NiNode* FindAvoidNode(NiNode* pNode);       // 0x006a36d0

static inline StringExtraData* AsStringData(StringExtraData* pData) {
    if (pData) return pData->IsKindOf(&NiStringExtraData::m_RTTI) ? pData : 0;
    return 0;
}

// Takes the shapes that only the editor shows out of a model. Working name.
void RemoveEditorMarkers(NiAVObject* pObject) {   // 0x004f1400
    if (!pObject) return;
    NiNode* pNode = AsNode(pObject);
    if (pNode) {
        NodeChildren* pChildren = (NodeChildren*)pNode;
        for (unsigned int i = pChildren->GetSize(); i-- != 0;) RemoveEditorMarkers(pChildren->GetAt(i));
    } else {
        const char* pcName = ((NamedNode*)pObject)->GetName();
        if (pcName && !_strnicmp(pcName, "Tri EditorMarker", 12)) {
            NiNode* pParent = NODE_TRANSFORM(pObject)->m_pParent;
            if (pParent) pParent->DetachChild(pObject);
        }
    }
}

bool Object::ReadModelNotes(NiNode* pNode) {   // 0x004f14d0
    m_spSceneCollisionRoot = 0;
    for (StringExtraData* pData = ((NamedNode*)pNode)->GetFirstExtraData(); pData; pData = pData->m_pNext) {
        StringExtraData* pText = AsStringData(pData);
        if (pText) {
            const char* pcText = pText->m_pcString;
            if (pcText) {
                if (!_strnicmp(pcText, "MRK", 3)) {
                    RemoveEditorMarkers(pNode);
                    break;
                }
                if (!_strnicmp(pcText, "NC", 2)) {
                    if (pcText[2] == 'C') m_uiObjectFlags |= OBJECT_FLAG_NO_COLLISION;
                    return true;
                }
                if (!_strnicmp(pcText, "RCN", 3)) {
                    m_spSceneCollisionRoot = FindRootCollisionNode(pNode);
                    if (m_spSceneCollisionRoot && FindAvoidNode(m_spSceneCollisionRoot)) m_uiObjectFlags |= OBJECT_FLAG_HAS_AVOID_NODE;
                    return false;
                }
            }
        }
    }
    NodeChildren* pChildren = (NodeChildren*)pNode;
    for (unsigned int i = pChildren->GetSize(); i-- != 0;) {
        NiAVObject* pChild = pChildren->GetAt(i);
        if (pChild && IsKindOf(pChild, &RootCollisionNode::m_RTTI)) {
            m_spSceneCollisionRoot = (NiNode*)pChild;
            if (FindAvoidNode(m_spSceneCollisionRoot)) m_uiObjectFlags |= OBJECT_FLAG_HAS_AVOID_NODE;
            return false;
        }
    }
    return false;
}

void Object::AddToCollisionGroup(NiCollisionGroup* pGroup) {   // 0x004f1670
    NiNode* pScene = m_spSceneNode;
    if (!pScene) return;
    if (ReadModelNotes(AsNode(pScene))) {
        m_uiObjectFlags |= OBJECT_FLAG_BLOCKED;
        return;
    }
    if (m_spSceneCollisionRoot) {
        // The collision root is hidden; when it is shown, it is as a wireframe.
        m_spSceneCollisionRoot->SetAppCulled(true);
        if (!m_spSceneCollisionRoot->GetProperty(PROPERTY_WIREFRAME)) {
            NODE_PROPERTIES(m_spSceneCollisionRoot)->AttachProperty((NiProperty*)g_pDataHandler->m_pNonDynamicData->m_spCollisionWireframeProperty.m_pObject);
        }
        ApplyCollisionMode(m_spSceneCollisionRoot, 0, pGroup);
        return;
    }
    ApplyCollisionMode(AsNode(m_spSceneNode), 1, pGroup);
}

// Sets a flag on a scene object and everything under it. Working name.
void SetFlagOnAll(class WalkObject* pObject);   // 0x00405680

void Object::ApplyCollisionMode(NiNode* pNode, int iMode, NiCollisionGroup* pGroup) {   // 0x004f17f0
    switch (m_kObjectType.m_iType) {
    case OBJECT_TYPE_LIGHT:
        if (!(((Light*)this)->m_uiFlags & 2)) break;
        return;   // it can be carried
    case OBJECT_TYPE_ACTIVATOR:
    case OBJECT_TYPE_STATIC:
    case OBJECT_TYPE_DOOR:
    case OBJECT_TYPE_LAND:
    case OBJECT_TYPE_CONTAINER:
        break;
    default:
        return;
    }
    pNode->UpdateWorldVertices();
    SetFlagOnAll((WalkObject*)pNode);
}

bool Object::ReloadScene(const char* pcName) {   // 0x004f1850
    LoadMesh();
    AddToCollisionGroup(0);
    NODE_PROPERTIES(m_spSceneNode)->SetName(pcName);
    m_spSceneNode->UpdateProperties();
    m_spSceneNode->UpdateEffects();
    m_spSceneNode->Update(0.0f, false, true);
    return true;
}
