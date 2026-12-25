// TES3::Static: construction and destruction.
#include <windows.h>
#include <game/static.h>
#include <game/tes3_file.h>
#include <game/util.h>
#include <game/object_type.h>

Static::Static() {
    m_pcModel = 0;
    TES3_SetStringSlot(&m_pcModel, 0);
    m_kObjectType.m_iType = OBJECT_TYPE_STATIC;
}

Static::~Static() {
    TES3_SetStringSlot(&m_pcModel, 0);
}

// The id is read through PhysicalObject's version directly, the model
// through the virtual.
bool Static::SaveRecordSpecific(TES3File* pFile) {
    WriteFileHeader(pFile);
    pFile->WriteChunkData('EMAN', PhysicalObject::GetObjectID(), lstrlenA(PhysicalObject::GetObjectID()) + 1);
    pFile->WriteChunkData('LDOM', GetModelPath(), lstrlenA(GetModelPath()) + 1);
    pFile->EndRecord();
    return true;
}

bool Static::LoadObjectSpecific(TES3File* pFile) {
    if (pFile->GetFirstSubrecord() != 'TATS') return false;
    char szID[32];
    m_uiObjectFlags = pFile->m_kCurrentFormHeader.m_uiFlags;
    int iTag = pFile->GetNextSubrecord();
    while (iTag) {
        switch (iTag) {
        case 'LDOM':
            pFile->ReadChunkData(szID, sizeof(szID));
            SetModelPath(szID);
            break;
        case 'EMAN':
            pFile->ReadChunkData(szID, sizeof(szID));
            PhysicalObject::SetID(szID);
            break;
        case 'ELED':
            SetDeleted(true);
            break;
        }
        if (!pFile->HasNextSubrecord()) break;
        iTag = pFile->GetNextSubrecord();
    }
    return true;
}

void Static::Copy(BaseObject* pFrom, int iUnused) {
    if (pFrom->m_kObjectType.Get() == 'TATS') {
        PhysicalObject::SetID(pFrom->GetObjectID());
        SetModelPath(pFrom->GetModelPath());
    }
}
