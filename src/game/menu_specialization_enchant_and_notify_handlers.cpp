// The specialization pick, the enchant success roll, the map name notice, the
// skill increase message and the magic menu's selection. Function names are
// working names.
#include <stdio.h>
#include <string.h>
#include <game/game.h>
#include <game/class.h>
#include <game/data_handler.h>
#include <game/magic.h>
#include <game/magic_effect.h>
#include <game/mobile.h>
#include <game/string_buffer.h>
#include <game/ui.h>
#include <game/util.h>
#include <game/world_controller.h>

extern UI_ID g_idMenuCreateClass;               // 0x007d3288
extern UI_ID g_idMenuCreateClass_Class;         // 0x007d32a4
extern UI_ID g_idMenuCreateClass_Special;       // 0x007d31a8
extern UI_ID g_idMenuSpecialization;            // 0x007d6878
extern UI_ID g_idMenuSpecialization_Special;    // 0x007d6844
extern UI_ID g_idMenuSpecialization_Number;     // 0x007d67f0

bool UI_PickSpecialization(Element* pTarget, int iA, int iB, int iC, Element* pSource) {   // 0x0061f890
    if (pTarget) {
        Element* pClass = UI_FindMenu(g_idMenuCreateClass);
        Element* pList = UI_FindMenu(g_idMenuSpecialization);
        if (pClass && pList) {
            PropertyKey kText = *(PropertyKey*)&g_idMenuSpecialization_Special;
            Element* pText = (Element*)pList->GetProperty(kText, 8, 0, 0).m_pPointer;
            if (pText) {
                PropertyKey kData;
                kData.m_id = g_idMenuCreateClass_Class;
                Class* pData = (Class*)pClass->GetProperty(kData, 8, 0, 0).m_pPointer;
                pClass->TimingUpdate();
                pText->SetText(pSource->GetText());
                PropertyKey kNumber = *(PropertyKey*)&g_idMenuSpecialization_Number;
                int iNumber = pSource->GetProperty(kNumber, 1, 0, 0).m_iInteger;
                pText->SetProperty((Property)(unsigned short)g_idMenuCreateClass_Special, iNumber, 1);
                PropertyKey kAgain = *(PropertyKey*)&g_idMenuSpecialization_Number;
                pData->m_iSpecialization = pSource->GetProperty(kAgain, 1, 0, 0).m_iInteger;
                pClass->PerformLayout(1);
                Element* pOpen = UI_FindMenu(g_idMenuSpecialization);
                if (pOpen) delete pOpen;
            }
        }
    }
    return true;
}

extern bool g_bUnknown7D36F0;                   // 0x007d36f0
extern UI_ID g_idMenuEnchantment;               // 0x007d36bc
extern UI_ID g_idMenuEnchantment_casttype;      // 0x007d35e4
int TES3_Rand(unsigned int uiSeed);         // 0x0047b3b0
struct FatigueHolder {
    float GetFatigueTerm();                     // 0x00527610: working name
};

bool UI_RollEnchantSuccess(float fCost) {       // 0x005c6280
    if (g_bUnknown7D36F0) return true;
    int iLuck = (int)(g_pWorldController->GetMobilePlayer()->m_akAttributes[7].GetCurrent() * 0.1f);
    int iIntelligence = (int)(g_pWorldController->GetMobilePlayer()->m_akAttributes[1].GetCurrent() * -0.2f);
    int iChance = (int)fCost - iIntelligence + iLuck;
    iChance = (int)(((FatigueHolder*)g_pWorldController->GetMobilePlayer())->GetFatigueTerm() * iChance);
    Element* pMenu = UI_FindMenu(g_idMenuEnchantment);
    PropertyKey kType = *(PropertyKey*)&g_idMenuEnchantment_casttype;
    Element* pType = (Element*)pMenu->GetProperty(kType, 8, 0, 0).m_pPointer;
    PropertyKey kValue = *(PropertyKey*)&g_idMenuEnchantment_casttype;
    if (pType->GetProperty(kValue, 1, 0, 0).m_iInteger == 3) {
        iChance = (int)(g_pWorldController->GetFloatGameSetting(0x454) * iChance);
    }
    int iRoll = TES3_Rand(0) % 100;
    if (iRoll < iChance) return true;
    return false;
}

