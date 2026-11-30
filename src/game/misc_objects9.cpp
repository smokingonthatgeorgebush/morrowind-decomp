// Sound construction, script variables, region weather and race/class lookup.
#include <stdlib.h>
#include <string.h>
#include <mw/common.h>

#define MW_VSLOT(n) virtual void V##n();

class BaseObject {
public:
    BaseObject();
    virtual ~BaseObject();
    int m_iObjectType;   // +0x04
    char m_pad08[0x10 - 8];
};

struct SoundData {
    unsigned char m_ucVolume;
    unsigned char m_ucMinDistance;
    unsigned char m_ucMaxDistance;
};

class Sound : public BaseObject {
public:
    Sound();
    virtual ~Sound();
    unsigned char m_ucFlags;     // +0x10
    char m_szId[32];             // +0x11
    char m_szFilename[32];       // +0x31
    SoundData m_kData;           // +0x51
    void* m_pSoundBuffer;        // +0x54
};

Sound::Sound() {
    memset(m_szId, 0, sizeof(m_szId));
    memset(m_szFilename, 0, sizeof(m_szFilename));
    memset(&m_kData, 0, sizeof(m_kData));
    m_kData.m_ucVolume = 0xFF;
    m_ucFlags = 1;
    m_iObjectType = 0x4E554F53;   // SOUN
    m_pSoundBuffer = 0;
}

void FUN_00477400(const char* pcFormat, ...);   // log

struct ScriptVariables {
    short* m_psShorts;   // +0x00
    long* m_plLongs;     // +0x04
    float* m_pfFloats;   // +0x08
};
extern ScriptVariables* DAT_007cebf8;   // the variables of the reference running the script

class Script {
public:
    short GetShortValue(unsigned int uiIndex, bool bUseReference);
    long GetLongValue(unsigned int uiIndex, bool bUseReference);
    float GetFloatValue(unsigned int uiIndex, bool bUseReference);
    char m_pad00[0x10];
    char m_szName[0x30 - 0x10];   // +0x10
    unsigned int m_uiShortCount;  // +0x30
    unsigned int m_uiLongCount;   // +0x34
    unsigned int m_uiFloatCount;  // +0x38
    char m_pad3C[0x5C - 0x3C];
    short* m_psShorts;            // +0x5C
    long* m_plLongs;              // +0x60
    float* m_pfFloats;            // +0x64
};

short Script::GetShortValue(unsigned int uiIndex, bool bUseReference) {
    if (uiIndex >= m_uiShortCount) {
        FUN_00477400("Trying to access short %d in script %s when there are only %d local shorts.\r\n", uiIndex, m_szName, m_uiShortCount);
    }
    if (bUseReference && DAT_007cebf8) return DAT_007cebf8->m_psShorts[uiIndex];
    return m_psShorts[uiIndex];
}

long Script::GetLongValue(unsigned int uiIndex, bool bUseReference) {
    if (uiIndex >= m_uiLongCount) {
        FUN_00477400("Trying to access long %d in script %s when there are only %d local longs.\r\n", uiIndex, m_szName, m_uiLongCount);
    }
    if (bUseReference && DAT_007cebf8) return DAT_007cebf8->m_plLongs[uiIndex];
    return m_plLongs[uiIndex];
}

float Script::GetFloatValue(unsigned int uiIndex, bool bUseReference) {
    if (uiIndex >= m_uiFloatCount) {
        FUN_00477400("Trying to access float %d in script %s when there are only %d local floats.\r\n", uiIndex, m_szName, m_uiFloatCount);
    }
    if (bUseReference && DAT_007cebf8) return DAT_007cebf8->m_pfFloats[uiIndex];
    return m_pfFloats[uiIndex];
}

class Region {
public:
    MW_VSLOT(0) MW_VSLOT(1) MW_VSLOT(2) MW_VSLOT(3) MW_VSLOT(4)
    virtual void V5(int iUnknown);   // vtable +0x14
    void SetCurrentWeather(int iWeather) {
        if (iWeather >= 0 && iWeather < 10) m_iCurrentWeather = iWeather;
    }
    void RandomizeWeather();
    char m_pad04[0x50 - 4];
    signed char m_acWeatherChances[10];   // +0x50
    char m_pad5A[0x74 - 0x5A];
    int m_iCurrentWeather;                // +0x74
};

// NOT MATCHING YET (0x004812a0): only this/esi and the chance/edi registers
// are swapped.
void Region::RandomizeWeather() {
    unsigned int uiRoll = rand() % 100;
    unsigned int uiSum = 0;
    for (unsigned int i = 0; i < 10; i++) {
        uiSum += m_acWeatherChances[i];
        if (uiRoll < uiSum) {
            SetCurrentWeather(i);
            break;
        }
    }
    V5(1);
}

class NamedObject {
public:
    char m_pad00[0x10];
    char m_szId[32];   // +0x10
};
class ObjectList {
public:
    struct Node {
        char m_pad00[8];
        NamedObject* m_pData;   // +0x08
    };
    Node* FUN_0047e710();   // first
    Node* FUN_0047e720();   // next
};

