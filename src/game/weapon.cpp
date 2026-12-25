// TES3::Weapon: construction and destruction.
#include <stdlib.h>
#include <string.h>
#include <game/util.h>
#include <game/weapon.h>
#include <game/record_script.h>
#include <game/record_links.h>
#include <windows.h>
#include <game/tes3_file.h>
#include <game/script.h>
#include <game/debug.h>
#include <game/string_buffer.h>
#include <game/magic.h>
#include <game/data_handler.h>
#include <game/magic_effect.h>
#include <game/object_type.h>

Weapon::Weapon() {
    m_pcModel = 0;
    m_pcName = 0;
    m_pScript = 0;
    m_pcIcon = 0;
    TES3_SetStringSlot(&m_pcModel, 0);
    TES3_SetStringSlot(&m_pcName, 0);
    m_pScript = 0;
    TES3_SetStringSlot(&m_pcIcon, 0);
    memset(&m_fWeight, 0, 0x20);   // weight to the material flags
    m_kObjectType.m_iType = OBJECT_TYPE_WEAPON;
    m_pEnchantment = 0;
    SetSharedStrings(true);
}

Weapon::~Weapon() {
    if (!GetSharedStrings() && m_pEnchantment) free(m_pEnchantment);
    TES3_SetStringSlot(&m_pcModel, 0);
    TES3_SetStringSlot(&m_pcName, 0);
    TES3_SetStringSlot(&m_pcIcon, 0);
    if (!GetSharedStrings() && m_pScript) free(m_pScript);
}

// Ammunition (weapon types 11 and up) cannot carry a script.
static inline void ResolveWeaponScript(Weapon* pWeapon) {
    const char* pcScript = (const char*)pWeapon->m_pScript;
    if (pcScript) {
        pWeapon->m_pScript = g_pDataHandler->m_pNonDynamicData->FindScriptByName(pcScript);
        if (!pWeapon->m_pScript) {
            ReportWarning("Unable to find script '%s' on object '%s'.", pcScript, pWeapon->GetObjectID());
        } else if (pWeapon->m_cWeaponType >= 11) {
            ReportWarning("Script '%s' is not allowed on Ammo '%s'.", pcScript, pWeapon->GetObjectID());
            pWeapon->m_pScript = 0;
        }
        free((void*)pcScript);
    }
}

void Weapon::ResolveInternalIDs(NonDynamicData* pData) {
    if (m_pEnchantment) {
        ResolveEnchantmentSlot(m_pEnchantment, pData, "Unable to locate Enchanting '%s'.");
        CheckEnchantmentSlot(m_pEnchantment, this);
    }
    ResolveWeaponScript(this);
    SetSharedStrings(true);
}

// The values from +0x54 to the enchantment, assigned as one block.
struct WeaponBlock {
    int m_ai[8];
};

void Weapon::Copy(BaseObject* pFrom, int iUnused) {
    int iType = pFrom->m_kObjectType.Get();
    if (iType == 'OMMA' || iType == 'PAEW') {
        Weapon* p = (Weapon*)pFrom;
        PhysicalObject::SetID(pFrom->GetObjectID());
        SetName(pFrom->GetName());
        SetModelPath(pFrom->GetModelPath());
        TES3_SetStringSlot(&m_pcIcon, pFrom->GetIconPath());
        *(WeaponBlock*)&m_fWeight = *(WeaponBlock*)&p->m_fWeight;
        CopyScriptSlot((char*&)m_pScript, this, pFrom);
        CopyEnchantmentSlot(m_pEnchantment, this, pFrom);
        m_kObjectType.Set(pFrom->m_kObjectType.Get());
        SetFlag400((pFrom->m_uiObjectFlags >> 10) & 1);
        SetSharedStrings(pFrom->GetSharedStrings());
    }
}

