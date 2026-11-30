// DataHandler, Reference, MobileActor, Sound, Fader, Birthsign and Skill accessors.
#include <windows.h>
#include <dsound.h>
#include <stdlib.h>
#include <string.h>
#include <mw/common.h>

class NonDynamicData {
public:
    char m_pad0000[0xB376];
    bool m_bDescriptionsLoaded;   // +0xB376
};
class DataHandler {
public:
    void IncrementLoadedRecords(int iCount);
    float GetTotalLoadedRecordsFraction();
    NonDynamicData* m_pNonDynamicData;   // +0x0000
    char m_pad0004[0xB4F0 - 4];
    unsigned int m_uiTotalRecords;       // +0xB4F0
    unsigned int m_iLoadedRecords;       // +0xB4F4
    bool m_bLoadingDone;                 // +0xB4F8
};
extern DataHandler* g_pDataHandler;

void DataHandler::IncrementLoadedRecords(int iCount) {
    if (!m_bLoadingDone) m_iLoadedRecords += iCount;
}

float DataHandler::GetTotalLoadedRecordsFraction() {
    if (m_bLoadingDone || !m_uiTotalRecords) return -1.0f;
    float fFraction = (float)m_iLoadedRecords / m_uiTotalRecords;
    if (fFraction < 0.0f) return 0.0f;
    if (fFraction > 1.0f) return 1.0f;
    return fFraction;
}

class Attachment {
public:
    int m_iType;               // +0x00
    Attachment* m_pNext;       // +0x04
    char m_pad08[4];
    void* m_pData;             // +0x0C
};

class Reference {
public:
    Attachment* GetAttachment(int iType) {
        for (Attachment* p = m_pAttachments; p; p = p->m_pNext) {
            if (p->m_iType == iType) return p;
        }
        return 0;
    }
    void* GetActionReference();
    char m_pad00[8];
    unsigned int m_uiFlags;    // +0x08: bit 11 = disabled
    char m_pad0C[0x44 - 0xC];
    Attachment* m_pAttachments;   // +0x44
};

void* Reference::GetActionReference() {
    Attachment* p = GetAttachment(9);
    if (!p) return 0;
    return p->m_pData;
}

class MobileActor {
public:
    bool IsActive();
    char m_pad00[0x10];
    unsigned int m_uiActorFlags;   // +0x10: bit 2 = active
    Reference* m_pReference;       // +0x14
};

bool MobileActor::IsActive() {
    bool bActive = (m_uiActorFlags >> 2) & 1;
    if (bActive && m_pReference) {
        bool bDisabled = (m_pReference->m_uiFlags >> 11) & 1;
        if (bDisabled) bActive = false;
    }
    return bActive;
}

struct SoundBuffer {
    IDirectSoundBuffer* m_pBuffer;
};
class AudioController {
public:
    void SetSoundBufferVolume(SoundBuffer* pBuffer, unsigned char ucVolume);
    DWORD GetSoundBufferStatus(SoundBuffer* pBuffer);
    void StopSoundBuffer(SoundBuffer* pBuffer);
    void ReleaseSoundBuffer(SoundBuffer* pBuffer);
};
class WorldController {
public:
    char m_pad00[0x34];
    AudioController* m_pAudioController;   // +0x34
};
extern WorldController* g_pWorldController;

class Sound {
public:
    bool IsPlaying();
    bool IsLooping();
    void Stop();
    void Release(int iUnused);
    void SetVolumeRaw(unsigned char ucVolume);
    char m_pad00[0x51];
    unsigned char m_ucVolume;      // +0x51
    char m_pad52[2];
    SoundBuffer* m_pSoundBuffer;   // +0x54
};

inline int FloatToInt(float f) {
    int i;
    __asm fld f
    __asm fistp i
    return i;
}

bool Sound::IsPlaying() {
    if (m_pSoundBuffer) {
        if (g_pWorldController->m_pAudioController->GetSoundBufferStatus(m_pSoundBuffer) & DSBSTATUS_PLAYING) return true;
    }
    return false;
}

bool Sound::IsLooping() {
    if (m_pSoundBuffer) {
        if (g_pWorldController->m_pAudioController->GetSoundBufferStatus(m_pSoundBuffer) & DSBSTATUS_LOOPING) return true;
    }
    return false;
}

void Sound::Stop() {
    if (m_pSoundBuffer && (g_pWorldController->m_pAudioController->GetSoundBufferStatus(m_pSoundBuffer) & DSBSTATUS_PLAYING)) {
        g_pWorldController->m_pAudioController->StopSoundBuffer(m_pSoundBuffer);
    }
}

void Sound::Release(int) {
    if (m_pSoundBuffer) {
        if (g_pWorldController->m_pAudioController->GetSoundBufferStatus(m_pSoundBuffer) & DSBSTATUS_PLAYING) {
            g_pWorldController->m_pAudioController->StopSoundBuffer(m_pSoundBuffer);
        }
        g_pWorldController->m_pAudioController->ReleaseSoundBuffer(m_pSoundBuffer);
        m_pSoundBuffer = 0;
    }
}

