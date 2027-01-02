// TES3::WorldController: the game's main controller (MWSE layout).
#ifndef GAME_WORLD_CONTROLLER_H
#define GAME_WORLD_CONTROLLER_H

#include <game/game_setting_ids.h>
#include <mw/common.h>
#include <ni/NiRefObject.h>

class AudioController;
class InputController;
class MouseController;
class Script;
class WeatherController;
class MobManager;
class KillCounter;
class MagicInstanceController;
class MobilePlayer;
class ItemData;
class NiDynamicEffect;
class IteratedList;
class JournalHTML;
class QuestList;
class InventoryData;
class MenuController;
class VFXManager;
class Cell;
class Fader;
class NiCamera;
class NiNode;
class NiRenderer;
class SplashController;
class GlobalVariable;
class Sound;
class BaseObject;
class Object;
class Enchantment;
class Reference;
class NiNode;
class MagicSourceInstance;
class SourceTexture;
class TextureEffect;
struct PackedColor;

// An enchanted item regaining charge.
struct RechargingItem {
    Object* m_pItem;                 // +0x00
    Enchantment* m_pEnchantment;     // +0x04
    ItemData* m_pItemData;           // +0x08
};
MW_ASSERT_SIZE(RechargingItem, 0x0C);

// Days in the year before each month starts.
extern short g_asCumulativeMonthDays[];   // 0x00775e56
// The days in each month, counted from 1.
extern short g_asDaysInMonth[];           // 0x00775e3e

// What a camera draws to. Working name.
struct RenderView {
    NiRenderer* m_pRenderer;                 // +0x00
    NiCamera* m_pCamera;                     // +0x04: null to have one made
    NiNode* m_pSceneRoot;                    // +0x08: null to have one made
    int m_iWidth;                            // +0x0C
    int m_iHeight;                           // +0x10
    bool m_bCreateCamera;                    // +0x14: makes a camera when there is none
};

// A camera and the scene it renders (MWSE WorldControllerRenderCamera). The
// virtual functions are working names.
struct WorldControllerRenderCamera {
    struct CameraData {
        NiPointer<NiCamera> m_spCamera;      // +0x00
        NiPointer<NiNode> m_spUnknown04;     // +0x04
        float m_fFOVDegrees;                 // +0x08
        float m_fNearPlaneDistance;          // +0x0C
        float m_fFarPlaneDistance;           // +0x10
        unsigned int m_uiViewportWidth;      // +0x14
        unsigned int m_uiViewportHeight;     // +0x18

        CameraData();                        // 0x004044d0
        ~CameraData();                       // 0x00404570
        NiPointer<NiCamera> GetCamera();     // 0x00430f70 (folded)
        void UpdateFrustum();                // 0x00404960
        void SetFOV(float fDegrees);         // 0x0050f8c0 (MWSE name)
    };
    WorldControllerRenderCamera();           // 0x00432e60
    virtual void CreateSceneRoot();          // 0x00: 0x00433260
    virtual void CreateCameraRoot(const RenderView* pView);   // 0x04: 0x00433320
    virtual ~WorldControllerRenderCamera();  // 0x08: 0x00432f10
    virtual void Initialize(const RenderView* pView);         // 0x0C: 0x00433030
    virtual void SetView(const RenderView* pView);   // 0x10: 0x00433810
    virtual void Release();                  // 0x14: 0x004331b0

    NiRenderer* m_pRenderer;                 // +0x04
    NiPointer<NiNode> m_spRoot;              // +0x08
    NiPointer<NiNode> m_spCameraRoot;        // +0x0C
    CameraData m_kCameraData;                // +0x10

    // Puts the camera's branch last, so that it is drawn after the scene.
    void MoveCameraRootToEnd();              // 0x00433610
    NiRenderer* GetRenderer() { return m_pRenderer; }
    CameraData* GetCameraData();             // 0x004c9560: &m_kCameraData
};
MW_ASSERT_SIZE(WorldControllerRenderCamera, 0x2C);

