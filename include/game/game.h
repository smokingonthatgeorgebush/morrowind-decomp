// TES3::Game: the renderer-side game object.
#ifndef GAME_GAME_H
#define GAME_GAME_H

#include <mw/common.h>

class Reference;

class LoadScreenManager {
public:
    // Always false in this build. Working name.
    bool IsBusy();                           // 0x00459c70
    // Working names.
    void GetNextTip(char* pcBuffer, int iKind);   // 0x00459830
    void SetTip(const char* pcText);         // 0x00459420
    void ClearMovieState(int iUnknown);      // 0x004599e0 (MWSE name)
    // Passes the value to the movie's virtual slot 0x1C, if there is a movie. Working name.
    void SetMovieUnknown(int iValue);        // 0x0050fc70
    // MWSE TES3_LoadScreenManager_open; parameters past the name are unknown.
    void Open(const char* pcName, bool bUnknown, int iUnknown1, int iUnknown2, int iUnknown3, int iUnknown4, int iUnknown5);   // 0x004587e0
    // MWSE TES3_LoadScreenManager_render.
    void Render(int iUnknown1, int iUnknown2, int iUnknown3);   // 0x00458910
    // True while the movie's state is 2 or 3. Working name.
    bool IsMoviePlaying();                   // 0x0050fc90

    int m_iMode;                             // +0x00
};

class Game {
public:
    LoadScreenManager* GetLoadScreenManager();   // 0x0050f8d0: m_pLoadScreenManager
    void RenderNextFrame(int iRenderType);   // 0x0041be90
    void ClearTarget();                      // 0x0041cd00
    // Writes the options (volumes, difficulty, sensitivity, screen size...) to the registry. Working name.
    // Copies the audio options to the controller (null: nothing). Working name.
    void ApplyAudioOptions(class AudioController* pAudio);   // 0x0042a220
    void SaveOptions();                      // 0x004293a0
    void InitPlayerAndStartScripts();                     // 0x00419a90

    Game();                                  // 0x004f51e0
    // Slots in vtable order; field names are the registry values'.
    virtual ~Game();                                      // 0x00: 0x004f5280
    virtual void SetRegistryKey(const char* pcKey);       // 0x04: 0x004f52a0
    virtual void SetScreenWidth(int iWidth);              // 0x08: 0x004f5300
    virtual void SetScreenHeight(int iHeight);            // 0x0C
    virtual void SetScreenDepth(int iDepth);              // 0x10: 0x004f5310
    virtual void SetBackbuffers(unsigned int uiCount);    // 0x14: 0x004f5320
    virtual void VirtualSlot18(bool bSet);                // 0x18: 0x004f5330
    virtual void SetMultisamples(unsigned int uiCount);   // 0x1C: 0x004f53b0
    virtual void VirtualSlot20(bool bSet);
    virtual void VirtualSlot24(bool bSet);
    virtual void VirtualSlot28(bool bSet);
    virtual void VirtualSlot2C(bool bSet);
    virtual void VirtualSlot30(bool bSet);
    virtual void VirtualSlot34(bool bSet);
    virtual void VirtualSlot38(bool bSet);
    virtual void VirtualSlot3C(int i);
    virtual void VirtualSlot40(int i);
    virtual void VirtualSlot44(int i);
    virtual void VirtualSlot48(int i);
    virtual void VirtualSlot4C(int i);
    virtual void SetGamma(float fGamma);                  // 0x50: 0x004f5420
    virtual bool ReadSettings();                          // 0x54: 0x004f54f0
    virtual void WriteSettings();                         // 0x58: 0x004f5840

    // 1 while m_bNonMaskableMultisample is set, else the sample count (2 to
    // 16), or 0. Working name.
    int GetMultisampleType();                             // 0x004f5ed0

    char* m_pcRegistryKey;                   // +0x04: under HKEY_LOCAL_MACHINE
    int m_iScreenWidth;                      // +0x08
    int m_iScreenHeight;                     // +0x0C
    int m_iScreenDepth;                      // +0x10
    unsigned int m_uiBackbuffers;            // +0x14
    unsigned int m_uiMultisamples;           // +0x18
    bool m_bFullscreen;                      // +0x1C
    bool m_bStencil;                         // +0x1D
    bool m_bMipmap;                          // +0x1E
    bool m_bHardware;                        // +0x1F
    bool m_bPixelshader;                     // +0x20
    bool m_bMultipass;                       // +0x21
    bool m_bNonMaskableMultisample;          // +0x22: working name
    unsigned int m_uiVertexProcessing;       // +0x24
    unsigned int m_uiSwapEffect;             // +0x28
    unsigned int m_uiRefreshRate;            // +0x2C
    unsigned int m_uiAdapter;                // +0x30
    unsigned int m_uiMipmapSkipLevel;        // +0x34
    unsigned int m_uiPresentationInterval;   // +0x38
    float m_fGamma;                          // +0x3C
    char m_pad040[0x4C - 0x40];
    float m_fRenderDistance;                 // +0x4C (MWSE renderDistance)
    unsigned char m_ucVolumeMaster;          // +0x50: the audio options, copied to the AudioController
    unsigned char m_ucVolumeVoice;           // +0x51
    unsigned char m_ucVolumeEffects;         // +0x52
    unsigned char m_ucVolumeFootsteps;       // +0x53
    float m_fMusicVolume;                    // +0x54
    unsigned char m_ucUnknown58;             // +0x58: passed to AudioController::SetUnknown18
    char m_pad059[0xE4 - 0x59];              // MWSE Game; not declared yet
    void* m_pPlayerTargetPick;               // +0xE4: NiPick
    Reference* m_pPlayerTarget;              // +0xE8
    Reference* m_pTooltipTarget;             // +0xEC
    char m_pad0F0[0x108 - 0xF0];
    class LoadScreenManager* m_pLoadScreenManager;   // +0x108
};
MW_ASSERT_OFFSET(Game, m_fGamma, 0x3C);
MW_ASSERT_OFFSET(Game, m_pPlayerTarget, 0xE8);

extern const float g_fDefaultGamma;   // 0x0074a91c
extern int g_iDAT_007de780;           // set to 1 by the Game constructor

extern Game* g_pGame;   // 0x007c6cdc (MWSE: TES3_GAME_IMAGE)

#endif // GAME_GAME_H
