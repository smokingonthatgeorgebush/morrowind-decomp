// Ending a magic source's effects.
#include <game/magic_instance.h>
#include <game/data_handler.h>
#include <game/debug.h>
#include <game/mobile.h>
#include <game/reference.h>
#include <game/vfx_manager.h>
#include <game/world_controller.h>
#include <game/spell_effects.h>
#include <game/static.h>

typedef NiTMapBase<Reference*, MagicEffectInstance> EffectMap;
typedef NiTMapItem<Reference*, MagicEffectInstance> EffectMapItem;

// NiTMapBase's GetFirstPos: the first item in the table.
static inline EffectMapItem* GetFirstItem(EffectMap* pMap) {
    for (unsigned int i = 0; i < pMap->m_uiHashSize; i++) {
        if (pMap->m_ppkHashTable[i]) return pMap->m_ppkHashTable[i];
    }
    return 0;
}

// NiTMapBase's GetNext: copies the item's key and value and steps to the
// next item.
static inline void GetNextItem(EffectMap* pMap, EffectMapItem*& pItem, Reference*& pKey, MagicEffectInstance& kValue) {
    pKey = pItem->m_key;
    kValue = pItem->m_val;
    if (pItem->m_pkNext) {
        pItem = pItem->m_pkNext;
        return;
    }
    for (unsigned int i = pMap->KeyToHashIndex(pItem->m_key) + 1; i < pMap->m_uiHashSize; i++) {
        EffectMapItem* pNext = pMap->m_ppkHashTable[i];
        if (pNext) {
            pItem = pNext;
            return;
        }
    }
    pItem = 0;
}

// Every effect instance on every target goes to the ending state.
void MagicSourceInstance::Retire() {
    for (int iIndex = 0; iIndex < 8; iIndex++) {
        EffectMap* pMap = &m_aEffects[iIndex];
        EffectMapItem* pItem = GetFirstItem(&m_aEffects[iIndex]);
        while (pItem) {
            Reference* pTarget;
            MagicEffectInstance kInstance;
            GetNextItem(pMap, pItem, pTarget, kInstance);
            kInstance.m_iState = MAGIC_EFFECT_STATE_ENDING;
            pMap->SetAt(pTarget, kInstance);
        }
    }
}

// The effect instances on pReference end: the actor's active effect list and
// the visual effects let go of this source.
void MagicSourceInstance::RetireEffectsOnReference(Reference* pReference) {
    for (int iIndex = 0; iIndex < 8; iIndex++) {
        EffectMap* pMap = &m_aEffects[iIndex];
        EffectMapItem* pItem = GetFirstItem(&m_aEffects[iIndex]);
        while (pItem) {
            Reference* pTarget;
            MagicEffectInstance kInstance;
            GetNextItem(pMap, pItem, pTarget, kInstance);
            if (kInstance.m_pTarget == pReference) {
                MobileActor* pMobile = (MobileActor*)kInstance.m_pTarget->GetAttachedMobileObject();
                if (pMobile && pMobile->IsActor()) pMobile->m_kActiveMagicEffects.RemoveBySerial(m_uiSerialNumber, iIndex);
                g_pWorldController->m_pVFXManager->RemoveForSerialForReference(m_uiSerialNumber, pReference);
                kInstance.m_iState = MAGIC_EFFECT_STATE_ENDING;
                pMap->SetAt(pTarget, kInstance);
            }
        }
    }
}

class NiAVObject;
// Sets or clears flag 0x10 of every NiBSAnimationNode under pObject. Working
// name.
void NiSetAnimationNodesFlag10(NiAVObject* pObject, bool bSet);   // 0x006f21d0

void LoadMagicVFX() {
    g_pVFXHands = (Static*)g_pDataHandler->m_pNonDynamicData->ResolveObject("VFX_Hands");
    if (!g_pVFXHands) ReportWarning("'VFX_Hands' object is not defined. No trailing magic effects will be used.");
    else NiSetAnimationNodesFlag10((NiAVObject*)g_pVFXHands->m_spSceneNode, true);
    g_pVFXSoulTrap = (Static*)g_pDataHandler->m_pNonDynamicData->ResolveObject("VFX_Soul_Trap");
    if (!g_pVFXSoulTrap) ReportWarning("'VFX_Soul_Trap' object is not defined. No Soul Trap success effect will be used.");
    g_pVFXSummonStart = (Static*)g_pDataHandler->m_pNonDynamicData->ResolveObject("VFX_Summon_Start");
    if (!g_pVFXSummonStart) ReportWarning("'VFX_Summon_Start' object is not defined. No visual will be displayed at the beginning of a Soul Trap spell.");
    g_pVFXSummonEnd = (Static*)g_pDataHandler->m_pNonDynamicData->ResolveObject("VFX_Summon_End");
    if (!g_pVFXSummonEnd) ReportWarning("'VFX_Summon_End' object is not defined. No visual will be displayed at the end of a Soul Trap spell.");
    g_pVFXReflect = (Static*)g_pDataHandler->m_pNonDynamicData->ResolveObject("VFX_Reflect");
    if (!g_pVFXReflect) ReportWarning("'VFX_Reflect' object is not defined. No visual will be displayed when a spell is reflected.");
    g_pVFXAbsorb = (Static*)g_pDataHandler->m_pNonDynamicData->ResolveObject("VFX_Absorb");
    if (!g_pVFXAbsorb) ReportWarning("'VFX_Absorb' object is not defined. No visual will be displayed when a spell is absorbed.");
}