// Ammunition is held as its own object type but saved as a weapon record.
bool Weapon::SaveRecordSpecific(TES3File* pFile) {
    if (m_cWeaponType >= 12) m_kObjectType.m_iType = 'PAEW';
    WriteFileHeader(pFile);
    pFile->WriteChunkData('EMAN', PhysicalObject::GetObjectID(), lstrlenA(PhysicalObject::GetObjectID()) + 1);
    pFile->WriteChunkData('LDOM', GetModelPath(), lstrlenA(GetModelPath()) + 1);
    if (strlen(GetName())) pFile->WriteChunkData('MANF', GetName(), lstrlenA(GetName()) + 1);
    pFile->WriteChunkData('TDPW', &m_fWeight, 32);
    if (m_pScript) pFile->WriteChunkData('IRCS', m_pScript->GetObjectID(), lstrlenA(m_pScript->GetObjectID()) + 1);
    if (GetIconPath()[0] && _stricmp("Inventory Image", GetIconPath())) pFile->WriteChunkData('XETI', GetIconPath(), lstrlenA(GetIconPath()) + 1);
    if (m_pEnchantment) pFile->WriteChunkData('MANE', m_pEnchantment->GetObjectID(), strlen(m_pEnchantment->GetObjectID()) + 1);
    pFile->EndRecord();
    if (m_cWeaponType >= 12) m_kObjectType.m_iType = 'OMMA';
    return true;
}

// The 56-byte WPDT of older files, one value to a dword.
struct OldWeaponData {
    float m_fWeight;
    int m_iValue;
    int m_iWeaponType;
    int m_iMaxCondition;
    float m_fSpeed;
    float m_fReach;
    int m_iEnchantCapacity;
    int m_iChopMin;
    int m_iChopMax;
    int m_iSlashMin;
    int m_iSlashMax;
    int m_iThrustMin;
    int m_iThrustMax;
    int m_iMaterialFlags;
};

bool Weapon::LoadObjectSpecific(TES3File* pFile) {
    if (pFile->GetFirstSubrecord() != 'PAEW') return false;
    char* pcBuffer = g_kThreadSafeStringBuffer.Get();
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
        case 'TDPW': {
            switch (pFile->m_kCurrentChunkHeader.m_uiSize) {
            default:
                ReportWarning("Unrecognized TES3ObjectWEAP WPDT_ID data struct in file '%s'!\r\n", pFile->m_szFileName);
                break;
            case 56: {
                OldWeaponData kOld;
                pFile->ReadChunkData(&kOld, sizeof(kOld));
                m_fWeight = kOld.m_fWeight;
                m_iValue = kOld.m_iValue;
                m_cWeaponType = kOld.m_iWeaponType;
                m_usMaxCondition = kOld.m_iMaxCondition;
                m_fSpeed = kOld.m_fSpeed;
                m_fReach = kOld.m_fReach;
                m_usEnchantCapacity = kOld.m_iEnchantCapacity;
                m_ucChopMin = kOld.m_iChopMin;
                m_ucChopMax = kOld.m_iChopMax;
                m_ucSlashMin = kOld.m_iSlashMin;
                m_ucSlashMax = kOld.m_iSlashMax;
                m_ucThrustMin = kOld.m_iThrustMin;
                m_ucThrustMax = kOld.m_iThrustMax;
                m_ucMaterialFlags = kOld.m_iMaterialFlags;
                break;
            }
            case 32:
                pFile->ReadChunkData(&m_fWeight, 0);
                break;
            }
            if (m_cWeaponType >= 14) {
                ReportWarning("Weapon \"%s\" type is wrong. It is being forced to a ShortBladeOneHand.\r\n", PhysicalObject::GetObjectID());
                m_cWeaponType = 0;
            }
            if (m_cWeaponType >= 12) m_kObjectType.m_iType = 'OMMA';
            break;
        }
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

int Weapon::GetAmmoType() {
    int iType = -1;
    switch (m_cWeaponType) {
    case 11:
        iType = 11;
        break;
    case 10:
        iType = 13;
        break;
    case 9:
        iType = 12;
        break;
    }
    return iType;
}

// The object is some magic effect's bolt.
bool Object::IsMagicBoltObject() {
    for (int i = 0; i < 143; i++) {
        if ((void*)this == g_pDataHandler->m_pNonDynamicData->GetMagicEffect(i)->GetBoltEffect()) return true;
    }
    return false;
}
