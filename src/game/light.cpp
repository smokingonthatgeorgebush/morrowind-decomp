// TES3::Light: construction and destruction.
#include <stdlib.h>
#include <string.h>
#include <game/activator.h>
#include <game/light.h>
#include <game/util.h>
#include <ni/NiNode.h>
#include <windows.h>
#include <game/script.h>
#include <game/tes3_file.h>
#include <game/sound.h>
#include <game/record_script.h>
#include <game/object_type.h>

Light::Light() {
    m_pcModel = 0;
    m_pcName = 0;
    m_pScript = 0;
    m_pcIcon = 0;
    TES3_SetStringSlot(&m_pcModel, 0);
    TES3_SetStringSlot(&m_pcName, 0);
    m_pScript = 0;
    TES3_SetStringSlot(&m_pcIcon, 0);
    m_pSound = 0;
    memset(&m_fWeight, 0, 24);   // weight to flags
    g_pcAnimGroupListName = "objLIGH animGroup List";
    m_kObjectType.m_iType = OBJECT_TYPE_LIGHT;
    m_spSceneNode = 0;
    SetSharedStrings(true);
}

Light::~Light() {
    TES3_SetStringSlot(&m_pcModel, 0);
    TES3_SetStringSlot(&m_pcName, 0);
    TES3_SetStringSlot(&m_pcIcon, 0);
    if (!GetSharedStrings()) {
        free(m_pScript);
        free(m_pSound);
    }
}

// A light that cannot be carried is written without name, icon, weight or
// time, and loses flag 0x20.
bool Light::SaveRecordSpecific(TES3File* pFile) {
    WriteFileHeader(pFile);
    pFile->WriteChunkData('EMAN', SceneObject::GetObjectID(), lstrlenA(SceneObject::GetObjectID()) + 1);
    pFile->WriteChunkData('LDOM', GetModelPath(), lstrlenA(GetModelPath()) + 1);
    if (m_uiFlags & 2) {
        if (strlen(GetName())) pFile->WriteChunkData('MANF', GetName(), lstrlenA(GetName()) + 1);
        if (GetIconPath()[0] && _stricmp("Inventory Image", GetIconPath())) pFile->WriteChunkData('XETI', GetIconPath(), lstrlenA(GetIconPath()) + 1);
    } else {
        m_fWeight = 0.0f;
        m_uiFlags &= ~0x20;
        m_iTime = -1;
    }
    pFile->WriteChunkData('TDHL', &m_fWeight, 24);
    if (m_pScript) pFile->WriteChunkData('IRCS', m_pScript->GetObjectID(), lstrlenA(m_pScript->GetObjectID()) + 1);
    if (m_pSound) {
        const char* pcSoundID = m_pSound->m_szID;
        pFile->WriteChunkData('MANS', pcSoundID, lstrlenA(pcSoundID) + 1);
    }
    pFile->EndRecord();
    return true;
}

// The radius is at least 16.
bool Light::LoadObjectSpecific(TES3File* pFile) {
    if (pFile->GetFirstSubrecord() != 'HGIL') return false;
    char szID[32];
    m_uiObjectFlags = pFile->m_kCurrentFormHeader.m_uiFlags;
    SetSharedStrings(false);
    int iTag = pFile->GetNextSubrecord();
    while (iTag) {
        switch (iTag) {
        case 'EMAN':
            pFile->ReadChunkData(szID, sizeof(szID));
            SceneObject::SetID(szID);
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
        case 'MANF':
            pFile->ReadChunkData(szID, sizeof(szID));
            SetName(szID);
            break;
        case 'XETI':
            pFile->ReadChunkData(szID, sizeof(szID));
            TES3_SetStringSlot(&m_pcIcon, szID);
            break;
        case 'TDHL':
            pFile->ReadChunkData(&m_fWeight, 24);
            if ((unsigned int)m_iRadius < 16) m_iRadius = 16;
            break;
        case 'MANS': {
            unsigned int uiSize = pFile->m_kCurrentChunkHeader.m_uiSize;
            if (uiSize) {
                if (m_pSound) {
                    free(m_pSound);
                    m_pSound = 0;
                }
                char* pcText = (char*)malloc(uiSize + 1);
                pFile->ReadChunkData(pcText, uiSize);
                pcText[uiSize] = 0;
                m_pSound = (Sound*)pcText;
            }
            break;
        }
        }
        if (!pFile->HasNextSubrecord()) break;
        iTag = pFile->GetNextSubrecord();
    }
    return true;
}

void Light::ResolveInternalIDs(NonDynamicData* pData) {
    ResolveScriptSlot((char*&)m_pScript, this);
    const char* pcSound = (const char*)m_pSound;
    if (pcSound) {
        m_pSound = g_pDataHandler->m_pNonDynamicData->FindSound(pcSound);
        if (!m_pSound) ReportWarning("Unable to find sound '%s' on object '%s'.", pcSound, GetObjectID());
        free((void*)pcSound);
    }
    SetSharedStrings(true);
}

struct LightBlock {
    int m_ai[6];
};

void Light::Copy(BaseObject* pFrom, int iUnused) {
    if (pFrom->m_kObjectType.Get() == 'HGIL') {
        Light* p = (Light*)pFrom;
        PhysicalObject::SetID(pFrom->GetObjectID());
        SetName(pFrom->GetName());
        ReleaseModelAnimation();
        SetModelPath(pFrom->GetModelPath());
        TES3_SetStringSlot(&m_pcIcon, pFrom->GetIconPath());
        *(LightBlock*)&m_fWeight = *(LightBlock*)&p->m_fWeight;
        SetFlag400((pFrom->m_uiObjectFlags >> 10) & 1);
        if (!GetSharedStrings()) {
            free(m_pScript);
            free(m_pSound);
        }
        if (!pFrom->GetSharedStrings()) {
            const char* pcScript = (const char*)pFrom->GetScript();
            if (pcScript && strlen(pcScript)) {
                char* pcCopy = (char*)malloc(strlen(pcScript) + 1);
                strcpy(pcCopy, pcScript);
                m_pScript = (Script*)pcCopy;
            } else {
                m_pScript = 0;
            }
            const char* pcSound = (const char*)pFrom->GetSound();
            if (pcSound && strlen(pcSound)) {
                char* pcCopy = (char*)malloc(strlen(pcSound) + 1);
                strcpy(pcCopy, pcSound);
                m_pSound = (Sound*)pcCopy;
            } else {
                m_pSound = 0;
            }
        } else {
            m_pScript = pFrom->GetScript();
            m_pSound = pFrom->GetSound();
        }
        SetSharedStrings(pFrom->GetSharedStrings());
    }
}