class IdentifiedObject {
public:
    MW_VSLOT(0) MW_VSLOT(1) MW_VSLOT(2) MW_VSLOT(3) MW_VSLOT(4) MW_VSLOT(5) MW_VSLOT(6) MW_VSLOT(7)
    virtual const char* GetObjectID();   // vtable +0x20
};
class IdentifiedList {
public:
    struct Node {
        char m_pad00[8];
        IdentifiedObject* m_pData;   // +0x08
    };
    Node* FUN_0047e710();   // first
    Node* FUN_0047e720();   // next
};

class SoundObject {
public:
    char m_pad00[0x11];
    char m_szId[32];   // +0x11
};
class SoundList {
public:
    struct Node {
        char m_pad00[8];
        SoundObject* m_pData;   // +0x08
    };
    Node* FUN_0047e710();   // first
    Node* FUN_0047e720();   // next
};
class CriticalSection {
public:
    void FUN_00693f00(const char* pcOwner);   // enter
    void FUN_00693f10();                       // leave
};

class NonDynamicData {
public:
    SoundObject* FindSound(const char* pcId);
    NamedObject* FindRace(const char* pcId);
    IdentifiedObject* FindScriptByName(const char* pcId);
    IdentifiedObject* FindGlobalVariable(const char* pcId);
    IdentifiedObject* GetRegionById(const char* pcId);
    NamedObject* FindClass(const char* pcId);
    NamedObject* FindFaction(const char* pcId);
    char m_pad00[0x1C];
    ObjectList* m_pRaces;     // +0x1C
    char m_pad20[4];
    ObjectList* m_pClasses;   // +0x24
    ObjectList* m_pFactions;  // +0x28
    IdentifiedList* m_pScripts;           // +0x2C
    SoundList* m_pSounds;                 // +0x30
    char m_pad34[0x38 - 0x34];
    IdentifiedList* m_pGlobalVariables;   // +0x38
    char m_pad3C[4];
    IdentifiedList* m_pRegions;           // +0x40
    char m_pad44[0xB388 - 0x44];
    CriticalSection m_kSoundCS;           // +0xB388
};

SoundObject* NonDynamicData::FindSound(const char* pcId) {
    m_kSoundCS.FUN_00693f00("GetSound");
    for (SoundList::Node* p = m_pSounds->FUN_0047e710(); p; p = m_pSounds->FUN_0047e720()) {
        SoundObject* pSound = p->m_pData;
        if (!_stricmp(pSound->m_szId, pcId)) {
            m_kSoundCS.FUN_00693f10();
            return pSound;
        }
    }
    m_kSoundCS.FUN_00693f10();
    return 0;
}

NamedObject* NonDynamicData::FindRace(const char* pcId) {
    for (ObjectList::Node* p = m_pRaces->FUN_0047e710(); p; p = m_pRaces->FUN_0047e720()) {
        NamedObject* pRace = p->m_pData;
        if (!_stricmp(pRace->m_szId, pcId)) return pRace;
    }
    return 0;
}

NamedObject* NonDynamicData::FindClass(const char* pcId) {
    for (ObjectList::Node* p = m_pClasses->FUN_0047e710(); p; p = m_pClasses->FUN_0047e720()) {
        NamedObject* pClass = p->m_pData;
        if (!_stricmp(pClass->m_szId, pcId)) return pClass;
    }
    return 0;
}

NamedObject* NonDynamicData::FindFaction(const char* pcId) {
    for (ObjectList::Node* p = m_pFactions->FUN_0047e710(); p; p = m_pFactions->FUN_0047e720()) {
        NamedObject* pFaction = p->m_pData;
        if (!_stricmp(pFaction->m_szId, pcId)) return pFaction;
    }
    return 0;
}

IdentifiedObject* NonDynamicData::GetRegionById(const char* pcId) {
    for (IdentifiedList::Node* p = m_pRegions->FUN_0047e710(); p; p = m_pRegions->FUN_0047e720()) {
        IdentifiedObject* pRegion = p->m_pData;
        if (!_stricmp(pRegion->GetObjectID(), pcId)) return pRegion;
    }
    return 0;
}

IdentifiedObject* NonDynamicData::FindScriptByName(const char* pcId) {
    for (IdentifiedList::Node* p = m_pScripts->FUN_0047e710(); p; p = m_pScripts->FUN_0047e720()) {
        IdentifiedObject* pScript = p->m_pData;
        if (!_stricmp(pScript->GetObjectID(), pcId)) return pScript;
    }
    return 0;
}

IdentifiedObject* NonDynamicData::FindGlobalVariable(const char* pcId) {
    for (IdentifiedList::Node* p = m_pGlobalVariables->FUN_0047e710(); p; p = m_pGlobalVariables->FUN_0047e720()) {
        IdentifiedObject* pGlobal = p->m_pData;
        if (!_stricmp(pGlobal->GetObjectID(), pcId)) return pGlobal;
    }
    return 0;
}
