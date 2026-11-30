// Event music, recharging items, magic instances by serial and run speed.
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
extern WorldController* g_pWorldController;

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

#define MW_VSLOT(n) virtual void V##n();
#define MW_VSLOT8(a) MW_VSLOT(a##0) MW_VSLOT(a##1) MW_VSLOT(a##2) MW_VSLOT(a##3) MW_VSLOT(a##4) MW_VSLOT(a##5) MW_VSLOT(a##6) MW_VSLOT(a##7)
class MobileActor {
public:
    MW_VSLOT8(0) MW_VSLOT8(1) MW_VSLOT8(2) MW_VSLOT8(3) MW_VSLOT8(4)
    MW_VSLOT(50) MW_VSLOT(51) MW_VSLOT(52) MW_VSLOT(53) MW_VSLOT(54)
    virtual float GetWalkSpeed();             // vtable +0xB4
    MW_VSLOT(60) MW_VSLOT(61) MW_VSLOT(62) MW_VSLOT(63) MW_VSLOT(64) MW_VSLOT(65) MW_VSLOT(66)
    virtual float GetSkillValue(int iSkill);  // vtable +0xD4
    float CalculateRunSpeed();
    float CalculateSwimSpeed();
    char m_pad004[0x32C - 4];
    int m_iSwiftSwim;                         // +0x32C
};

float MobileActor::CalculateRunSpeed() {
    float fWalkSpeed = GetWalkSpeed();
    float fAthletics = GetSkillValue(8);
    float fBonus = g_pWorldController->FUN_0040f950(0x3BF) * fAthletics * 0.01f;   // fAthleticsRunBonus
    return (g_pWorldController->FUN_0040f950(0x3BE) + fBonus) * fWalkSpeed;          // fBaseRunMultiplier
}

float MobileActor::CalculateSwimSpeed() {
    float fWalk = GetWalkSpeed();
    float fSpeed = fWalk * (m_iSwiftSwim * 0.01f + 1.0f);
    float fAthletics = GetSkillValue(8);
    float fBonus = g_pWorldController->FUN_0040f950(0x3CA) * fAthletics * 0.01f;   // fSwimRunAthleticsMult
    return (g_pWorldController->FUN_0040f950(0x3C8) + fBonus) * fSpeed;             // fSwimRunBase
}

