// TES3::MagicInstanceController: finding a cast by its serial number.
#include <game/magic_instance.h>
#include <game/world_controller.h>
#include <game/ui.h>
#include <game/mobile.h>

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
