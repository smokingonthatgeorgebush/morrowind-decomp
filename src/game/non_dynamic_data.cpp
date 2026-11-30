// TES3 NonDynamicData: the loaded game data.
#include <mw/common.h>

class StringMap {
public:
    void* FUN_00481eb0(const char* pcKey);   // find by id
};

class NonDynamicData {
public:
    void* ResolveObject(const char* pcId);
    void* FindDialogue(const char* pcId);
    char m_pad0000[0xB268];
    StringMap* m_pObjectsById;     // +0xB268
    StringMap* m_pDialoguesById;   // +0xB26C
};

void* NonDynamicData::ResolveObject(const char* pcId) { return m_pObjectsById->FUN_00481eb0(pcId); }
void* NonDynamicData::FindDialogue(const char* pcId) { return m_pDialoguesById->FUN_00481eb0(pcId); }
