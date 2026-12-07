// TES3::Clothing: construction, destruction and the slot name.
#include <stdlib.h>
#include <string.h>
#include <game/clothing.h>
#include <game/util.h>
#include <game/record_script.h>
#include <game/record_links.h>

Clothing::Clothing() {
    m_pcModel = 0;
    m_pcName = 0;
    m_pScript = 0;
    m_pcIcon = 0;
    TES3_SetStringSlot(&m_pcModel, 0);
    TES3_SetStringSlot(&m_pcName, 0);
    m_pScript = 0;
    TES3_SetStringSlot(&m_pcIcon, 0);
    memset(m_akParts, 0, sizeof(m_akParts));
    for (int i = 0; i < 7; i++) m_akParts[i].m_cPart = -1;
    memset(&m_cSlot, 0, 12);   // slot, weight, value, capacity
    m_kObjectType.m_iType = 0x544F4C43;   // CLOT
    m_pEnchantment = 0;
    SetSharedStrings(true);
}

// The parts and the enchantment hold ids until resolved.
Clothing::~Clothing() {
    if (!GetSharedStrings()) {
        if (m_pEnchantment) free(m_pEnchantment);
        for (int i = 0; i < 7; i++) {
            if (m_akParts[i].m_pMale) free(m_akParts[i].m_pMale);
            m_akParts[i].m_pMale = 0;
            if (m_akParts[i].m_pFemale) free(m_akParts[i].m_pFemale);
            m_akParts[i].m_pFemale = 0;
        }
    }
    TES3_SetStringSlot(&m_pcModel, 0);
    TES3_SetStringSlot(&m_pcName, 0);
    TES3_SetStringSlot(&m_pcIcon, 0);
    if (!GetSharedStrings() && m_pScript) free(m_pScript);
}

const char* Clothing::GetSlotName() { return g_apcClothingSlotNames[m_cSlot]; }

// NOT MATCHING YET (0x004a2e60): same size; in the part loop the original points
// at the male slot, ours at the female slot (50 bytes). Tried: indexed and
// pointer loops, slot helpers and writing the loop in place.
void Clothing::ResolveInternalIDs(NonDynamicData* pData) {
    if (m_pEnchantment) {
        ResolveEnchantmentSlot(m_pEnchantment, pData, "Unable to locate Enchanting '%s'.");
        CheckEnchantmentSlot(m_pEnchantment, this);
    }
    ResolveWearableParts(m_akParts, pData);
    ResolveScriptSlot((char*&)m_pScript, this);
    SetSharedStrings(true);
}

struct ClothingBlock {
    int m_ai[3];
};

void Clothing::Copy(BaseObject* pFrom, int iUnused) {
    if (pFrom->m_kObjectType.Get() == 'TOLC') {
        Clothing* p = (Clothing*)pFrom;
        PhysicalObject::SetID(pFrom->GetObjectID());
        SetName(pFrom->GetName());
        SetModelPath(pFrom->GetModelPath());
        TES3_SetStringSlot(&m_pcIcon, pFrom->GetIconPath());
        *(ClothingBlock*)&m_cSlot = *(ClothingBlock*)&p->m_cSlot;
        CopyScriptSlot((char*&)m_pScript, this, pFrom);
        if (!GetSharedStrings()) {
            if (m_pEnchantment) {
                free(m_pEnchantment);
                m_pEnchantment = 0;
            }
            FreeWearableParts(m_akParts);
        }
        if (!pFrom->GetSharedStrings()) {
            if (pFrom->GetEnchantment()) {
                char* pcBuffer = g_kThreadSafeStringBuffer.Get();
                strcpy(pcBuffer, (const char*)pFrom->GetEnchantment());
                m_pEnchantment = (Enchantment*)malloc(strlen(pcBuffer) + 1);
                strcpy((char*)m_pEnchantment, pcBuffer);
            }
            for (int i = 0; i < 7; i++) {
                m_akParts[i].m_cPart = p->m_akParts[i].m_cPart;
                DuplicatePartSlot(m_akParts[i].m_pMale, (const char*)p->m_akParts[i].m_pMale);
                DuplicatePartSlot(m_akParts[i].m_pFemale, (const char*)p->m_akParts[i].m_pFemale);
            }
        } else {
            m_pEnchantment = pFrom->GetEnchantment();
            for (int i = 0; i < 7; i++) m_akParts[i] = p->m_akParts[i];
        }
        SetSharedStrings(pFrom->GetSharedStrings());
    }
}
