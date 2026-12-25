// Rolling one repair attempt from the repair menu. Function names are working
// names.
#include <game/mobile.h>
#include <game/ui.h>
#include <game/util.h>
#include <game/world_controller.h>

extern UI_ID g_idMenuRepair;                        // 0x007d596c
extern UI_ID g_idMenuRepair_Object;                 // 0x007d5980

int __cdecl UI_RollRepair() {   // 0x0060ecd0
    Element* pMenu = UI_FindMenu(g_idMenuRepair);
    int iAmount = 0;
    if (pMenu) {
    float fArmorer = g_pWorldController->GetMobilePlayer()->GetSkillValue(1);
    float fLuck = g_pWorldController->GetMobilePlayer()->m_akAttributes[7].GetCurrent();
    fLuck *= 0.1f;
    float fStrength = g_pWorldController->GetMobilePlayer()->m_akAttributes[0].GetCurrent();
    fStrength *= 0.1f;
    float fSum = fStrength + fLuck + fArmorer;
    float fChance = fSum / g_pWorldController->GetMobilePlayer()->GetFatigueTerm();
    float fRoll = (float)(TES3_Rand(0) % 100);
    if (fRoll < fChance) {
        PropertyKey kObject = *(PropertyKey*)&g_idMenuRepair_Object;
        BaseObject* pItem = (BaseObject*)pMenu->GetProperty(kObject, 8, 0, 0).m_pPointer;
        if (pItem) {
            float fMultiplier = g_pWorldController->GetFloatGameSetting(GMST_fRepairAmountMult);
            iAmount = (int)(pItem->GetQuality() * fMultiplier * fRoll);
        }
        if (iAmount < 1) {
            iAmount = 1;
        }
    } else {
        iAmount = -1;
    }
    }
    return iAmount;
}
