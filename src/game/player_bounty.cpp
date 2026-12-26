// PlayerBounty: what the player's crimes cost.
#include <game/player_bounty.h>
#include <game/ui.h>
#include <game/world_controller.h>

void UI_UpdateStatBounty();   // 0x00629110

void PlayerBounty::RecordCrime(const std::string& kCrime, int iCount, int iValue) {
    std::string kName = kCrime;
    int iTimes = m_pData->GetValue(kName) + iCount;
    m_pData->SetValue(kName, iTimes);
    AddBountyForCrime(kName, iValue);
}

void PlayerBounty::ModBountyValue(int iDelta) {
    int iBounty = m_pData->GetValue("bounty") + iDelta;
    if (iBounty < 0) iBounty = 0;
    m_pData->SetValue("bounty", iBounty);
    if (iDelta > 0) UI_ShowMessageBox((const char*)g_pWorldController->GetGameSettingValue(GMST_sCrimeMessage), 0, true);
    UI_UpdateStatBounty();
}

void PlayerBounty::SetBountyValue(int iValue) { m_pData->SetValue("bounty", iValue); }

void PlayerBounty::AddBountyForCrime(std::string& kCrime, int iValue) {
    int iBounty = 0;
    if (kCrime == "killing") iBounty = g_pWorldController->GetGameSettingValue(GMST_iCrimeKilling);
    else if (kCrime == "attack") iBounty = g_pWorldController->GetGameSettingValue(GMST_iCrimeAttack);
    else if (kCrime == "pickpocket") iBounty = g_pWorldController->GetGameSettingValue(GMST_iCrimePickPocket);
    else if (kCrime == "trespass") iBounty = g_pWorldController->GetGameSettingValue(GMST_iCrimeTresspass);
    else if (kCrime == "theft") iBounty = (int)(iValue ? iValue * g_pWorldController->GetFloatGameSetting(GMST_fCrimeStealing) : 0.0f);
    else if (kCrime == "werewolf") iBounty = g_pWorldController->GetGameSettingValue(GMST_iWereWolfBounty);
    ModBountyValue(iBounty);
}

PlayerBounty::~PlayerBounty() {   // 0x0055ba30
    delete m_pData;
}