extern UI_ID g_idMenuMulti;                     // 0x007d4ab0
extern UI_ID g_idMenuMulti_map_notify;          // 0x007d4abc
extern UI_ID g_idMenuMulti_map_timer;           // 0x007d4ae6
struct DeferredCall {
    Element* m_pElement;
    void (*m_pfnHandler)();
    int m_iUnused;                              // left unset
};
struct CallSink {
    void Push(DeferredCall kCall);              // 0x0058e560
    void Remove(DeferredCall kCall);            // 0x0058e7d0
};
void __cdecl UI_MapNoticeTimer();                    // 0x005f56d0

void UI_ShowMapName(const char* pcName) {       // 0x005f5280
    Element* pMenu = UI_FindMenu(g_idMenuMulti);
    if (pMenu) {
        pMenu->TimingUpdate();
        Element* pText = pMenu->Get58(g_idMenuMulti_map_notify);
        if (pcName && *pcName && strcmp(pcName, pText->GetText())) {
            pText->SetFlag57F2(1);
            pText->SetText(pcName);
            DeferredCall kCall;
            kCall.m_pElement = pMenu;
            kCall.m_pfnHandler = UI_MapNoticeTimer;
            ((CallSink*)g_pWorldController->m_pMenuController->m_pMenuInputController)->Remove(kCall);
            ((CallSink*)g_pWorldController->m_pMenuController->m_pMenuInputController)->Push(kCall);
            PropertyValue kSeconds;
            kSeconds.m_fFloat = 4.0f;
            pMenu->SetProperty((Property)(unsigned short)g_idMenuMulti_map_timer, kSeconds, 2);
        } else {
            pText->SetFlag57F2(0);
        }
    }
}

extern const char* g_apcSkillIconNames[];       // 0x007bb158
extern char g_cSkillIconPath[];                 // 0x007d6dbc
int __cdecl ResolveAssetPath(const char* pcPath, char* pcResolved);   // 0x0047a960

static inline const char* GetSkillIconPath(int iSkill) {
    char cPath[0x100];
    sprintf(cPath, "%s\\k\\%s", "Icons", g_apcSkillIconNames[iSkill]);
    if (!ResolveAssetPath(cPath, g_cSkillIconPath)) {
        sprintf(g_cSkillIconPath, "%s\\Default Icon.tga", "Icons");
    }
    return g_cSkillIconPath;
}

void UI_ShowSkillIncrease(int iSkill, char* pcMessage) {   // 0x00629fc0
    int iValue = (int)g_pWorldController->GetMobilePlayer()->GetSkillValue(iSkill);
    if (!pcMessage) {
        pcMessage = g_kThreadSafeStringBuffer.Get();
        sprintf(pcMessage, (const char*)g_pWorldController->GetGameSettingValue(0x224),
            (const char*)g_pWorldController->GetGameSettingValue(iSkill + 0x380), iValue);
    }
    if (ResolveAssetPath(GetSkillIconPath(iSkill), 0)) {
        UI_ShowMessageBox(pcMessage, GetSkillIconPath(iSkill), true);
    } else {
        UI_ShowMessageBox(pcMessage, 0, true);
    }
}

extern UI_ID g_idMenuMagic;                     // 0x007d431e


static inline unsigned char IsAlwaysSucceeds(const Spell* pSpell) {
    return (pSpell->m_usSpellFlags >> 2) & 1;
}

bool UI_SelectMagicSpell(Spell* pSpell) {       // 0x005e4200
    Element* pMenu = UI_FindMenu(g_idMenuMagic);
    if (pMenu) {
        pMenu->TimingUpdate();
        const char* pcName = pSpell->GetName();
        pMenu->SetText(pcName);
        if (UI_FindMenu(g_idMenuMulti)) {
            NonDynamicData* pData = g_pDataHandler->m_pNonDynamicData;
            MagicEffect* pEffect = pData->GetMagicEffect(pSpell->m_akEffects[0].m_sEffectID);
            UI_SetHudMagicText(pEffect->m_szIcon, pcName, (int)pSpell);
            if (IsAlwaysSucceeds(pSpell)) {
                UI_UpdateCurrentMagicFillBar(100, 100, 0.5f, 1.0f, 0.5f);
            } else {
                int iChance = FloatToInt(pSpell->CalculateCastChance(g_pWorldController->GetMobilePlayer(), false, 0));
                UI_UpdateCurrentMagicFillBar(iChance, 100, 0.5f, 1.0f, 0.5f);
            }
        }
        return true;
    }
    return false;
}
