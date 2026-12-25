// TES3::BodyPart: construction.
#include <windows.h>
#include <game/tes3_file.h>
#include <string.h>
#include <game/body_part.h>
#include <game/body_part_manager.h>
#include <game/util.h>
#include <game/debug.h>
#include <game/node_transform.h>
#include <game/object_type.h>
#include <ni/NiNode.h>

BodyPart::BodyPart() {
    m_pcFileName = 0;
    m_pcRaceName = 0;
    TES3_SetStringSlot(&m_pcFileName, 0);
    TES3_SetStringSlot(&m_pcRaceName, 0);
    memset(&m_cPart, 0, 4);   // part, vampiric, flags, part type
    m_spMirroredNode = 0;
    m_kObjectType.m_iType = OBJECT_TYPE_BODY_PART;
}

// BYDT is the part, vampire flag, flags and part type.
bool BodyPart::SaveRecordSpecific(TES3File* pFile) {
    WriteFileHeader(pFile);
    pFile->WriteChunkData('EMAN', PhysicalObject::GetObjectID(), lstrlenA(PhysicalObject::GetObjectID()) + 1);
    pFile->WriteChunkData('LDOM', GetModelPath(), lstrlenA(GetModelPath()) + 1);
    pFile->WriteChunkData('MANF', GetRaceID(), lstrlenA(GetRaceID()) + 1);
    pFile->WriteChunkData('TDYB', &m_cPart, 4);
    pFile->EndRecord();
    return true;
}

void BodyPart::Copy(BaseObject* pFrom, int iUnused) {
    if (pFrom->m_kObjectType.Get() == 'YDOB') {
        TES3_SetStringSlot(&m_pcRaceName, pFrom->GetRaceID());
        SetModelPath(pFrom->GetModelPath());
        *(int*)&m_cPart = *(int*)&((BodyPart*)pFrom)->m_cPart;
    }
}

// An older, longer BYDT keeps each field in its own dword.
bool BodyPart::LoadObjectSpecific(TES3File* pFile) {
    if (pFile->GetFirstSubrecord() != 'YDOB') return false;
    m_uiObjectFlags = pFile->m_kCurrentFormHeader.m_uiFlags;
    char acBuffer[32];
    int iTag = pFile->GetNextSubrecord();
    while (iTag) {
        switch (iTag) {
        case 'EMAN':
            pFile->ReadChunkData(acBuffer, 32);
            PhysicalObject::SetID(acBuffer);
            break;
        case 'ELED':
            SetDeleted(true);
            break;
        case 'LDOM':
            pFile->ReadChunkData(acBuffer, 32);
            SetModelPath(acBuffer);
            break;
        case 'TDYB':
            switch (pFile->m_kCurrentChunkHeader.m_uiSize) {
            default:
                ReportWarning("Unrecognized OBJ_BODY data struct in file '%s'!\r\n", pFile->m_szFileName);
                break;
            case 16: {
                int aiData[4];
                pFile->ReadChunkData(aiData, 16);
                m_cPart = aiData[0];
                m_bVampiric = *(bool*)&aiData[1];
                m_ucFlags = aiData[2];
                m_cPartType = aiData[3];
                break;
            }
            case 4:
                pFile->ReadChunkData(&m_cPart, 4);
                break;
            }
            // Any other value counts as set.
            if (*(signed char*)&m_bVampiric >= 2) *(signed char*)&m_bVampiric = 1;
            break;
        case 'MANF':
            pFile->ReadChunkData(acBuffer, 32);
            TES3_SetStringSlot(&m_pcRaceName, acBuffer);
            break;
        }
        if (!pFile->HasNextSubrecord()) break;
        iTag = pFile->GetNextSubrecord();
    }
    return true;
}

// The left side shows a mirrored copy, which stays unless the model is skinned.
void BodyPart::ReleaseNode(Reference* pReference, int iSide, int iSkinned) {   // 0x004a1d80
    if (iSide != BODY_SIDE_NONE && iSide != BODY_SIDE_RIGHT && !iSkinned) return;
    BaseObject::ReleaseClone((int)pReference);
    if (m_spMirroredNode) {
        NiNode* pParent = NODE_TRANSFORM(m_spMirroredNode)->m_pParent;
        if (pParent) pParent->DetachChild(m_spMirroredNode);
        m_spMirroredNode = 0;
    }
}
