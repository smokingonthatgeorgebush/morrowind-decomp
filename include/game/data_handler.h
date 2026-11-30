// TES3::DataHandler and the loaded game data it owns (NonDynamicData).
#ifndef GAME_DATA_HANDLER_H
#define GAME_DATA_HANDLER_H

#include <mw/common.h>

class NonDynamicData {
public:
    void* ResolveObject(const char* pcID);   // 0x004b8b60: the object with an id
};

class DataHandler {
public:
    NonDynamicData* m_pNonDynamicData;   // +0x0000
};

extern DataHandler* g_pDataHandler;   // 0x007c67e0

#endif // GAME_DATA_HANDLER_H