class WorldController {
public:
    float GetFloatGameSetting(int iGameSetting);   // 0x0040f950
    void AddGlobalScript(Script* pScript, Reference* pReference);   // 0x0040fa80
    void RemoveGlobalScript(Script* pScript);     // 0x0040fb00
    bool IsGlobalScriptRunning(Script* pScript);   // 0x0040fb90
    int GetGlobalScriptTarget(Script* pScript);    // 0x0040fa30: working name
    void ProcessGlobalScripts();                   // 0x0040fbe0
    MobilePlayer* GetMobilePlayer();               // 0x0040ff20
    // Lights a model in the colour of the enchantment's first effect. Working name.
    void AddEnchantmentGlow(NiNode* pNode, class Enchantment* pEnchantment);   // 0x00410b00
    float GetDeltaTime() { return m_fDeltaTime; }  // 0x0050f590 out of line
    float GetLightFlickerSimTicks() { return m_fLightFlickerSimTicksToSimulate; }
    float GetProjectionDistance() { return m_fProjectionDistance; }
    NiNode* GetCursorNode() { return m_pNodeCursor; }
    bool GetMenuMode();                            // 0x0050f900: m_bFlagMenuMode
    bool GetShowSubtitles();                       // 0x0050f8f0: m_bShowSubtitles
    Fader* GetTransitionFader();                   // 0x0050f780: m_pTransitionFader
    Fader* GetSunglareFader();                     // 0x0050f7a0: m_pSunglareFader
    Fader* GetWerewolfFader();                     // 0x0050f8e0: m_pWerewolfFader
    float GetGameHoursPassed();                    // 0x0040ff30: by this frame; working name
    void ForgetItemData(ItemData* pItemData);      // 0x00410740: working name; forgets references to an item data
    // The setting's raw value: a long, or a string setting's char*.
    long GetGameSettingValue(int iGameSetting);    // 0x0040f930
    // Sets m_bShowSubtitles and writes it to the settings file. Working name.
    void SetShowSubtitles(bool bShow);             // 0x00411970
    void FlashHitFader(float fUnused);             // 0x004117d0: working name; flashes the hit fader (the player was hurt)
    void UpdateScreenFaders();                     // 0x00411750: working name
    void RefreshMapMenu();                         // 0x00420400: working name
    void CreateFilters();                          // 0x00411400 (MWSE)
    void InitializePlayer();                       // 0x0040f130: working name
    // Give an effect's node the textures of a magic effect or a source. Working names.
    void ApplyEffectTexture(NiNode* pNode, int iEffectID);                // 0x00410a70
    void ApplySourceTexture(NiNode* pNode, MagicSourceInstance* pSource); // 0x00410b90
    void RemoveEffectTexture(class NiNode* pNode);                         // 0x00410c30
    // The cursor stays hidden while m_bCursorOff is set.
    void SetCursorHidden(bool bHidden);            // 0x004106c0
    void ClearRecharger();                         // 0x00410700
    void RechargerAddItem(Object* pItem, Enchantment* pEnchantment, ItemData* pItemData);   // 0x00410790
    // Picks a random battle (0) or explore track into the string buffer.
    bool SelectNextMusicTrack(int iSituation);                  // 0x00410ea0
    void PlayEventMusic(const char* pcPath, bool bCrossfade);   // 0x00410fa0
    float GetSimulationTimestamp();                // 0x00411000: hours since the start of year 0
    void UpdateTiming();                           // 0x00453610
    // The sound an item makes when it is picked up (0) or put down (1), at
    // pReference if there is one (MWSE playItemUpDownSound).
    void PlayItemUpDownSound(BaseObject* pItem, int iState, Reference* pReference);   // 0x00411050
    // Working names for those below, unless MWSE has them.
    // Starts everything that does not need the game's data: input, menus,
    // cursors, sound.
    void Initialize(int iUnused, int iViewWidth);  // 0x0040e4b0
    void InitializeAudio();                        // 0x0040e6d0
    // Creates the data handler, and what needs it. The nodes go to its constructor.
    void InitDataHandler(NiNode* pA, NiNode* pB, NiNode* pC, NiNode* pD, NiNode* pE);   // 0x0040e790 (MWSE)
    void InitGlobals();                            // 0x0040e920 (MWSE)
    // Tells the cameras and menus how large the view is.
    void SetViewWidth(int iViewWidth);             // 0x0040f2a0
    // Detaches everything below a node, leaves first.
    static void DetachAllChildren(NiNode* pNode);  // 0x0040f4f0
    void LoadFonts();                              // 0x0040f190: the three fonts named in Morrowind.ini
    void LoadSoundsAndEffects();                   // 0x0040eec0: those the code itself uses
    void EnterFrame();                             // 0x0040f610 (MWSE: mainLoopBeforeInput)
    void UpdateEventMusic();                       // 0x0040f7c0: picks title, explore or battle music
    void ResolveScriptReferences();                // 0x0040fc40: after loading a game
    void TickClock();                              // 0x0040ff50 (MWSE)
    void UpdateRechargingItems(float fSeconds);    // 0x004107f0
    void AnimateEnchantedItemEffect();             // 0x00410960
    void LoadEnchantedItemEffect();                // 0x00410c60
    // Turns the faders off while something else covers the screen; calls nest.
    void SuspendFaders(bool bSuspend);             // 0x004117f0
    // Removes the corpses whose time is up, or with bAll every corpse. Returns whether there were any.
    bool RemoveExpiredCorpses(bool bAll);          // 0x004119c0
    void DeactivateAllMobiles();                   // 0x00411b10
    // Adds to or replaces the vertex colours of every mesh under a node.
    void SetVertexColors(NiNode* pNode, PackedColor kColor, bool bSetColor, bool bSetAlpha, bool bAdd);   // 0x0040fcd0

