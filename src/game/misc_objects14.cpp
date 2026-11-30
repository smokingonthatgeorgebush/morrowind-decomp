// Event music, recharging items and magic instances by serial.
#include <map>
#include <mw/common.h>

class AudioController {
public:
    float GetMusicVolume();
    void ChangeMusicTrack(const char* pcPath, int iCrossfadeMs, float fVolume);
    void LoadMusic(const char* pcPath);
    void PlayMusic();
};

class ListNode {
public:
    char m_pad00[8];
    void* m_pData;   // +0x08
};
class StlList {
public:
    ListNode* FUN_0047e710();   // first
    ListNode* FUN_0047e720();   // next
    void FUN_0047e360(void* pData);   // add
};
struct RechargingItem {
    void* m_pEnchantment;   // +0x00
    void* m_pItem;          // +0x04
    void* m_pItemData;      // +0x08
};

class WorldController {
public:
    void PlayEventMusic(const char* pcPath, bool bCrossfade);
    void RechargerAddItem(void* pEnchantment, void* pItem, void* pItemData);
    float FUN_0040f950(int iIndex);   // a float setting by id
    char m_pad000[0x34];
    AudioController* m_pAudioController;   // +0x034
    char m_pad038[0x340 - 0x38];
    StlList* m_pRechargingItems;           // +0x340
    char m_pad344[0x350 - 0x344];
    int m_iMusicSituation;                 // +0x350
};

void WorldController::PlayEventMusic(const char* pcPath, bool bCrossfade) {
    if (m_pAudioController) {
        if (bCrossfade) {
            m_pAudioController->ChangeMusicTrack(pcPath, 1000, m_pAudioController->GetMusicVolume());
        } else {
            m_pAudioController->LoadMusic(pcPath);
            m_pAudioController->PlayMusic();
        }
        m_iMusicSituation = 2;
    }
}

void WorldController::RechargerAddItem(void* pEnchantment, void* pItem, void* pItemData) {
    for (ListNode* p = m_pRechargingItems->FUN_0047e710(); p; p = m_pRechargingItems->FUN_0047e720()) {
        RechargingItem* pRecharging = (RechargingItem*)p->m_pData;
        if (pRecharging->m_pItem == pItem && pRecharging->m_pItemData == pItemData) return;
    }
    RechargingItem* pRecharging = new RechargingItem;
    pRecharging->m_pItem = pItem;
    pRecharging->m_pItemData = pItemData;
    pRecharging->m_pEnchantment = pEnchantment;
    m_pRechargingItems->FUN_0047e360(pRecharging);
}

struct MagicSourceInstance;

class MagicInstanceController {
public:
    MagicSourceInstance* GetInstanceFromSerial(unsigned int uiSerial);
    char m_pad00[8];
    std::map<unsigned int, MagicSourceInstance*> m_mapInstances;   // +0x08
};

MagicSourceInstance* MagicInstanceController::GetInstanceFromSerial(unsigned int uiSerial) {
    if (uiSerial) {
        std::map<unsigned int, MagicSourceInstance*>::iterator it = m_mapInstances.find(uiSerial);
        if (it != m_mapInstances.end()) return it->second;
    }
    return 0;
}

