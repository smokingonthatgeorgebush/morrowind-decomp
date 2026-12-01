// TES3::DataHandler and the loaded game data it owns (NonDynamicData).
#ifndef GAME_DATA_HANDLER_H
#define GAME_DATA_HANDLER_H

#include <mw/common.h>

class Cell;
class WaterController;

class NonDynamicData {
public:
    void* ResolveObject(const char* pcID);   // 0x004b8b60: the object with an id

    char m_pad0000[0xB375];                  // MWSE NonDynamicData; not declared yet
    bool m_bIsSavingOrLoading;               // +0xB375
    // MWSE's name. While it is clear, records read their descriptions from
    // their source files when first asked.
    bool m_bIsModifyingMasters;              // +0xB376
};
MW_ASSERT_OFFSET(NonDynamicData, m_bIsSavingOrLoading, 0xB375);

class DataHandler {
public:
    Cell* FUN_0048e350();                    // the cell the player is in
    int KillSounds(int iLevel);              // stops sounds to free channels; 1 = least important

    NonDynamicData* m_pNonDynamicData;       // +0x0000
    char m_pad0004[0xB4E8 - 4];              // MWSE DataHandler; not declared yet
    void* m_pTextures;                       // +0xB4E8: hash map of source textures
    WaterController* m_pWaterController;     // +0xB4EC
    int m_iUnknownB4F0;                      // +0xB4F0
    int m_iUnknownB4F4;                      // +0xB4F4
    char m_acUnknownB4F8[4];                 // +0xB4F8
    int m_iBackgroundThreadID;               // +0xB4FC
};
MW_ASSERT_OFFSET(DataHandler, m_pWaterController, 0xB4EC);
MW_ASSERT_OFFSET(DataHandler, m_iBackgroundThreadID, 0xB4FC);

extern DataHandler* g_pDataHandler;   // 0x007c67e0

#endif // GAME_DATA_HANDLER_H
