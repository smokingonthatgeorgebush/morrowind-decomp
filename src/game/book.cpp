// TES3::Book: construction and destruction.
#include <stdlib.h>
#include <string.h>
#include <game/book.h>
#include <game/util.h>
#include <windows.h>
#include <game/script.h>
#include <game/tes3_file.h>
#include <game/magic.h>
#include <game/string_buffer.h>
#include <game/record_script.h>
#include <game/record_links.h>
#include <game/data_handler.h>
#include <game/object_type.h>

Book::Book() {
    m_pcModel = 0;
    m_pcName = 0;
    m_pScript = 0;
    m_pcIcon = 0;
    TES3_SetStringSlot(&m_pcModel, 0);
    TES3_SetStringSlot(&m_pcName, 0);
    m_pScript = 0;
    TES3_SetStringSlot(&m_pcIcon, 0);
    memset(&m_fWeight, 0, 20);   // weight, value, type, skill, capacity
    delete g_pcBookTextCache;
    g_pcBookTextCache = 0;
    m_kObjectType.m_iType = OBJECT_TYPE_BOOK;
    m_pEnchantment = 0;
    SetSharedStrings(true);
}

Book::~Book() {
    delete g_pcBookTextCache;
    g_pcBookTextCache = 0;
    if (!GetSharedStrings() && m_pEnchantment) free(m_pEnchantment);
    TES3_SetStringSlot(&m_pcModel, 0);
    TES3_SetStringSlot(&m_pcName, 0);
    TES3_SetStringSlot(&m_pcIcon, 0);
    if (!GetSharedStrings() && m_pScript) free(m_pScript);
}

bool Book::SaveRecordSpecific(TES3File* pFile) {
    WriteFileHeader(pFile);
    pFile->WriteChunkData('EMAN', PhysicalObject::GetObjectID(), lstrlenA(PhysicalObject::GetObjectID()) + 1);
    pFile->WriteChunkData('LDOM', GetModelPath(), lstrlenA(GetModelPath()) + 1);
    if (strlen(GetName())) pFile->WriteChunkData('MANF', GetName(), lstrlenA(GetName()) + 1);
    pFile->WriteChunkData('TDKB', &m_fWeight, 20);
    if (m_pScript) pFile->WriteChunkData('IRCS', m_pScript->GetObjectID(), lstrlenA(m_pScript->GetObjectID()) + 1);
    if (GetIconPath()[0] && _stricmp("Inventory Image", GetIconPath())) pFile->WriteChunkData('XETI', GetIconPath(), lstrlenA(GetIconPath()) + 1);
    if (m_pEnchantment) pFile->WriteChunkData('MANE', m_pEnchantment->GetObjectID(), strlen(m_pEnchantment->GetObjectID()) + 1);
    pFile->EndRecord();
    return true;
}

// Without file flag 0x20 the record's offset is kept for reading the text.
bool Book::LoadObjectSpecific(TES3File* pFile) {
    int iRecordTag = pFile->GetFirstSubrecord();
    char* pcBuffer = g_kThreadSafeStringBuffer.Get();
    if (iRecordTag != 'KOOB') return false;
    if (!pFile->GetFlag20()) m_uiTextFileOffset = pFile->m_uiFileOffsetNextForm;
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
        case 'IRCS': {
            unsigned int uiSize = pFile->m_kCurrentChunkHeader.m_uiSize;
            if (uiSize) {
                if (m_pScript) {
                    free(m_pScript);
                    m_pScript = 0;
                }
                char* pcText = (char*)malloc(uiSize + 1);
                pFile->ReadChunkData(pcText, uiSize);
                pcText[uiSize] = 0;
                m_pScript = (Script*)pcText;
            }
            break;
        }
        case 'LDOM':
            pFile->ReadChunkData(szID, sizeof(szID));
            SetModelPath(szID);
            break;
        case 'MANE':
            if (m_pEnchantment) free(m_pEnchantment);
            pFile->ReadChunkData(pcBuffer, 0);
            m_pEnchantment = (Enchantment*)malloc(strlen(pcBuffer) + 1);
            strcpy((char*)m_pEnchantment, pcBuffer);
            break;
        case 'XETI':
            pFile->ReadChunkData(szID, sizeof(szID));
            TES3_SetStringSlot(&m_pcIcon, szID);
            break;
        case 'TDKB':
            pFile->ReadChunkData(&m_fWeight, 20);
            break;
        case 'MANF':
            pFile->ReadChunkData(szID, sizeof(szID));
            SetName(szID);
            break;
        }
        if (!pFile->HasNextSubrecord()) break;
        iTag = pFile->GetNextSubrecord();
    }
    return true;
}

