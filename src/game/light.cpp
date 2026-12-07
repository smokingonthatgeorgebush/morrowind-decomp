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
    m_kObjectType.m_iType = 0x4847494C;   // LIGH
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