    WorldController* InitTiming();                 // 0x004535d0: working name; clears and sets the frame timing fields
    void UpdateDeltaTime();                        // 0x00453630 (MWSE: updateDeltaTime)

    int m_iFramesSinceLastFPSMeasure;        // +0x000
    int m_iFramesPerFPSMeasure;              // +0x004
    float m_fLightFlickerSimTickRate;        // +0x008
    float m_fMinFPS;                         // +0x00C
    float m_fMaxFPS;                         // +0x010
    float m_fFramesPerSecond;                // +0x014
    float m_fLightFlickerSimTicksToSimulate; // +0x018
    float m_fLightFlickerSimTicksSmoothed;   // +0x01C
    unsigned int m_uiSystemTimeMillis;       // +0x020
    unsigned int m_uiLastFrameTimeMillis;    // +0x024
    unsigned int m_uiLastFPSMeasureTimeMillis; // +0x028
    float m_fDeltaTime;                      // +0x02C
    NiRenderer* m_pRenderer;                 // +0x030
    AudioController* m_pAudioController;    // +0x034
    char m_pad038[0x40 - 0x38];
    void* m_apFonts[3];                      // +0x040
    InputController* m_pInputController;    // +0x04C
    MouseController* m_pMouseController;    // +0x050
    Script* m_pScriptCompileAndRun;          // +0x054
    WeatherController* m_pWeatherController; // +0x058
    MobManager* m_pMobManager;               // +0x05C
    KillCounter* m_pPlayerKills;             // +0x060
    JournalHTML* m_pJournalHTML;             // +0x064
    SplashController* m_pSplashController;   // +0x068
    QuestList* m_pJournalController;         // +0x06C: the quests
    MagicInstanceController* m_pMagicInstanceController;   // +0x070
    VFXManager* m_pVFXManager;               // +0x074
    int m_iViewWidth;                        // +0x078
    int m_iViewHeight;                       // +0x07C
    int m_iBitDepth;                         // +0x080
    int m_bShadows;                          // +0x084
    float m_fHelpDelay;                      // +0x088
    unsigned char m_ucHudStyle;              // +0x08C
    float m_fMenuAlpha;                      // +0x090
    bool m_bCursorOff;                       // +0x094
    float m_fAIDistanceScale;                // +0x098
    float m_fDifficulty;                     // +0x09C
    unsigned int m_uiWerewolfFOV;            // +0x0A0: the script code converts it as unsigned
    float m_fProjectionDistance;             // +0x0A4
    GlobalVariable* m_pGvarGameHour;         // +0x0A8
    GlobalVariable* m_pGvarYear;             // +0x0AC
    GlobalVariable* m_pGvarMonth;            // +0x0B0
    GlobalVariable* m_pGvarDay;              // +0x0B4
    GlobalVariable* m_pGvarDaysPassed;       // +0x0B8
    GlobalVariable* m_pGvarTimescale;        // +0x0BC
    GlobalVariable* m_pGvarCharGenState;     // +0x0C0
    GlobalVariable* m_pGvarMonthsToRespawn;  // +0x0C4
    void* m_hWndParent;                      // +0x0C8
    void* m_hWnd;                            // +0x0CC
    void* m_hInstance;                       // +0x0D0
    bool m_bFlagEventMenuModeOn;             // +0x0D4
    bool m_bFlagEventMenuModeOff;            // +0x0D5
    bool m_bFlagMenuMode;                    // +0x0D6
    bool m_bFlagUnknownD7;                   // +0x0D7
    bool m_bCollisionEnabled;                // +0x0D8
    bool m_bShowActorCollisionBoxes;         // +0x0D9
    char m_cDisableAI;                       // +0x0DA
    bool m_bStopGameLoop;                    // +0x0DB
    bool m_abFlagUnknownDC[0xE0 - 0xDC];     // +0x0DC: [1] is set for the message after a jail sentence
    bool m_bFlagTeleportingDisabled;         // +0x0E0
    bool m_bFlagLevitationDisabled;          // +0x0E1
    bool m_bUseBestAttack;                   // +0x0E2
    bool m_bQuickSaveWhenResting;            // +0x0E3
    bool m_abFlagUnknownE4[0xE7 - 0xE4];     // +0x0E4: [2] is set when the player picks the quick start
    bool m_bShaderWaterReflectsTerrain;      // +0x0E7
    float m_fMouseSensitivity;               // +0x0E8
    float m_fHorzSensitivity;                // +0x0EC
    int m_iShaderWaterReflectUpdate;         // +0x0F0
    NiNode* m_pNodeCursor;                   // +0x0F4
    WorldControllerRenderCamera m_kSplashscreenCamera;   // +0x0F8
    WorldControllerRenderCamera m_kWorldCamera;          // +0x124
    WorldControllerRenderCamera m_kArmCamera;            // +0x150
    WorldControllerRenderCamera m_kMenuCamera;           // +0x17C
    char m_aCharacterRenderTarget[0x84];                 // +0x1A8: a WorldControllerRenderTarget (render_target.h)
    char m_aMapRenderTargetHead[0x40];                   // +0x22C: a render target, not declared yet
    int m_iMapImageWidth;                                // +0x26C
    int m_iMapImageHeight;                               // +0x270
    char m_aMapRenderTargetTail[0x84 - 0x48];            // +0x274
    WorldControllerRenderCamera m_kShadowCamera;         // +0x2B0
    class ShadowManager* m_pShadowManager;   // +0x2DC
    void* m_pMapController;                  // +0x2E0
    MenuController* m_pMenuController;       // +0x2E4
    InventoryData* m_pInventoryData;         // +0x2E8
    Sound* m_pSoundWeaponSwish;              // +0x2EC
    Sound* m_pSoundLightArmorHit;            // +0x2F0
    Sound* m_pSoundMediumArmorHit;           // +0x2F4
    Sound* m_pSoundHeavyArmorHit;            // +0x2F8
    Sound* m_pSoundHealthDamage;             // +0x2FC
    Sound* m_pSoundDrown;                    // +0x300
    Sound* m_pSoundDrowningDamage;           // +0x304
    Sound* m_pSoundHandToHandHit;            // +0x308
    Sound* m_pSoundHandToHandHit2;           // +0x30C
    Sound* m_pSoundMiss;                     // +0x310
    Sound* m_pSoundCriticalDamage;           // +0x314
    Sound* m_pSoundDefaultLand;              // +0x318
    Sound* m_pSoundDefaultLandWater;         // +0x31C
    Sound* m_pSoundMenuClick;                // +0x320
    Sound* m_pSoundMenuSize;                 // +0x324
    Sound* m_pSoundItemRepair;               // +0x328
    Cell* m_pStartingCell;                   // +0x32C
    float m_fDeadFloatScale;                 // +0x330
    // Above zero, actors that stand still look for collisions too. A cell change
    // adds two, a collision on the ground takes one off. Working name.
    unsigned char m_ucForcedCollisions;      // +0x334
    char m_pad335[3];
    IteratedList* m_pGlobalScripts;          // +0x338
    IteratedList* m_pAllMobileActors;        // +0x33C
    IteratedList* m_pRechargingItems;        // +0x340
    bool m_bShowSubtitles;                   // +0x344
    int m_iCountMusicTracksBattle;           // +0x348
    int m_iCountMusicTracksExplore;          // +0x34C
    int m_iMusicSituation;                   // +0x350
    Fader* m_pTransitionFader;               // +0x354
    Fader* m_pBlindnessFader;                // +0x358
    Fader* m_pSunglareFader;                 // +0x35C
    Fader* m_pHitFader;                      // +0x360
    Fader* m_pWerewolfFader;                 // +0x364
    bool m_bEnchantedItemEffectCreated;      // +0x368
    // The moving shine of enchanted items. It stays on a reference's node when
    // its lighting is rebuilt (DataHandler::UpdateLightingForReference).
    NiPointer<TextureEffect> m_spEnchantedItemEffect;                  // +0x36C
    NiPointer<SourceTexture>* m_pEnchantedItemEffectTextures;          // +0x370: ENCHANTED_ITEM_FRAMES of them
};
MW_ASSERT_SIZE(WorldController, 0x374);
MW_ASSERT_OFFSET(WorldController, m_fDeltaTime, 0x2C);
MW_ASSERT_OFFSET(WorldController, m_pInputController, 0x4C);
MW_ASSERT_OFFSET(WorldController, m_pMagicInstanceController, 0x70);
MW_ASSERT_OFFSET(WorldController, m_kMenuCamera, 0x17C);
MW_ASSERT_OFFSET(WorldController, m_pShadowManager, 0x2DC);
MW_ASSERT_OFFSET(WorldController, m_pGvarGameHour, 0xA8);
MW_ASSERT_OFFSET(WorldController, m_bFlagMenuMode, 0xD6);
MW_ASSERT_OFFSET(WorldController, m_pMenuController, 0x2E4);
MW_ASSERT_OFFSET(WorldController, m_pGlobalScripts, 0x338);
MW_ASSERT_OFFSET(WorldController, m_iMusicSituation, 0x350);
MW_ASSERT_OFFSET(WorldController, m_spEnchantedItemEffect, 0x36C);

extern WorldController* g_pWorldController;   // 0x007c67dc

#endif // GAME_WORLD_CONTROLLER_H
