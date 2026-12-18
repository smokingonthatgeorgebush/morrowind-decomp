// TES3::Container: construction and destruction.
#include <stdlib.h>
#include <string.h>
#include <game/activator.h>
#include <game/container.h>
#include <game/util.h>
#include <windows.h>
#include <game/tes3_file.h>
#include <game/script.h>
#include <game/record_script.h>
#include <game/debug.h>
#include <game/string_buffer.h>
#include <game/reference.h>

Container::Container() {
    m_pcModel = 0;
    m_pcName = 0;
    m_pcScript = 0;
    TES3_SetStringSlot(&m_pcModel, 0);
    TES3_SetStringSlot(&m_pcName, 0);
    m_pcScript = 0;
    memset(&m_fCapacity, 0, sizeof(m_fCapacity));
    g_pcAnimGroupListName = "objCONT animGroup List";
    m_kObjectType.m_iType = 0x544E4F43;   // CONT
    SetSharedStrings(true);
}

Container::~Container() {
    TES3_SetStringSlot(&m_pcModel, 0);
    TES3_SetStringSlot(&m_pcName, 0);
    if (!GetSharedStrings() && m_pcScript) free(m_pcScript);
}

bool Container::SaveRecordSpecific(TES3File* pFile) {
    WriteFileHeader(pFile);
    pFile->WriteChunkData('EMAN', PhysicalObject::GetObjectID(), lstrlenA(PhysicalObject::GetObjectID()) + 1);
    pFile->WriteChunkData('LDOM', GetModelPath(), lstrlenA(GetModelPath()) + 1);
    if (strlen(GetName())) pFile->WriteChunkData('MANF', GetName(), lstrlenA(GetName()) + 1);
    pFile->WriteChunkData('TDNC', &m_fCapacity, 4);
    pFile->WriteChunkData('GALF', &m_uiActorFlags, 4);
    pFile->WriteChunkData('XDNI', &m_iCloneCount, 4);
    if (m_pcScript) pFile->WriteChunkData('IRCS', ((Script*)m_pcScript)->GetObjectID(), lstrlenA(((Script*)m_pcScript)->GetObjectID()) + 1);
    m_kInventory.Save(pFile, 0);
    pFile->EndRecord();
    return true;
}

void Container::Copy(BaseObject* pFrom, int iUnused) {
    if (pFrom->m_kObjectType.Get() == 'TNOC') {
        Container* p = (Container*)pFrom;
        PhysicalObject::SetID(pFrom->GetObjectID());
        SetName(pFrom->GetName());
        ReleaseModelAnimation();
        SetModelPath(pFrom->GetModelPath());
        CopyScriptSlot(m_pcScript, this, pFrom);
        m_kInventory.CopyFrom(&p->m_kInventory);
        m_fCapacity = p->m_fCapacity;
        m_uiActorFlags = p->m_uiActorFlags;
        SetFlag400((pFrom->m_uiObjectFlags >> 10) & 1);
        SetSharedStrings(pFrom->GetSharedStrings());
    }
}

// The NPCO chunk: one starting item.
struct ContainerItemData {
    int m_iCount;
    char m_szID[32];
};

// The CNDT chunk of older files, which holds the flags too.
struct OldContainerData {
    float m_fCapacity;
    unsigned int m_uiActorFlags;
};

