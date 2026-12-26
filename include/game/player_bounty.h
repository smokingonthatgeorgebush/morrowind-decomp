// The player's crimes and the bounty for them. Working names, but for the MWSE
// ones: BountyData's getValue and setValue.
#ifndef GAME_PLAYER_BOUNTY_H
#define GAME_PLAYER_BOUNTY_H

#include <string>
#include <mw/common.h>

// Numbers by name: an open hash table that takes a name where it was asked for.
class BountyData {
public:
    BountyData(int iDefault, int iCapacity);          // 0x0055d170
    ~BountyData();                                    // 0x0055c0e0
    // The default when there is none by that name.
    int GetValue(std::string& kName);                 // 0x0055d220
    void SetValue(std::string& kName, int iValue);    // 0x0055d300
    // Makes room for 64 more.
    void Grow();                                      // 0x0055d520

    int GetValue(const char* pcName) {
        m_kName = pcName;
        return GetValue(m_kName);
    }
    void SetValue(const char* pcName, int iValue) {
        m_kName = pcName;
        SetValue(m_kName, iValue);
    }

    int m_iDefault;           // +0x00
    std::string m_kName;      // +0x04: the name last asked for as a char*
    int* m_piValues;          // +0x14
    std::string* m_pkNames;   // +0x18: empty where nothing is stored
    int m_iCapacity;          // +0x1C
    int m_iAdded;             // +0x20: names since the table last grew
};
MW_ASSERT_SIZE(BountyData, 0x24);

// How often each crime was committed ("attack", "killing", "theft",
// "pickpocket", "trespass", "werewolf"), and the "bounty" in gold.
class PlayerBounty {
public:
    ~PlayerBounty();                                                          // 0x0055ba30
    // Counts a crime and adds its bounty.
    void RecordCrime(const std::string& kCrime, int iCount, int iValue);      // 0x0055ba50
    void ModBountyValue(int iDelta);                                          // 0x0055bbd0
    void SetBountyValue(int iValue);                                          // 0x0055bd90
    // iValue is what was stolen in gold; the other crimes have a fixed price.
    void AddBountyForCrime(std::string& kCrime, int iValue);                  // 0x0055be50
    int GetValueByName(const char* pcName);                                   // 0x00532df0

    BountyData* m_pData;   // +0x00
};

#endif // GAME_PLAYER_BOUNTY_H