void Sound::SetVolumeRaw(unsigned char ucVolume) {
    if (g_pWorldController && g_pWorldController->m_pAudioController && m_pSoundBuffer && m_pSoundBuffer->m_pBuffer) {
        float fVolume = (float)m_ucVolume * ucVolume * 0.004f;
        g_pWorldController->m_pAudioController->SetSoundBufferVolume(m_pSoundBuffer, FloatToInt(fVolume));
    }
}

#define MW_VSLOT(n) virtual void V##n();
class FaderNode {
public:
    MW_VSLOT(00) MW_VSLOT(01) MW_VSLOT(02) MW_VSLOT(03) MW_VSLOT(04) MW_VSLOT(05) MW_VSLOT(06) MW_VSLOT(07)
    MW_VSLOT(08) MW_VSLOT(09) MW_VSLOT(10) MW_VSLOT(11) MW_VSLOT(12) MW_VSLOT(13) MW_VSLOT(14) MW_VSLOT(15)
    MW_VSLOT(16) MW_VSLOT(17) MW_VSLOT(18) MW_VSLOT(19)
    virtual void SetAppCulled(bool bCulled);   // vtable +0x50
    void FUN_006eb000(int iUnknown1, int iUnknown2, int iUnknown3);   // update
    void FUN_006eb0e0();   // update properties
    void FUN_006eb380();   // update effects
};

class Fader {
public:
    void Activate();
    void Deactivate();
    void FUN_004098f0(int iUnknown);
    bool m_bActive;          // +0x00
    char m_pad01[7];
    FaderNode* m_pNode;      // +0x08
};

void Fader::Activate() {
    if (!m_bActive) {
        m_pNode->SetAppCulled(false);
        m_pNode->FUN_006eb000(0, 0, 1);
        m_pNode->FUN_006eb0e0();
        m_pNode->FUN_006eb380();
        m_bActive = true;
    }
}

void Fader::Deactivate() {
    if (m_bActive) {
        m_pNode->SetAppCulled(true);
        FUN_004098f0(0);
        m_bActive = false;
    }
}

class BaseObject {
public:
    int FUN_004eee40();   // the object came from a file that can be reread
};

class Birthsign : public BaseObject {
public:
    const char* GetDescription();
    void FreeDescription();
    void FUN_004749b0();   // load the description
    char m_pad00[0x38];
    char* m_pcDescription;   // +0x38
    char m_pad3C[0x54 - 0x3C];
    void* m_pSourceFile;     // +0x54
};

void Birthsign::FreeDescription() {
    if (m_pcDescription && FUN_004eee40() && m_pSourceFile) {
        free(m_pcDescription);
        m_pcDescription = 0;
    }
}

const char* Birthsign::GetDescription() {
    if (!g_pDataHandler->m_pNonDynamicData->m_bDescriptionsLoaded) FUN_004749b0();
    return m_pcDescription;
}

class Skill : public BaseObject {
public:
    const char* LoadDescription();
    void FreeDescription();
    void FUN_004a8a80();
    char m_pad00[0x2C];
    char* m_pcDescription;   // +0x2C
    void* m_pSourceFile;     // +0x30
};

void Skill::FreeDescription() {
    if (m_pcDescription && FUN_004eee40() && m_pSourceFile) {
        free(m_pcDescription);
        m_pcDescription = 0;
    }
}

const char* Skill::LoadDescription() {
    if (!g_pDataHandler->m_pNonDynamicData->m_bDescriptionsLoaded) FUN_004a8a80();
    return m_pcDescription;
}

class Race : public BaseObject {
public:
    const char* LoadDescription();
    void FreeDescription();
    void FUN_004a7ac0();
    char m_pad00[0xE0];
    char* m_pcDescription;   // +0xE0
    void* m_pSourceFile;     // +0xE4
};

void Race::FreeDescription() {
    if (m_pcDescription && FUN_004eee40() && m_pSourceFile) {
        free(m_pcDescription);
        m_pcDescription = 0;
    }
}

const char* Race::LoadDescription() {
    if (!g_pDataHandler->m_pNonDynamicData->m_bDescriptionsLoaded) FUN_004a7ac0();
    return m_pcDescription;
}

class Class : public BaseObject {
public:
    const char* LoadDescription();
    void FreeDescription();
    void SetDescription(const char* pcDescription);
    void FUN_004a8280();
    char m_pad00[0x8C];
    char* m_pcDescription;   // +0x8C
    void* m_pSourceFile;     // +0x90
};

void Class::SetDescription(const char* pcDescription) {
    if (m_pcDescription) free(m_pcDescription);
    m_pcDescription = 0;
    m_pSourceFile = 0;
    if (pcDescription && strlen(pcDescription)) {
        m_pcDescription = (char*)malloc(strlen(pcDescription) + 1);
        strcpy(m_pcDescription, pcDescription);
    }
}

void Class::FreeDescription() {
    if (m_pcDescription && FUN_004eee40() && m_pSourceFile) {
        free(m_pcDescription);
        m_pcDescription = 0;
    }
}

const char* Class::LoadDescription() {
    if (!g_pDataHandler->m_pNonDynamicData->m_bDescriptionsLoaded) FUN_004a8280();
    return m_pcDescription;
}
