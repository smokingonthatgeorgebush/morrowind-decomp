// TES3::MagicInstanceController: finding a cast by its serial number.
#include <game/magic_instance.h>
#include <game/world_controller.h>
#include <game/ui.h>
#include <game/mobile.h>
#include <game/spell_effects.h>
#include <game/magic_effect.h>

MagicSourceInstance* MagicInstanceController::GetInstanceFromSerial(unsigned int uiSerial) {
    if (uiSerial) {
        std::map<unsigned int, MagicSourceInstance*>::iterator it = m_mapSerialToInstance.find(uiSerial);
        if (it != m_mapSerialToInstance.end()) return it->second;
    }
    return 0;
}

void MagicSourceInstance::OnAbsorbedMagic(MobileActor* pMobile) {
    int iCost = 0;
    if (m_kSourceCombo.m_ucSourceType == MAGIC_SOURCE_SPELL) iCost = m_kSourceCombo.m_pSpell->m_usMagickaCost;
    if (m_kSourceCombo.m_ucSourceType == MAGIC_SOURCE_ENCHANTMENT) iCost = m_kSourceCombo.m_pEnchantment->m_usChargeCost;
    pMobile->m_kMagicka.ModCurrentWithCaps((float)iCost, true, true, false);
    if (pMobile == g_pWorldController->GetMobilePlayer()) {
        float fBase = pMobile->m_kMagicka.GetBase();
        float fCurrent = pMobile->m_kMagicka.GetCurrent();
        UI_UpdateFillBar(g_idMenuStat_magic_fillbar, fCurrent, fBase);
    }
}

// NOT MATCHING YET (0x00455610): 217 bytes against 170. The original calls
// both tree finds out of line: the multimap's (0x004571e0, which this form
// matches) and the serial map's (0x00456290). Ours inlines the serial map's
// find and calls lower_bound (0x004572e0) inside it; with plain field reads
// instead of GetSourceCombo() it inlines that too and calls _Lbound. A
// one-line static inline wrapper around the find and file-local getters for
// the source type and spell did not push it out. The original also skips
// the first matching entry (the loop increments before its first test).
void MagicInstanceController::InterruptCasting(Reference* pCaster) {
    std::multimap<Reference*, unsigned int>::iterator it = m_mapReferenceToSerial.find(pCaster);
    if (it == m_mapReferenceToSerial.end()) return;
    for (++it; it != m_mapReferenceToSerial.end(); ++it) {
        if (pCaster != it->first) continue;
        std::map<unsigned int, MagicSourceInstance*>::iterator itSource = m_mapSerialToInstance.find(it->second);
        if (itSource == m_mapSerialToInstance.end()) continue;
        MagicSourceInstance* pSource = itSource->second;
        if (pSource->m_kStateBlock.m_iState == 0 && pSource->GetSourceCombo()->m_ucSourceType == MAGIC_SOURCE_SPELL) {
            signed char cCastType = pSource->GetSourceCombo()->m_pSpell->m_cCastType;
            if (cCastType <= SPELL_CAST_SPELL || cCastType > SPELL_CAST_CURSE) {
                pSource->m_kStateBlock.m_iState = MAGIC_EFFECT_STATE_ENDING;
            }
        }
    }
}

// NOT MATCHING YET (0x00454ec0): 195 bytes against 197; the calls and the
// loop shape match. The original keeps the first find's result in the
// pActor argument slot and reads it from there (mov eax,[esp+0x20]); ours
// puts it in a local and reads it through the returned pointer. Getting the
// first find out of line took the duplicated lookup before the loop and the
// inline GetStateBlock(). Tried: the iterator declared first and assigned,
// scoped in a block, a for loop, and a separate iterator for the loop.
void MagicInstanceController::RetireMagicCastedByActor(Reference* pActor) {
    unsigned int uiSerial = GetSerialForReference(pActor, 0);
    if (!uiSerial) return;
    std::map<unsigned int, MagicSourceInstance*>::iterator it = m_mapSerialToInstance.find(uiSerial);
    if (it == m_mapSerialToInstance.end()) return;
    MagicSourceInstance* pSource = it->second;
    while (pSource) {
        pSource->Retire();
        pSource->GetStateBlock()->m_iState = MAGIC_EFFECT_STATE_ENDING;
        pSource->Process(0.0f);
        RetireMagicBySerial(pSource->m_uiSerialNumber);
        unsigned int uiNext = GetSerialForReference(pActor, 0);
        if (!uiNext) return;
        it = m_mapSerialToInstance.find(uiNext);
        if (it == m_mapSerialToInstance.end()) return;
        pSource = it->second;
    }
}

// NiTMapBase's GetFirstPos: the first item in the table.
static inline NiTMapItem<Reference*, MagicEffectInstance>* GetFirstItem(NiTMapBase<Reference*, MagicEffectInstance>* pMap) {
    for (unsigned int i = 0; i < pMap->m_uiHashSize; i++) {
        if (pMap->m_ppkHashTable[i]) return pMap->m_ppkHashTable[i];
    }
    return 0;
}

// NiTMapBase's GetNext: copies the item's value and steps to the next item.
static inline void GetNextItem(NiTMapBase<Reference*, MagicEffectInstance>* pMap, NiTMapItem<Reference*, MagicEffectInstance>*& pItem, MagicEffectInstance& kValue) {
    kValue = pItem->m_val;
    if (pItem->m_pkNext) {
        pItem = pItem->m_pkNext;
        return;
    }
    for (unsigned int i = pMap->KeyToHashIndex(pItem->m_key) + 1; i < pMap->m_uiHashSize; i++) {
        if (pMap->m_ppkHashTable[i]) {
            pItem = pMap->m_ppkHashTable[i];
            return;
        }
    }
    pItem = 0;
}

// NOT MATCHING YET (0x00518380): 184 bytes against 208. Everything from the
// first-item scan to the flag test matches. The original returns a zeroed
// edx variable (its own epilogue) for an index out of range and for an empty
// table, and a literal 0 when the scan finds nothing or the effect has no
// magnitude; ours sends all four to one return 0. Tried: early returns, the
// result variable around the in-range block, a while loop over the item, and
// the first-item helper with a break instead of returns.
int MagicSourceInstance::GetMagnitudeForIndex(int iIndex) {
    int iMagnitude = 0;
    if (iIndex >= 0 && iIndex < 8) {
        NiTMapBase<Reference*, MagicEffectInstance>* pMap = &m_aEffects[iIndex];
        NiTMapItem<Reference*, MagicEffectInstance>* pItem = GetFirstItem(pMap);
        if (pItem) {
            MagicEffectInstance kInstance;
            GetNextItem(pMap, pItem, kInstance);
            if (!(g_auiEffectFlags[GetSourceCombo()->GetSourceEffects()[iIndex].m_sEffectID] & EFFECT_FLAG_NO_MAGNITUDE)) {
                return kInstance.m_iMagnitude;
            }
        }
        return 0;
    }
    return iMagnitude;
}
