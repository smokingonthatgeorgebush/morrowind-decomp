// TES3 AudioController: DirectSound device, listener, sound buffers and music.
// Code 0x00401ce0-0x00403c80, static initialisers 0x00403c90-0x00404308.
#include <windows.h>
#include <dsound.h>
#include <mw/common.h>

struct NiPoint3 {
    float x, y, z;
};

// A loaded sound: its DirectSound buffer, optional 3D interface and data.
struct SoundBuffer {
    IDirectSoundBuffer* m_pBuffer;        // +0x00
    IDirectSound3DBuffer* m_p3DBuffer;    // +0x04
    char m_unknown08[0x3C];
    void* m_pData;                        // +0x44
};

class AudioController {
public:
    bool IsDirectSoundAvailable();
    void ReleaseSoundBuffer(SoundBuffer* pBuffer);
    float GetUnknown294();
    void StopSoundBuffer(SoundBuffer* pBuffer);
    DWORD GetSoundBufferStatus(SoundBuffer* pBuffer);
    void Unknown402eb0(int unused);
    void SetListenerDistanceFactor(float fFactor);
    void SetListenerDopplerFactor(float fFactor);
    void SetListenerRolloffFactor(float fFactor);
    void SetListenerVelocity(const NiPoint3& kVelocity);
    void CommitDeferredSettings();
    unsigned char GetUnknown18();
    void SetUnknown18(unsigned char ucValue);

    bool m_bListenerDirty;                // +0x000: deferred 3D settings to commit
    bool m_bUnknown001;                   // +0x001
    char m_pad002[2];
    unsigned int m_uiFlags;               // +0x004: bit 1 = DirectSound unavailable
    char m_pad008[4];
    IDirectSound* m_pDirectSound;         // +0x00C
    IDirectSoundBuffer* m_pPrimaryBuffer; // +0x010
    IDirectSound3DListener* m_pListener;  // +0x014
    unsigned char m_ucUnknown018;         // +0x018: 0..5
    char m_pad019[0x294 - 0x19];
    float m_fUnknown294;                  // +0x294
    char m_pad298[0x2D8 - 0x298];
};
MW_ASSERT_SIZE(AudioController, 0x2D8);

bool AudioController::IsDirectSoundAvailable() { return (m_uiFlags & 2) == 0; }

void AudioController::ReleaseSoundBuffer(SoundBuffer* pBuffer) {
    if (pBuffer) {
        if (pBuffer->m_p3DBuffer) pBuffer->m_p3DBuffer->Release();
        if (pBuffer->m_pBuffer) pBuffer->m_pBuffer->Release();
        operator delete(pBuffer->m_pData);
        operator delete(pBuffer);
    }
}

float AudioController::GetUnknown294() { return m_fUnknown294; }

void AudioController::StopSoundBuffer(SoundBuffer* pBuffer) {
    if (pBuffer) pBuffer->m_pBuffer->Stop();
}

DWORD AudioController::GetSoundBufferStatus(SoundBuffer* pBuffer) {
    DWORD dwStatus;
    pBuffer->m_pBuffer->GetStatus(&dwStatus);
    return dwStatus;
}

void AudioController::Unknown402eb0(int) {}

void AudioController::SetListenerDistanceFactor(float fFactor) {
    m_pListener->SetDistanceFactor(fFactor, DS3D_DEFERRED);
    m_bListenerDirty = true;
}

void AudioController::SetListenerDopplerFactor(float fFactor) {
    m_pListener->SetDopplerFactor(fFactor, DS3D_DEFERRED);
    m_bListenerDirty = true;
}

void AudioController::SetListenerRolloffFactor(float fFactor) {
    m_pListener->SetRolloffFactor(fFactor, DS3D_DEFERRED);
    m_bListenerDirty = true;
}

