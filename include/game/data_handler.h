// TES3::DataHandler and the loaded game data it owns (NonDynamicData).
#ifndef GAME_DATA_HANDLER_H
#define GAME_DATA_HANDLER_H

#include <game/critical_section.h>
#include <game/magic_effect.h>
#include <game/skill.h>

class Cell;
class Class;
class Dialogue;
class Faction;
class GameSetting;
class GlobalVariable;
class MagicEffect;
class NiProperty;
class NiSourceTexture;
class Object;
class Race;
class Reference;
class ReferenceList;
class Region;
class Script;
class Sound;
class StlList;
class TES3File;
class WaterController;

// Loaded meshes, shared by path.
class MeshData {
public:
    NiNode* LoadMesh(const char* pcPath);   // 0x004ee0a0
};

// MWSE ObjectMapContainer: a NetImmerse hash map from id to object.
class ObjectMapContainer {
public:
    void Remove(const char* pcID);          // 0x00481e10
    BaseObject* Find(const char* pcID);     // 0x00481eb0

    void* m_pMap;                           // +0x00
};

// The loaded game data (MWSE layout). Most lists hold the records of one
// type; the objects themselves are linked through Object's collection
// fields in m_pObjects.
class NonDynamicData {
public:
    void DeleteObject(Object* pObject);                        // 0x004b8b20
    BaseObject* ResolveObject(const char* pcID);               // 0x004b8b60
    Reference* ResolveReferenceBySourceID(unsigned int uiSourceID);   // 0x004b9180
    MagicEffect* GetMagicEffect(int iEffectID);                // 0x004ba590
    Race* FindRace(const char* pcID);                          // 0x004ba5c0
    Region* GetRegionById(const char* pcID);                   // 0x004ba610
    Class* FindClass(const char* pcID);                        // 0x004ba6b0
    Script* FindScriptByName(const char* pcID);                // 0x004ba700
    Faction* FindFaction(const char* pcID);                    // 0x004ba750
    Sound* FindSound(const char* pcID);                        // 0x004ba7a0
    GlobalVariable* FindGlobalVariable(const char* pcID);      // 0x004ba820
    Dialogue* FindDialogue(const char* pcID);                  // 0x004ba8d0
    Cell* GetCellByGrid(int iX, int iY);                       // 0x004baa10
    TES3File* GetGameFile(const char* pcName);                 // 0x004baf80
    const char* GetBaseAnimationFile(int iSex, int iFirstPerson);   // 0x004c2720

    int m_iActiveModCount;                         // +0x0000
    TES3File* m_pSaveGameDuringLoadSave;           // +0x0004
    TES3File* m_pLastLoadedOrSavedGame;            // +0x0008
    ReferenceList* m_pObjects;                     // +0x000C: every Object, linked like references
    ReferenceList* m_pSpells;                      // +0x0010: Spell
    MeshData* m_pMeshData;                         // +0x0014
    GameSetting** m_ppGameSettings;                // +0x0018
    IteratedList* m_pRaces;                        // +0x001C
    IteratedList* m_pLandTextures;                 // +0x0020
    IteratedList* m_pClasses;                      // +0x0024
    IteratedList* m_pFactions;                     // +0x0028
    IteratedList* m_pScripts;                      // +0x002C
    IteratedList* m_pSounds;                       // +0x0030
    IteratedList* m_pSoundGenerators;              // +0x0034
    IteratedList* m_pGlobals;                      // +0x0038
    IteratedList* m_pDialogues;                    // +0x003C
    IteratedList* m_pRegions;                      // +0x0040
    IteratedList* m_pBirthsigns;                   // +0x0044
    IteratedList* m_pStartScripts;                 // +0x0048
    Skill m_akSkills[SKILL_COUNT];                 // +0x004C
    MagicEffect m_akMagicEffects[143];             // +0x05C8
    StlList* m_pLights;                            // +0x9DB8
    void* m_apBaseAnimationGroups[4][150];         // +0x9DBC
    NiPointer<NiNode> m_aspBaseSkeletons[4];       // +0xA71C
    void* m_apBaseAnimations[4];                   // +0xA72C
    void* m_apBaseBeastAnimationGroups[3][150];    // +0xA73C
    NiPointer<NiNode> m_aspBaseBeastSkeletons[3];  // +0xAE44
    void* m_apBaseBeastAnimations[3];              // +0xAE50
    NiPointer<NiProperty> m_spCollisionWireframeProperty;   // +0xAE5C
    StlList* m_pGameFiles;                         // +0xAE60: TES3File
    TES3File* m_apActiveMods[256];                 // +0xAE64
    StlList* m_pCells;                             // +0xB264: Cell
    ObjectMapContainer* m_pAllObjectsById;         // +0xB268
    ObjectMapContainer* m_pAllDialoguesById;       // +0xB26C
    char m_szDataFilesPath[260];                   // +0xB270
    char m_cUnknownB374;                           // +0xB374
    bool m_bIsSavingOrLoading;                     // +0xB375
    // MWSE's name. While it is clear, records read their descriptions from
    // their source files when first asked.
    bool m_bIsModifyingMasters;                    // +0xB376
    char m_acUnknownB377[3];                       // +0xB377
    bool m_bAllSavegameMastersMatchLoadOrder;      // +0xB37A
    IteratedList* m_pInitiallyLoadedObjects;       // +0xB37C
    NiPointer<NiSourceTexture> m_spMapTexture;     // +0xB380
    Reference* m_pPlayerSaveGame;                  // +0xB384
    CriticalSection m_kSoundsCriticalSection;      // +0xB388
};
MW_ASSERT_OFFSET(NonDynamicData, m_akSkills, 0x4C);
MW_ASSERT_OFFSET(NonDynamicData, m_akMagicEffects, 0x5C8);
MW_ASSERT_OFFSET(NonDynamicData, m_pLights, 0x9DB8);
MW_ASSERT_OFFSET(NonDynamicData, m_aspBaseSkeletons, 0xA71C);
MW_ASSERT_OFFSET(NonDynamicData, m_spCollisionWireframeProperty, 0xAE5C);
MW_ASSERT_OFFSET(NonDynamicData, m_pGameFiles, 0xAE60);
MW_ASSERT_OFFSET(NonDynamicData, m_pCells, 0xB264);
MW_ASSERT_OFFSET(NonDynamicData, m_bIsSavingOrLoading, 0xB375);
MW_ASSERT_OFFSET(NonDynamicData, m_kSoundsCriticalSection, 0xB388);
MW_ASSERT_SIZE(NonDynamicData, 0xB3AC);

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
