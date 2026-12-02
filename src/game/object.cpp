// TES3::BaseObject and Object: flags, the record header and loading the
// object's mesh.
#include <stdio.h>
#include <windows.h>
#include <game/data_handler.h>
#include <game/object.h>
#include <game/tes3_file.h>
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
