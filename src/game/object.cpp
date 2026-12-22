// TES3::BaseObject and Object: flags, the record header and loading the
// object's mesh.
#include <stdio.h>
#include <string.h>
#include <windows.h>
#include <game/ai_config.h>
#include <game/data_handler.h>
#include <game/object.h>
#include <game/static.h>
#include <game/tes3_file.h>
#include <game/util.h>
#include <ni/NiNode.h>

void BaseObject::SetSourceMod(TES3File* pFile) {
    m_pSourceMod = pFile;
}

void Object::SetOwningCollection(ReferenceList* pList) {
    m_pOwningCollection = pList;
}

void BaseObject::SetSharedStrings(bool bShared) {
    if (bShared) m_uiObjectFlags |= 8;
    else m_uiObjectFlags &= ~8;
}

void BaseObject::SetFlag100(bool bSet) {
    if (bSet) m_uiObjectFlags |= 0x100;
    else m_uiObjectFlags &= ~0x100;
}

void BaseObject::SetFlag200(bool bSet) {
    if (bSet) m_uiObjectFlags |= 0x200;
    else m_uiObjectFlags &= ~0x200;
}

void BaseObject::SetFlag40(bool bSet) {
    if (bSet) m_uiObjectFlags |= 0x40;
    else m_uiObjectFlags &= ~0x40;
}

void BaseObject::SetFlag80(bool bSet) {
    if (bSet) m_uiObjectFlags |= 0x80;
    else m_uiObjectFlags &= ~0x80;
}

void BaseObject::SetDisabled(bool bDisabled) {
    if (bDisabled) m_uiObjectFlags |= 0x800;
    else m_uiObjectFlags &= ~0x800;
}

TES3File* BaseObject::GetSourceMod() { return m_pSourceMod; }

// Only the modified and "blocked" flags (0x420) go into the file.
bool BaseObject::WriteFileHeader(TES3File* pFile) {
    pFile->WriteRecordHeader(m_kObjectType.m_iType, m_uiObjectFlags & 0x420);
    return true;
}

bool Object::LoadMesh() {
    char szPath[MAX_PATH];
    sprintf(szPath, "%s\\%s", "Meshes", GetModelPath());
    MeshData* pMeshData = g_pDataHandler->m_pNonDynamicData->m_pMeshData;
    m_spSceneNode = pMeshData->LoadMesh(szPath);
    return m_spSceneNode != 0;
}

PhysicalObject::~PhysicalObject() {
    TES3_SetStringSlot(&m_pcObjectID, 0);
    if (m_pBoundingBox) {
        operator delete(m_pBoundingBox);
        m_pBoundingBox = 0;
    }
}

BaseObject::BaseObject() {
    m_uiObjectFlags = 0;
    m_pSourceMod = 0;
}

Object::Object() {
    m_pPreviousInCollection = 0;
    m_pNextInCollection = 0;
    m_kObjectType.m_iType = 0;
    m_spSceneNode = 0;
    m_pOwningCollection = 0;
    m_pReferenceToThis = 0;
    m_spSceneCollisionRoot = 0;
}

// NOT MATCHING YET (0x004eee80): 13 bytes long. The original runs out of inline
// budget inside the inlined Object constructor: m_spSceneCollisionRoot = 0
// becomes a call to the folded NiPointer operator= (0x00471b00), while ours
// inlines it. Routing a store through the inlined SetOwningCollection or a
// fresh ObjectTypeTag tips the budget too far (Object() is then not inlined).
PhysicalObject::PhysicalObject() {
    m_pBoundingBox = 0;
    m_pcObjectID = 0;
    TES3_SetStringSlot(&m_pcObjectID, 0);
}

// NOT MATCHING YET (0x004f1030): 2 bytes. The original makes the two string
// results in 8-bit registers (neg; sbb al,al; inc al) where ours uses the full
// register. Tried: == 0, !, ? true : false (both ways), a bool local, an inline
// helper returning bool, and an unsigned char cast.
bool BaseObject::IsEditorMarker() {
    if (!this) return false;
    switch (m_kObjectType.m_iType) {
    case 'ITCA':
        return _stricmp(GetModelPath(), "EditorMarker.NIF") == 0;
    case 'HGIL':
        return strlen(GetModelPath()) == 0;
    case 'ROOD':
        return (BaseObject*)g_pPrisonMarker == this;
    case 'TATS':
        if ((BaseObject*)g_pDoorMarker == this || (BaseObject*)g_pTravelMarkerObject == this || (BaseObject*)g_pTempleMarker == this
            || (BaseObject*)g_pDivineMarker == this || (BaseObject*)g_pNorthMarker == this) {
            return true;
        }
        return false;
    }
    return false;
}
