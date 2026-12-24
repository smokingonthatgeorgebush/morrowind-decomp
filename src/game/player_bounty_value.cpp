// PlayerBounty::GetValueByName, which the original has with the actors.
#include <game/player_bounty.h>

int PlayerBounty::GetValueByName(const char* pcName) {
    std::string kName(pcName);
    return m_pData->GetValue(kName);
}
