// TES3::LandTexture: construction, copying and the record.
#include <windows.h>
#include <string.h>
#include <game/land_texture.h>
#include <game/tes3_file.h>

LandTexture::LandTexture() {
    memset(m_szID, 0, sizeof(m_szID));
    memset(m_szFilename, 0, sizeof(m_szFilename));
    m_kObjectType.m_iType = 'XETL';
    g_pcAnimGroupListName = "LandTexture m_users list";
    m_spTexture = 0;
    m_iUnknown138 = -1;
    m_iIndex = -1;
    m_pUsers = new IteratedList;
}

LandTexture::~LandTexture() {
    IteratedList::Node* pNode;
    while ((pNode = m_pUsers->GetFirst()) != 0) {
        LandTextureUser* pUser = (LandTextureUser*)pNode->m_pData;
        pUser->m_spProperty = 0;
        delete pUser;
        m_pUsers->RemoveNode(pNode);
    }
    delete m_pUsers;
    UnloadTexture();
    m_spTexture = 0;
}

// NOT MATCHING YET (0x004c96c0): the original holds m_iUnknown138 in eax and the
// loaded reference in esi; ours uses ecx, edx and eax.
void LandTexture::CopyFrom(LandTexture* pFrom, int iUnused) {
    memcpy(m_szID, pFrom->GetObjectID(), sizeof(m_szID));
    memcpy(m_szFilename, pFrom->m_szFilename, sizeof(m_szFilename));
    m_iIndex = pFrom->m_iIndex;
    m_iUnknown138 = pFrom->m_iUnknown138;
    m_spTexture = pFrom->GetTexture();
}

bool LandTexture::LoadObjectSpecific(TES3File* pFile) {
    if (pFile->GetFirstSubrecord() != 'XETL') return false;
    m_uiObjectFlags = pFile->m_kCurrentFormHeader.m_uiFlags;
    do {
        switch ((int)pFile->GetNextSubrecord()) {
        case 'ELED':
            SetDeleted(true);
            break;
        case 'ATAD':
            pFile->ReadChunkData(m_szFilename, sizeof(m_szFilename));
            break;
        case 'EMAN':
            pFile->ReadChunkData(m_szID, sizeof(m_szID));
            break;
        case 'VTNI':
            pFile->ReadChunkData(&m_iIndex, 4);
            break;
        }
    } while (pFile->HasNextSubrecord());
    return true;
}

bool LandTexture::SaveRecordSpecific(TES3File* pFile) {
    WriteFileHeader(pFile);
    if (GetDeleted()) {
        int iDeleted = 0;
        pFile->WriteChunkData('ELED', &iDeleted, 4);
    }
    pFile->WriteChunkData('EMAN', m_szID, lstrlenA(m_szID) + 1);
    m_iIndex = g_iLandTextureSaveIndex;
    ++g_iLandTextureSaveIndex;
    pFile->WriteChunkData('VTNI', &m_iIndex, 4);
    pFile->WriteChunkData('ATAD', m_szFilename, lstrlenA(m_szFilename) + 1);
    pFile->EndRecord();
    return true;
}
