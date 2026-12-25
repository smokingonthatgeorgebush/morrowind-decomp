// TES3::WorldController: the game's main controller (MWSE layout).
#ifndef GAME_WORLD_CONTROLLER_H
#define GAME_WORLD_CONTROLLER_H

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

// Game setting (GMST) indices used by the decompiled code.
enum GameSettingID {
    GMST_sActorInCombat = 0x3D,           // "This character is in combat."
    GMST_sKeyUsed = 0x1CE,                // "used to open lock."
    GMST_fFatigueReturnBase = 0x3F0,
    GMST_fFatigueReturnMult = 0x3F1,
    GMST_fDispCrimeMod = 0x46D,
    GMST_sWerewolfRefusal = 0x24E,        // "You cannot do this as a werewolf."
    GMST_iCrimeThreshold = 0x498,
    GMST_iFightDistanceBase = 0x49E,
    GMST_fFightDistanceMultiplier = 0x49F,
    GMST_fIdleChanceMultiplier = 0x4AA,
    GMST_fAIMagicSpellMult = 0x4C2,
    GMST_fAIRangeMagicSpellMult = 0x4C3,
    GMST_fAIFleeHealthMult = 0x4C6,
    GMST_fAIFleeFleeMult = 0x4C7,
    GMST_iWereWolfLevelToAttack = 0x4DE,
    GMST_iWereWolfFleeMod = 0x4E0,
    GMST_fCrimeGoldDiscountMult = 0x49A,
    GMST_fCrimeGoldTurnInMult = 0x49B,
    GMST_iGreetDistanceMultiplier = 0x4A7,
    GMST_fMagicSunBlockedMult = 0x5D7,
    GMST_fCorpseClearDelay = 0x435,
    GMST_fCorpseRespawnDelay = 0x436,
    GMST_sNotifyMessage13 = 0x209,        // "Beast races can not wear full helmets."
    GMST_sNotifyMessage14 = 0x20A,        // "Beast races can not wear boots."
    GMST_sNotifyMessage15 = 0x20B,        // "Beast races can not wear shoes."
    GMST_sNotifyMessage32 = 0x21D,        // "Only soul gems with a soul can be put in the soulgem slot."
    GMST_sInventoryMessage1 = 0x277,      // "You can not equip objects whose health is less then one!"
    GMST_sInventoryMessage2 = 0x278,      // "You can not repair items duing battle!"
    GMST_sInventoryMessage3 = 0x279,      // "You can not make potions during battle!"
    GMST_sInventoryMessage4 = 0x27A,      // "You can not read duing battle!"
    GMST_sInventoryMessage5 = 0x27B,      // "You can not use soul gems duing battle!"
    GMST_sInventoryMenu1 = 0x2A5,         // "You can't equip items being bartered!"
    GMST_sDoYouWantTo = 0x325,
    GMST_sRechargeEnchantment = 0x326,
    GMST_sMakeEnchantment = 0x327,
    GMST_sSkillHandtohand = 0x39A,
    GMST_fMinWalkSpeedCreature = 0x3BB,
    GMST_fMaxWalkSpeedCreature = 0x3BC,
    GMST_fEncumberedMoveEffect = 0x3BD,
    GMST_fBaseRunMultiplier = 0x3BE,
    GMST_fAthleticsRunBonus = 0x3BF,
    GMST_fSwimRunBase = 0x3C8,
    GMST_fSwimRunAthleticsMult = 0x3CA,
    GMST_fMinFlySpeed = 0x3CF,
    GMST_fMaxFlySpeed = 0x3D0,
    GMST_fLightMaxMod = 0x3E4,
    GMST_fMedMaxMod = 0x3E5,
    GMST_iBaseArmorSkill = 0x3E8,
    GMST_fEncumbranceStrMult = 0x438,
    GMST_fFatigueBase = 0x3EE,
    GMST_fFatigueMult = 0x3EF,
    GMST_fFatigueAttackBase = 0x3F3,
    GMST_iLevelupTotal = 0x440,
    GMST_fFatigueAttackMult = 0x3F4,
    GMST_fWeaponFatigueMult = 0x3F5,
    GMST_fFatigueBlockBase = 0x3F6,
    GMST_fFatigueBlockMult = 0x3F7,
    GMST_fWeaponFatigueBlockMult = 0x3F8,
    GMST_fFatigueRunBase = 0x3F9,
    GMST_fFatigueRunMult = 0x3FA,
    GMST_fFatigueJumpBase = 0x3FB,
    GMST_fFatigueJumpMult = 0x3FC,
    GMST_fEffectCostMult = 0x40D,
    GMST_fAudioMaxDistanceMult = 0x4D1,
    GMST_fDifficultyMult = 0x4D4,
    GMST_sKilledEssential = 0x2FD,
    GMST_iVoiceHitOdds = 0x45E,
    GMST_iPickMinChance = 0x465,
    GMST_iPickMaxChance = 0x466,
    GMST_fPickPocketMod = 0x4C8,
    GMST_fSpecialSkillBonus = 0x489,
    GMST_fMajorSkillBonus = 0x48A,
    GMST_fMinorSkillBonus = 0x48B,
    GMST_fMiscSkillBonus = 0x48C,
    GMST_fWereWolfSilverWeaponDamageMult = 0x4D6,
    GMST_sMagicTargetResistsWeapons = 0x5AC,
    GMST_fSwimHeightScale = 0x3CB,
    // By the names of the crimes they are used for.
    GMST_iCrimeKilling = 0x493,
    GMST_iCrimeAttack = 0x494,
    GMST_fCrimeStealing = 0x495,
    GMST_iCrimePickPocket = 0x496,
    GMST_iCrimeTresspass = 0x497,
    GMST_iWereWolfBounty = 0x4D7,
    GMST_sCrimeMessage = 0x2FE,
    GMST_fHoldBreathTime = 0x3CC,
    GMST_fSuffocationDamage = 0x3CE,
    // Working names: a creature's weapon damage per point of combat skill.
    GMST_fCreatureWeaponDamageMinMult = 0x403,
    GMST_fCreatureWeaponDamageMaxMult = 0x404,
    GMST_sTeleportDisabled = 0x241,
    GMST_sMagicBoundCuirassID = 0x5CD,
    GMST_sMagicBoundHelmID = 0x5CE,
    GMST_sMagicBoundBootsID = 0x5CF,
    GMST_sMagicBoundShieldID = 0x5D0,
    GMST_sMagicBoundLeftGauntletID = 0x5D1,
    GMST_sMagicBoundRightGauntletID = 0x5D2
};

