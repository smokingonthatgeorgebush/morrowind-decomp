// AudioController's constructor (0x00401b10). It lives in a source file of its
// own, ending with a single NetImmerse loader registration.
#include <game/audio_controller.h>

AudioController::AudioController(HWND hWnd) {
    memset(this, 0, sizeof(AudioController));
    m_fMusicVolume = 0.8f;
    m_ucVolumeEffects = 250;
    m_ucVolumeVoice = 250;
    m_ucVolumeFootsteps = 163;
    m_bListenerDirty = false;
    m_bUnknown001 = true;
    if (DirectSoundCreate(NULL, &m_pDirectSound, NULL) != DS_OK) {
        m_uiFlags |= 2;
        return;
    }
    m_ucUnknown018 = 2;
    if (FAILED(m_pDirectSound->SetCooperativeLevel(hWnd, DSSCL_PRIORITY))) {
        FUN_00476e20("DirectSound SetCooperativeLevel failed.\r\n");
    }
    m_kCaps.dwSize = sizeof(DSCAPS);
    if (FAILED(m_pDirectSound->GetCaps(&m_kCaps))) {
        FUN_00476e20("DirectSound GetCaps failed.\r\n");
    }
    DSBUFFERDESC7 kDesc;
    memset(&kDesc, 0, sizeof(kDesc));
    kDesc.dwSize = sizeof(DSBUFFERDESC7);
    kDesc.dwFlags = DSBCAPS_PRIMARYBUFFER | DSBCAPS_CTRL3D | DSBCAPS_CTRLVOLUME;
    if (FAILED(m_pDirectSound->CreateSoundBuffer((LPCDSBUFFERDESC)&kDesc, &m_pPrimaryBuffer, NULL))) {
        FUN_00476e20("DirectSound CreateSoundBuffer (Primary) failed.\r\n");
    }
    if (FAILED(m_pPrimaryBuffer->QueryInterface(IID_IDirectSound3DListener, (void**)&m_pListener))) {
        FUN_00476e20("DirectSound QueryInterface (DirectSound3D) failed.\r\n");
    }
    m_pListener->SetDistanceFactor(0.05f, DS3D_IMMEDIATE);
    if (m_kCaps.dwFreeHw3DStaticBuffers && m_kCaps.dwFreeHwMemBytes) {
        m_uiFlags |= 1;
    }
    if (m_kCaps.dwMaxHw3DStreamingBuffers) {
        m_uiFlags |= 4;
    }
    long lVolume;
    if (SUCCEEDED(m_pPrimaryBuffer->GetVolume(&lVolume))) {
        m_ucVolumeMaster = (unsigned char)(250 - (char)(lVolume / 10000) * 6);
    } else {
        m_ucVolumeMaster = 250;
    }
    if (GetPrivateProfileIntA("General", "Disable Audio", 0, ".\\Morrowind.ini")) {
        m_bAudioDisabled = true;
    } else {
        m_bAudioDisabled = false;
    }
}

#include <ni/NiRegisterLoaders.h>

NI_REGISTER_LOADER(NiExtraData)
