// KillCounter's KLST record.
#include <string.h>
#include <game/actor.h>
#include <game/data_handler.h>
#include <game/debug.h>
#include <game/kill_counter.h>
#include <game/string_buffer.h>
#include <game/tes3_file.h>

static inline unsigned int GetSize(const IteratedList* pList) {
    return pList->m_uiCount;
}

void KillCounter::Save(TES3File* pFile) {
    if (m_pKilledActors && m_pKilledActors->m_uiCount) {
        BaseObject kRecord;
        kRecord.m_kObjectType.Set('TSLK');
        kRecord.WriteFileHeader(pFile);
        for (unsigned int i = 0; i < GetSize(m_pKilledActors); i++) {
            IteratedList::Node* pNode = m_pKilledActors->GetAt(i);
            if (pNode) {
                KillCounterNode* pKill = (KillCounterNode*)pNode->m_pData;
                char* pcBuffer = g_kThreadSafeStringBuffer.Get();
                strcpy(pcBuffer, pKill->m_pActor->GetObjectID());
                pFile->WriteChunkData('MANK', pcBuffer, strlen(pcBuffer) + 1);
                pFile->WriteChunkData('MANC', pKill, 4);
            }
        }
        pFile->WriteChunkData('VTNI', this, 4);
        pFile->EndRecord();
    }
}

void KillCounter::Load(TES3File* pFile) {
    if (pFile->GetFirstSubrecord() != 'TSLK') return;
    for (IteratedList::Node* pNode = m_pKilledActors->GetFirst(); pNode; pNode = m_pKilledActors->GetNext()) {
        if (pNode->m_pData) delete pNode->m_pData;
        m_pKilledActors->RemoveNode(pNode);
    }
    m_iTotalKills = 0;
    KillCounterNode* pKill = 0;
    for (unsigned int uiTag = pFile->GetNextSubrecord(); uiTag; uiTag = pFile->GetNextSubrecord()) {
        switch (uiTag) {
        case 'VTNI':
            pFile->ReadChunkData(this, 4);
            break;
        case 'MANK': {
            char* pcBuffer = g_kThreadSafeStringBuffer.Get();
            pFile->ReadChunkData(pcBuffer, 0);
            BaseObject* pObject;
            if (strlen(pcBuffer) && (pObject = g_pDataHandler->m_pNonDynamicData->ResolveObject(pcBuffer)) != 0) {
                pKill = new KillCounterNode;
                pKill->m_pActor = (Actor*)pObject;
                pKill->m_iCount = 0;
                m_pKilledActors->AddTail(pKill);
            } else {
                ReportWarning("Unable to locate Killed Object '%s'.", pcBuffer);
                pKill = 0;
            }
            break;
        }
        case 'MANC':
            if (pKill) {
                int iCount;
                pFile->ReadChunkData(&iCount, 4);
                pKill->m_iCount = iCount;
                m_iTotalKills += iCount;
                pKill = 0;
            }
            break;
        }
        if (!pFile->HasNextSubrecord()) break;
    }
}