void AudioController::SetListenerVelocity(const NiPoint3& kVelocity) {
    if (m_bUnknown001) {
        // Morrowind is Z-up, DirectSound is Y-up
        m_pListener->SetVelocity(kVelocity.x, kVelocity.z, kVelocity.y, DS3D_DEFERRED);
        m_bListenerDirty = true;
    }
}

void AudioController::CommitDeferredSettings() {
    if (m_bListenerDirty) {
        m_pListener->CommitDeferredSettings();
        m_bListenerDirty = false;
    } else {
        m_bUnknown001 = true;
    }
}

unsigned char AudioController::GetUnknown18() { return m_ucUnknown018; }

void AudioController::SetUnknown18(unsigned char ucValue) {
    if (ucValue <= 5) m_ucUnknown018 = ucValue;
}

#include <ni/NiRegisterLoaders.h>

NI_REGISTER_LOADER(NiSkinPartition)
NI_REGISTER_LOADER(NiNode)
NI_REGISTER_LOADER(NiScreenPolygon)
NI_REGISTER_LOADER(NiCamera)
NI_REGISTER_LOADER(NiClusterAccumulator)
NI_REGISTER_LOADER(NiAlphaAccumulator)
NI_REGISTER_LOADER(NiAlphaProperty)
NI_REGISTER_LOADER(NiAmbientLight)
NI_REGISTER_LOADER(NiSkinData)
NI_REGISTER_LOADER(NiSkinInstance)
NI_REGISTER_LOADER(NiParticlesData)
NI_REGISTER_LOADER(NiParticles)
NI_REGISTER_LOADER(NiAutoNormalParticlesData)
NI_REGISTER_LOADER(NiAutoNormalParticles)
NI_REGISTER_LOADER(NiBillboardNode)
NI_REGISTER_LOADER(NiPalette)
NI_REGISTER_LOADER(NiPixelData)
NI_REGISTER_LOADER(NiBltSource)
NI_REGISTER_LOADER(NiBSPNode)
NI_REGISTER_LOADER(NiCollisionSwitch)
NI_REGISTER_LOADER(NiDirectionalLight)
NI_REGISTER_LOADER(NiDitherProperty)
NI_REGISTER_LOADER(NiSwitchNode)
NI_REGISTER_LOADER(NiFltAnimationNode)
NI_REGISTER_LOADER(NiFogProperty)
NI_REGISTER_LOADER(NiLinesData)
NI_REGISTER_LOADER(NiLines)
NI_REGISTER_LOADER(NiLODNode)
NI_REGISTER_LOADER(NiMaterialProperty)
NI_REGISTER_LOADER(NiPointLight)
NI_REGISTER_LOADER(NiRenderedTexture)
NI_REGISTER_LOADER(NiRendererSpecificProperty)
NI_REGISTER_LOADER(NiRotatingParticlesData)
NI_REGISTER_LOADER(NiRotatingParticles)
NI_REGISTER_LOADER(NiShadeProperty)
NI_REGISTER_LOADER(NiSortAdjustNode)
NI_REGISTER_LOADER(NiSourceTexture)
NI_REGISTER_LOADER(NiSpecularProperty)
NI_REGISTER_LOADER(NiSpotLight)
NI_REGISTER_LOADER(NiStencilProperty)
NI_REGISTER_LOADER(NiStringExtraData)
NI_REGISTER_LOADER(NiTexturingProperty)
NI_REGISTER_LOADER(NiTextureEffect)
NI_REGISTER_LOADER(NiTriShapeData)
NI_REGISTER_LOADER(NiTriShape)
NI_REGISTER_LOADER(NiTriShapeDynamicData)
NI_REGISTER_LOADER(NiTriStripsData)
NI_REGISTER_LOADER(NiTriStrips)
NI_REGISTER_LOADER(NiVertexColorProperty)
NI_REGISTER_LOADER(NiVertWeightsExtraData)
NI_REGISTER_LOADER(NiWireframeProperty)
NI_REGISTER_LOADER(NiZBufferProperty)