// Books that are not scrolls lose their enchantment.
void Book::ResolveInternalIDs(NonDynamicData* pData) {
    if (m_pEnchantment) ResolveEnchantmentSlot(m_pEnchantment, pData, "Unable to locate Enchanting '%s'.");
    if (!m_iBookType && m_pEnchantment) {
        ReportWarning("Only scrolls can be enchanted now.\nEnchanting cleared on book '%s'. ", PhysicalObject::GetObjectID());
        m_pEnchantment = 0;
    }
    CheckEnchantmentSlot(m_pEnchantment, this);
    ResolveScriptSlot((char*&)m_pScript, this);
    SetSharedStrings(true);
}

struct BookBlock {
    int m_ai[5];
};

void Book::Copy(BaseObject* pFrom, int iUnused) {
    if (pFrom->m_kObjectType.Get() == 'KOOB') {
        Book* p = (Book*)pFrom;
        PhysicalObject::SetID(pFrom->GetObjectID());
        SetName(pFrom->GetName());
        SetModelPath(pFrom->GetModelPath());
        TES3_SetStringSlot(&m_pcIcon, pFrom->GetIconPath());
        if (!g_pDataHandler->m_pNonDynamicData->m_bIsSavingOrLoading) {
            SetSourceMod(pFrom->GetSourceMod());
            SetFlag01(pFrom->GetSourceMod()->GetFlag01());
            m_uiTextFileOffset = p->m_uiTextFileOffset;
        }
        *(BookBlock*)&m_fWeight = *(BookBlock*)&p->m_fWeight;
        CopyScriptSlot((char*&)m_pScript, this, pFrom);
        CopyEnchantmentSlot(m_pEnchantment, this, pFrom);
        SetSharedStrings(pFrom->GetSharedStrings());
    }
}

static inline void CollectMods(TES3File& kFile, StlList* pFiles) {
    kFile.CollectActiveMods2(pFiles, false);
}

static inline bool Seek(TES3File& kFile, unsigned int uiOffset) {
    return kFile.SetFilePointer(uiOffset);
}

// NOT MATCHING YET (0x004a2a90): 2 bytes differ: the original loads the text
// offset into eax before SetFilePointer, ours into edx. Defining it after the
// other Book functions, ending both success paths in one return and the two
// inline helpers brought it from 408 bytes to the right 472. Tried other helper
// shapes and locals for the offset.
char* Book::LoadBookText() {
    delete g_pcBookTextCache;
    g_pcBookTextCache = 0;
    if (m_uiTextFileOffset && GetSourceMod()) {
        TES3File* pSource = GetSourceMod();
        TES3File kFile(pSource->m_szPath, pSource->m_szFileName, 0);
        CollectMods(kFile, g_pDataHandler->m_pNonDynamicData->m_pGameFiles);
        if (!kFile.Reopen(0, false)) return 0;
        if (!Seek(kFile, m_uiTextFileOffset)) {
            kFile.Close();
            return 0;
        }
        if (kFile.GetFirstSubrecord() != 'KOOB') {
            kFile.Close();
            return 0;
        }
        do {
            if (kFile.GetNextSubrecord() == 'TXET') {
                unsigned int uiSize = kFile.m_kCurrentChunkHeader.m_uiSize;
                g_pcBookTextCache = new char[uiSize + 1];
                g_pcBookTextCache[uiSize] = 0;
                kFile.ReadChunkData(g_pcBookTextCache, 0);
            }
        } while (kFile.HasNextSubrecord());
        kFile.Close();
    }
    return g_pcBookTextCache;
}
