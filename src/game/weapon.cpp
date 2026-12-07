// TES3::Weapon: construction and destruction.
#include <stdlib.h>
#include <string.h>
#include <game/util.h>
#include <game/weapon.h>
#include <game/record_script.h>
#include <game/record_links.h>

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
    m_kObjectType.m_iType = 0x50414557;   // WEAP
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
