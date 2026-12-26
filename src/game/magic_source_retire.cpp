// Ending a magic source's effects.
#include <game/magic_effect_map.h>
#include <game/data_handler.h>
#include <game/debug.h>
#include <game/mobile.h>
#include <game/reference.h>
#include <game/vfx_manager.h>
#include <game/world_controller.h>
#include <game/sound.h>
#include <game/spell_effects.h>
#include <game/static.h>

// Every effect instance on every target goes to the ending state.
void MagicSourceInstance::Retire() {
    for (int iIndex = 0; iIndex < 8; iIndex++) {
        MagicEffectMap* pMap = &m_aEffects[iIndex];
        MagicEffectMap::Item* pItem = GetFirstItem(&m_aEffects[iIndex]);
        while (pItem) {
            const char* pcTargetID;
            MagicEffectInstance kInstance;
            GetNextItem(pMap, pItem, pcTargetID, kInstance);
            kInstance.m_iState = MAGIC_EFFECT_STATE_ENDING;
            pMap->SetAt(pcTargetID, kInstance);
        }
    }
}

// The effect instances on pReference end: the actor's active effect list and
// the visual effects let go of this source.
void MagicSourceInstance::RetireEffectsOnReference(Reference* pReference) {
    for (int iIndex = 0; iIndex < 8; iIndex++) {
        MagicEffectMap* pMap = &m_aEffects[iIndex];
        MagicEffectMap::Item* pItem = GetFirstItem(&m_aEffects[iIndex]);
        while (pItem) {
            const char* pcTargetID;
            MagicEffectInstance kInstance;
            GetNextItem(pMap, pItem, pcTargetID, kInstance);
            if (kInstance.m_pTarget == pReference) {
                MobileActor* pMobile = (MobileActor*)kInstance.m_pTarget->GetAttachedMobileObject();
                if (pMobile && pMobile->IsActor()) pMobile->m_kActiveMagicEffects.RemoveBySerial(m_uiSerialNumber, iIndex);
                g_pWorldController->m_pVFXManager->RemoveForSerialForReference(m_uiSerialNumber, pReference);
                kInstance.m_iState = MAGIC_EFFECT_STATE_ENDING;
                pMap->SetAt(pcTargetID, kInstance);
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

// The projectile's light and sounds end with it.
void MagicSourceInstance::ReleaseProjectile() {   // 0x00516d00
    if (m_pMagicProjectile && m_pMagicProjectile->m_pReference) m_pMagicProjectile->RemoveLight();
    for (int i = 0; i < 8; i++) {
        if (m_apSoundEffects[i]) {
            if (m_apSoundEffects[i]->IsPlaying()) m_apSoundEffects[i]->Stop();
            g_pDataHandler->RemoveSound(m_apSoundEffects[i], m_pMagicProjectile->m_pReference);
        }
        m_apSoundEffects[i] = 0;
    }
    m_pMagicProjectile = 0;
    if (m_kStateBlock.m_iState == MAGIC_EFFECT_STATE_CAST) m_kStateBlock.m_iState = MAGIC_EFFECT_STATE_RETIRED;
}
