// Catching a disease from someone.
#include <stdio.h>
#include <game/iterated_list.h>
#include <game/magic.h>
#include <game/magic_instance.h>
#include <game/mobile.h>
#include <game/reference.h>
#include <game/spell_list.h>
#include <game/string_buffer.h>
#include <game/ui.h>
#include <game/util.h>
#include <game/world_controller.h>

void UI_PrintConsoleLine(const char* pcText, bool bDefaultColour);   // 0x005b2c20

enum { CAST_TYPE_BLIGHT = 2, CAST_TYPE_DISEASE = 3 };
const short EFFECT_CORPRUS = 132;

static inline bool HasEffect(Spell* pSpell, short sEffectID) {
    for (int i = 0; i < 8; i++) {
        if (pSpell->m_akEffects[i].m_sEffectID == sEffectID) return true;
    }
    return false;
}

// Rolls once for every disease, blight disease and corprus spell of the
// carrier; the victim's resistance lowers the chance. pVictim 0 is the player,
// who is told about it.
void CheckDiseaseTransfer(MobileActor* pCarrier, MobileActor* pVictim) {   // 0x0056be30
    if (!pVictim) pVictim = (MobileActor*)g_pWorldController->GetMobilePlayer();
    if (pCarrier) {
        IteratedList::Node* pNode = pCarrier->GetCombatSpellList()->GetFirst();
        for (pCarrier->GetCombatSpellList(); pNode; pCarrier->GetCombatSpellList()) {
            Spell* pSpell = (Spell*)pNode->m_pData;
            if (pSpell->m_cCastType == CAST_TYPE_DISEASE || pSpell->m_cCastType == CAST_TYPE_BLIGHT || HasEffect(pSpell, EFFECT_CORPRUS)) {
                float fSusceptibility = 1.0f;
                if (pSpell->m_cCastType == CAST_TYPE_DISEASE)
                    fSusceptibility = 1.0f - pVictim->m_aiEffectAttributes[EFFECT_ATTRIBUTE_RESIST_COMMON_DISEASE] * 0.01f;
                if (pSpell->m_cCastType == CAST_TYPE_BLIGHT)
                    fSusceptibility = 1.0f - pVictim->m_aiEffectAttributes[EFFECT_ATTRIBUTE_RESIST_BLIGHT_DISEASE] * 0.01f;
                if (HasEffect(pSpell, EFFECT_CORPRUS))
                    fSusceptibility = 1.0f - pVictim->m_aiEffectAttributes[EFFECT_ATTRIBUTE_RESIST_CORPRUS] * 0.01f;
                int iRoll = TES3_Rand(0) % 10000;
                int iNeed = (int)(g_pWorldController->GetFloatGameSetting(GMST_fDiseaseXferChance) * fSusceptibility * 100.0f);
                if (g_pWorldController->m_pMenuController->m_uiGameplayFlags & GAMEPLAY_FLAG_SHOW_MAGIC_STATS) {
                    const char* pcAnswer = iRoll < iNeed ? "Yes" : "No";
                    char* pcText = g_kThreadSafeStringBuffer.Get();
                    sprintf(pcText, "Check Disease Transfer: Chance: %f Resist: %f Need: %d Roll: %d Transfer? %s",
                            g_pWorldController->GetFloatGameSetting(GMST_fDiseaseXferChance), fSusceptibility, iNeed, iRoll, pcAnswer);
                    UI_PrintConsoleLine(g_kThreadSafeStringBuffer.Get(), false);
                }
                if (iRoll < iNeed && !pVictim->GetSpellList()->ContainsObject(pSpell)) {
                    pVictim->GetSpellList()->AddByObject(pSpell);
                    MagicSourceCombo kSource;
                    kSource.SetSpell(pSpell);
                    g_pWorldController->m_pMagicInstanceController->ActivateEquippedMagic(pVictim->m_pReference, 0, &kSource);
                    if (pVictim == (MobileActor*)g_pWorldController->GetMobilePlayer()) {
                        char* pcText = g_kThreadSafeStringBuffer.Get();
                        sprintf(pcText, (const char*)g_pWorldController->GetGameSettingValue(GMST_sMagicContractDisease), pSpell->GetName());
                        UI_ShowMessageBox(pcText, 0, true);
                    }
                }
            }
            pNode = pCarrier->GetCombatSpellList()->GetNext();
        }
    }
}