// An enchanted item regaining charge.
struct RechargingItem {
    Object* m_pItem;                 // +0x00
    Enchantment* m_pEnchantment;     // +0x04
    ItemData* m_pItemData;           // +0x08
};
MW_ASSERT_SIZE(RechargingItem, 0x0C);

// Days in the year before each month starts.
extern short g_asCumulativeMonthDays[];   // 0x00775e56

// A camera and the scene it renders (MWSE WorldControllerRenderCamera).
struct WorldControllerRenderCamera {
    struct CameraData {
        NiPointer<NiCamera> m_spCamera;      // +0x00
        NiPointer<NiNode> m_spUnknown04;     // +0x04
        float m_fFOVDegrees;                 // +0x08
        float m_fNearPlaneDistance;          // +0x0C
        float m_fFarPlaneDistance;           // +0x10
        unsigned int m_uiViewportWidth;      // +0x14
        unsigned int m_uiViewportHeight;     // +0x18

        NiPointer<NiCamera> GetCamera();     // 0x00430f70 (folded)
        void UpdateFrustum();                // 0x00404960
        void SetFOV(float fDegrees);         // 0x0050f8c0 (MWSE name)
    };
    void* m_pVTable;                         // +0x00
    NiPointer<NiRenderer> m_spRenderer;      // +0x04
    NiPointer<NiNode> m_spRoot;              // +0x08
    NiPointer<NiNode> m_spCameraRoot;        // +0x0C
    CameraData m_kCameraData;                // +0x10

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
    float GetDeltaTime() { return m_fDeltaTime; }  // 0x0050f590 out of line
    bool GetMenuMode();                            // 0x0050f900: m_bFlagMenuMode
    bool GetShowSubtitles();                       // 0x0050f8f0: m_bShowSubtitles
    Fader* GetTransitionFader();                   // 0x0050f780: m_pTransitionFader
    Fader* GetSunglareFader();                     // 0x0050f7a0: m_pSunglareFader
    Fader* GetWerewolfFader();                     // 0x0050f8e0: m_pWerewolfFader
    float FUN_0040ff30();                          // 0x0040ff30: working name
    void ForgetItemData(ItemData* pItemData);      // 0x00410740: working name; forgets references to an item data
    // The setting's raw value: a long, or a string setting's char*.
    long GetGameSettingValue(int iGameSetting);    // 0x0040f930
    // Sets m_bShowSubtitles and writes it to the settings file. Working name.
    void SetShowSubtitles(bool bShow);             // 0x00411970
    void FlashHitFader(float fUnused);             // 0x004117d0: working name; flashes the hit fader (the player was hurt)
    void UpdateScreenFaders();                     // 0x00411750: working name
    void RefreshMapMenu();                         // 0x00420400: working name
    void InitializePlayer();                       // 0x0040f130: working name
    // Give an effect's node the textures of a magic effect or a source. Working names.
    void ApplyEffectTexture(class NiNode* pNode, void* pMagicEffect);      // 0x00410a70
    void ApplySourceTexture(class NiNode* pNode, void* pSource);           // 0x00410b90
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
    void* m_pRenderer;                       // +0x030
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
    char m_pad0DC[0xE0 - 0xDC];
    bool m_bFlagTeleportingDisabled;         // +0x0E0
    bool m_bFlagLevitationDisabled;          // +0x0E1
    bool m_bUseBestAttack;                   // +0x0E2
    bool m_bQuickSaveWhenResting;            // +0x0E3
    char m_pad0E4[0xE7 - 0xE4];
    bool m_bShaderWaterReflectsTerrain;      // +0x0E7
    float m_fMouseSensitivity;               // +0x0E8
    float m_fHorzSensitivity;                // +0x0EC
    int m_iShaderWaterReflectUpdate;         // +0x0F0
    NiNode* m_pNodeCursor;                   // +0x0F4
    WorldControllerRenderCamera m_kSplashscreenCamera;   // +0x0F8
    WorldControllerRenderCamera m_kWorldCamera;          // +0x124
    WorldControllerRenderCamera m_kArmCamera;            // +0x150
    WorldControllerRenderCamera m_kMenuCamera;           // +0x17C
    char m_aCharacterRenderTarget[0x84];                 // +0x1A8: a render target, not declared yet
    char m_aMapRenderTargetHead[0x40];                   // +0x22C: a render target, not declared yet
    int m_iMapImageWidth;                                // +0x26C
    int m_iMapImageHeight;                               // +0x270
    char m_aMapRenderTargetTail[0x84 - 0x48];            // +0x274
    WorldControllerRenderCamera m_kShadowCamera;         // +0x2B0
    void* m_pShadowManager;                  // +0x2DC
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
    char m_pad334[4];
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
    int m_iUnknown368;                       // +0x368
    // The one dynamic light a reference's node keeps when its lighting is
    // rebuilt (DataHandler::UpdateLightingForReference). Working name.
    NiDynamicEffect* m_pKeptLight;           // +0x36C
};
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
MW_ASSERT_OFFSET(WorldController, m_pKeptLight, 0x36C);

extern WorldController* g_pWorldController;   // 0x007c67dc

#endif // GAME_WORLD_CONTROLLER_H