bool Container::LoadObjectSpecific(TES3File* pFile) {
    if (pFile->GetFirstSubrecord() != 'TNOC') return false;
    char szID[32];
    m_uiObjectFlags = pFile->m_kCurrentFormHeader.m_uiFlags;
    SetSharedStrings(false);
    int iTag = pFile->GetNextSubrecord();
    while (iTag) {
        switch (iTag) {
        case 'EMAN':
            pFile->ReadChunkData(szID, sizeof(szID));
            PhysicalObject::SetID(szID);
            break;
        case 'ELED':
            SetDeleted(true);
            break;
        case 'GALF':
            pFile->ReadChunkData(&m_uiActorFlags, 4);
            break;
        case 'IRCS': {
            unsigned int uiSize = pFile->m_kCurrentChunkHeader.m_uiSize;
            if (uiSize) {
                if (m_pcScript) {
                    free(m_pcScript);
                    m_pcScript = 0;
                }
                char* pcText = (char*)malloc(uiSize + 1);
                pFile->ReadChunkData(pcText, uiSize);
                pcText[uiSize] = 0;
                m_pcScript = pcText;
            }
            break;
        }
        case 'LDOM':
            pFile->ReadChunkData(szID, sizeof(szID));
            SetModelPath(szID);
            break;
        case 'OCPN': {
            ContainerItemData kItem;
            pFile->ReadChunkData(&kItem, 0);
            ItemStack* pStack = new ItemStack;
            pStack->m_pVariables = 0;
            pStack->m_iCount = kItem.m_iCount;
            char* pcID = (char*)malloc(strlen(kItem.m_szID) + 1);
            pStack->m_pObject = (BaseObject*)pcID;
            strcpy(pcID, kItem.m_szID);
            m_kInventory.m_kItemStacks.AddTail(pStack);
            break;
        }
        case 'MANF':
            pFile->ReadChunkData(szID, sizeof(szID));
            SetName(szID);
            break;
        case 'TDNC':
            if (pFile->m_kCurrentChunkHeader.m_uiSize == 8) {
                OldContainerData kOld;
                pFile->ReadChunkData(&kOld, sizeof(kOld));
                m_fCapacity = kOld.m_fCapacity;
                m_uiActorFlags = kOld.m_uiActorFlags;
            } else {
                pFile->ReadChunkData(&m_fCapacity, 4);
            }
            break;
        case 'XDNI':
            pFile->ReadChunkData(&m_iCloneCount, 0);
            break;
        }
        if (!pFile->HasNextSubrecord()) break;
        iTag = pFile->GetNextSubrecord();
    }
    return true;
}

ContainerInstance::ContainerInstance() {
    m_pContainer = 0;
    m_kObjectType.m_iType = 'TNOC';
}

// An empty clone is not saved: its reference goes back to the base record.
// NOT MATCHING YET (0x004a51a0): the original keeps the reference in edi
// across the GetBaseActor call (4 bytes). Tried: a local, a reference to the
// field, casts and calling through the base record.
// Retried by assigning through the member and through a pointer to it (167 bytes).
bool ContainerInstance::SaveRecordSpecific(TES3File* pFile) {
    if (!m_kInventory.m_kItemStacks.m_uiCount) {
        if (m_pReferenceToThis) {
            ((Reference*)m_pReferenceToThis)->SetEmptyInventory(true);
            Reference* pReference = (Reference*)m_pReferenceToThis;
            pReference->m_pBaseObject = (PhysicalObject*)GetBaseActor();
            m_pReferenceToThis = 0;
        }
        return true;
    }
    m_kObjectType.m_iType = 'CTNC';
    WriteFileHeader(pFile);
    m_kObjectType.m_iType = 'TNOC';
    Container* pContainer = m_pContainer;
    pFile->WriteChunkData('EMAN', pContainer->GetObjectID(), lstrlenA(pContainer->GetObjectID()) + 1);
    pFile->WriteChunkData('XDNI', &m_iCloneCount, 4);
    m_kInventory.Save(pFile, 1);
    pFile->EndRecord();
    return true;
}

void ContainerInstance::Copy(BaseObject* pFrom, int iUnused) {
    if (pFrom->m_kObjectType.Get() == 'TNOC' || pFrom->m_kObjectType.Get() == 'CTNC') {
        ContainerInstance* p = (ContainerInstance*)pFrom;
        if (!p->GetCloneShared()) {
            ReportWarning("Copying ClonedContainer %s. Save game may contain invalid data.", PhysicalObject::GetObjectID());
            m_kInventory.CopyFrom(&p->m_kInventory);
            m_iCloneCount = p->m_iCloneCount;
            m_uiActorFlags = p->m_uiActorFlags;
            PhysicalObject::SetID(pFrom->GetObjectID());
            m_pReferenceToThis = p->m_pReferenceToThis;
            SetSharedStrings(pFrom->GetSharedStrings());
            SetDeleted(pFrom->GetDeleted());
        }
    }
}
