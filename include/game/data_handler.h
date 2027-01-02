// TES3::DataHandler and the loaded game data it owns (NonDynamicData).
#ifndef GAME_DATA_HANDLER_H
#define GAME_DATA_HANDLER_H

#include <game/critical_section.h>
#include <game/iterated_list.h>
#include <game/magic_effect.h>
#include <game/skill.h>
#include <game/stl_list.h>
#include <ni/NiTMap.h>

class Birthsign;
class Cell;
class NiTriShape;
class Static;
class Class;
class Creature;
class Dialogue;
class Faction;
class GameSetting;
class GlobalVariable;
class MagicEffect;
class MeshData;
class NiPoint3;
class NiProperty;
class NiWireframeProperty;
class NiSourceTexture;
class Object;
class Race;
class Reference;
class ReferenceList;
class Region;
class Script;
class Sound;
class TES3File;
class WaterController;

// MWSE ObjectMapContainer: a NetImmerse hash map from id to object.
class ObjectMapContainer {
public:
    ObjectMapContainer(int iSize);          // 0x00481c60
    ~ObjectMapContainer();                  // 0x00481d10
    void Add(const char* pcID, BaseObject* pObject);   // 0x00481d80
    void Remove(const char* pcID);          // 0x00481e10
    BaseObject* Find(const char* pcID);     // 0x00481eb0
    void Clear();                           // 0x00481f00

    NiTMapBase<const char*, BaseObject*>* m_pMap;   // +0x00
};

// The loaded game data (MWSE layout). Most lists hold the records of one
// type; the objects themselves are linked through Object's collection
// fields in m_pObjects.
class NonDynamicData {
public:
    NonDynamicData();                                          // 0x004b7900
    ~NonDynamicData();                                         // 0x004b7f70
    bool IsSavingOrLoading() { return m_bIsSavingOrLoading; }
    StlList* GetGameFiles() { return m_pGameFiles; }
    MeshData* GetMeshData() { return m_pMeshData; }
    IteratedList* GetGlobals() { return m_pGlobals; }
    IteratedList* GetLandTextures() { return m_pLandTextures; }
    void DeleteObject(Object* pObject);                        // 0x004b8b20
    // Working name.
    Reference* CreateReference(Object* pObject, class NiPoint3* pPosition, class NiPoint3* pOrientation);   // 0x004c1320
    // A new reference, or pExisting set up again, with its model loaded; with
    // bAddToCell it is put in the cell at the position. Working name.
    Reference* CreateReferenceWithModel(BaseObject* pObject, const class NiPoint3& kPosition, const NiPoint3& kOrientation,
                                        bool bAddToCell, Reference* pExisting);   // 0x004c1570
    BaseObject* ResolveObject(const char* pcID);               // 0x004b8b60
    // The record tag of whatever has this ID (an object, race, class, cell,
    // sound...), or 0 when the ID is free. Working name.
    int GetTypeOfID(const char* pcID);                         // 0x004b9a80
    // Adds a new object under its own ID, or a generated one when it has none;
    // false when there is no object or its ID is taken.
    bool AddNewObject(BaseObject* pObject);                    // 0x004b8980
    // Puts a reference to the object in a cell: a new one, or pReference set up
    // again. Without a cell the exterior one at the position is used, made when
    // there is none yet. Working name.
    Reference* PlaceReference(PhysicalObject* pObject, NiPoint3* pPosition, NiPoint3* pOrientation, bool& rbCellCreated,
                              Reference* pReference, Cell* pCell);   // 0x004c0e80
    bool AddReferenceToCell(Cell* pCell, Reference* pReference);   // 0x004c17f0: working name
    Reference* FindFirstInstanceOfObjectId(const char* pcID);   // 0x004b8f50
    Reference* ResolveReferenceBySourceID(unsigned int uiSourceID);   // 0x004b9180
    // The first live reference to the object, else the first deleted one.
    Reference* FindReferenceInWorld(BaseObject* pObject);      // 0x004b90f0
    // For an actor or container id without a live reference, tries its first
    // instance as well.
    Reference* FindFirstInstanceOfObjectID(const char* pcID);  // 0x004b8f50
    // The list node of the exterior cell at the grid position. Working names.
    StlList::Node* FindExteriorCellNode(int iGridX, int iGridY);   // 0x004baa80
    void CloseGameFiles();                                     // 0x004b8940
    // Lists the masters and plugins in the folder, masters first and each kind
    // by date, and drops the files that are gone. The name is from the original.
    int BuildFileList(const char* pcDataFilesPath);            // 0x004babe0
    // How many files are of a kind (0 to 4).
    int CountGameFiles(int iKind);                             // 0x004bafe0
    Skill* GetSkill(int iSkill);                               // 0x004ba570: 0 out of range
    MagicEffect* GetMagicEffect(int iEffectID);                // 0x004ba590
    Race* FindRace(const char* pcID);                          // 0x004ba5c0
    Region* GetRegionById(const char* pcID);                   // 0x004ba610
    Birthsign* FindBirthsign(const char* pcID);                // 0x004ba660
    Class* FindClass(const char* pcID);                        // 0x004ba6b0
    Script* FindScriptByName(const char* pcID);                // 0x004ba700
    Faction* FindFaction(const char* pcID);                    // 0x004ba750
    Sound* FindSound(const char* pcID);                        // 0x004ba7a0
    GlobalVariable* FindGlobalVariable(const char* pcID);      // 0x004ba820
    Dialogue* FindDialogue(const char* pcID);                  // 0x004ba8d0
    // Topics already known by id are not added again.
    void AddDialogue(Dialogue* pDialogue);                     // 0x004ba8f0
    void SaveObjectRecord(BaseObject* pObject, bool bToMaster);    // writes the object's record
    Cell* GetCellByIndex(unsigned int uiIndex);                // 0x004ba950
    Cell* GetCellByName(const char* pcName);                   // 0x004ba9b0
    // Marks every exterior cell whose name starts with pcName.
    void ShowLocationOnMap(const char* pcName);                // 0x004c8480
    void DrawCellMapMarker(Cell* pCell, int iUnknown);         // 0x004c8540
    // Throws away the cloned contents of respawning containers, and empties
    // the respawning containers placed in the cells.
    void RespawnContainers();                                  // 0x004c3b00
    // True for the starting cell and, outdoors, the cells next to it. Working name.
    bool IsCellNearStartingCell(Cell* pCell);                  // 0x004c4050
    // Makes a new cell record. Working name.
    Cell* CreateCell(const char* pcName, int iGridX, int iGridY);   // 0x004b8b80
    // The exterior cell holding a position, made (and *pbCreated set) when
    // there is none yet. Working name.
    Cell* GetOrCreateExteriorCell(NiPoint3 kPosition, bool* pbCreated);   // 0x004c1730
    // Gives every race its skin body parts again (first-person parts and
    // deleted ones excepted). Working name.
    void ResolveRaceBodyParts();                               // 0x004c18a0
    void DeleteAllCellMapImages();                                       // calls Cell::DeleteMapImage(0) on every cell
    Cell* GetCellByGrid(int iX, int iY);                       // 0x004baa10
    // The nearest marker of a kind: from an interior through the doors, else in
    // the exterior cells around the position, up to iMaxDistance cells away
    // (-1 for no limit). Working names.
    Reference* FindNearestMarker(Static* pMarker, const NiPoint3* pPosition, bool bOutdoorsOnly, int iMaxDistance);   // 0x004b96f0
    Reference* FindMarkerFromInterior(Cell* pCell, Static* pMarker);   // 0x004b93f0
    // Resets the visuals of the cell's references and fades it out; skips deleted cells. Working name.
    void ReleaseCell(Cell* pCell);                             // 0x004baaf0 (wraps 0x004bab00)
    TES3File* GetGameFile(const char* pcName);                 // 0x004baf80
    // The console commands of these names.
    // Warns about objects whose model is missing or has its textures inside.
    void TestModels();                                         // 0x004c3d00
    // Warns when a model file holds raw image data. Working name.
    void CheckEmbeddedTextures(const char* pcPath);            // 0x004c3f00
    void OutputRefCounts();                                    // 0x004b9f30
    void OutputObjCounts();                                    // 0x004b9d20
    const char* GetBaseAnimationFile(int iSex, int iFirstPerson);   // 0x004c2720
    NiNode* GetBaseSkeleton(int iSex, int iFirstPerson);       // 0x004c2760: null for iSex -1; working name
    NiNode* GetBaseBeastSkeleton(int iFirstPerson);            // 0x004c2780: working name
    // Working names. iIndex is 0, 1 in first person, or 2 for the additions
    // of the Argonians.
    KeyframeDefinition* GetBaseAnimation(int iSex, int iFirstPerson);     // 0x004c2790
    class AnimationGroup* GetBaseAnimationGroups(int iSex, int iFirstPerson);   // 0x004c26d0
    KeyframeDefinition* GetBaseBeastAnimation(int iIndex);                // 0x004c27b0
    class AnimationGroup* GetBaseBeastAnimationGroups(int iIndex);              // 0x004c2700
    // Reads the next record of pFile and adds or merges what it holds; 0 on
    // an error. With bCheck the plain records skip the merge. Each object
    // loaded is also put in pLoadedList when there is one. The name is from
    // the original's warnings.
    int ConstructObject(TES3File* pFile, bool bCheck, IteratedList* pLoadedList);   // 0x004bd670
    // The object is one of the built-in markers, effects, gold piles or soul
    // gems.
    bool IsSourcelessObject(BaseObject* pObject);              // 0x004c1980 (MWSE isSourcelessObject)
    // True for the objects the game makes itself (the default VFX, gold and
    // the like), which a record must merge into. Working name.
    bool IsBuiltInObject(BaseObject* pObject);                 // 0x004c1a40
    // Reads a save game's map image (the FMAP record), without its pixels when
    // bSkipPixels is set. Working name.
    bool LoadMapImage(TES3File* pFile, bool bSkipPixels);      // 0x004c7fd0
    // Working names for the three below.
    bool SaveMapImage(TES3File* pFile);                        // 0x004c7f10
    void CreateMapTexture();                                   // 0x004c8070
    void SetMapPixel(int iX, int iY, float fRed, float fGreen, float fBlue);   // 0x004c8a80: not used; see MapPainter in data_loader.h
    // Working names for those below.
    // The first exterior cell the doors of pCell lead to, through other
    // interiors when needed, and the position of the way out.
    Cell* FindExteriorExit(Cell* pCell, NiPoint3* pPosition);  // 0x004b9200
    Cell* FindCellOfMovedReference(Reference* pReference);     // 0x004c8af0: working name
    // Forgets a base animation skeleton, or a base animation and its groups.
    void ClearBaseSkeleton(NiNode* pSkeleton);                 // 0x004c2e30
    void ClearBaseAnimation(KeyframeDefinition* pAnimation);   // 0x004c2fa0
    // Makes nothing belong to the save game that is being loaded or saved.
    void DetachSaveGame();                                     // 0x004c7be0
    // Saves the game to Saves\pcFileName, or to a new file named after pcName
    // when there is no file name. Working name.
    bool SaveGame(const char* pcFileName, const char* pcName);   // 0x004c4250
    // Opens a save game and checks its masters, asking the player whether to go
    // on when they are missing or changed; 0 when it is not to be loaded.
    TES3File* OpenSaveGame(const char* pcFileName);            // 0x004c4530: working name
    // Writes every changed record to the save game, or with bToMaster every
    // record to a master file. Working name.
    int WriteRecords(int iUnused, bool bToMaster);             // 0x004bbc30
    // Working names for the four below.
    // Unloads a cell's models, path grid nodes and map image; false for a
    // deleted cell.
    int ReleaseCellObjects(Cell* pCell);                       // 0x004bab00
    // The sound a creature makes for an event (0-7), or the default sound for
    // that event when it has none of its own.
    Sound* GetCreatureSound(Creature* pCreature, int iType);   // 0x004c7e60
    // The exterior cell drawn at a pixel of the world map, 0 when the map does
    // not show it.
    Cell* GetCellAtMapPixel(int iX, int iY);                   // 0x004c8680
    // While a save game loads: gives an instance's reference back its base
    // object, and loads the enchantment of equipment.
    bool RevertObject(Object* pObject);                        // 0x004ba470

    unsigned int m_uiActiveModCount;               // +0x0000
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
    KeyframeDefinition* m_apBaseAnimations[4];     // +0xA72C
    void* m_apBaseBeastAnimationGroups[3][150];    // +0xA73C
    NiPointer<NiNode> m_aspBaseBeastSkeletons[3];  // +0xAE44
    KeyframeDefinition* m_apBaseBeastAnimations[3]; // +0xAE50
    NiPointer<NiWireframeProperty> m_spCollisionWireframeProperty;   // +0xAE5C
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
    char m_acUnknownB377[2];                       // +0xB377
    bool m_bUnknownB379;                           // +0xB379: while set, Reference::DetachWeaponNodes does not update the offhand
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

// What ConstructObject is loading. Working names.
extern StlList::Node* g_pMapLoadCellNode;          // 0x007ca9ac: the cell the next map record should be for

// One of the 3x3 exterior cells around the player.
// One entry of the land render buffer (0x10C bytes). Working names.
class Landscape;
struct LandRenderData {
    void SetLand(Landscape* pLand);              // 0x004133a0: 0 clears it
    Landscape* m_pLand;                         // +0x000
    char m_acUnknown004[0x104];              // +0x004
    unsigned int m_uiFlags;                  // +0x108
};

struct ExteriorCellData {
    void Unload();                           // 0x00483410: working name
    int m_iLoadingState;                     // +0x00: 1 fully loaded
    Cell* m_pCell;                           // +0x04
    LandRenderData* m_pLandRenderData;       // +0x08
};

struct SoundBuffer;

// Edge flags of the background-load grid (1 top, 2 bottom, 4 left, 8 right,
// 0x10 TL, 0x20 BL, 0x40 TR, 0x80 BR): the edges being loaded, and the edges
// whose cells are to be kept. Working names.
extern unsigned char g_ucGridEdgesLoading;   // 0x007c9a88
extern char g_cGridEdgesKept;                // 0x007c9c90

// How many cells the two buffers hold. Working names.
extern unsigned int g_uiExteriorCellBufferSize;   // 0x007c9b48
extern unsigned int g_uiInteriorCellBufferSize;   // 0x007c9b10
extern int g_iBackgroundThreadPriority;           // 0x007c9b30: working name

// The exterior cell the last land query used. Working name.
extern Cell* g_pLandQueryCell;   // 0x007c9cc0

// Set while the cells around the player change; collision updates asked for
// meanwhile are only marked pending. Working names.
extern bool g_bChangingCells;              // 0x007c9a78
extern bool g_bCollisionUpdatePending;     // 0x007c9bcc

extern bool g_bSoundsUnderwater;   // 0x007c9c9c: SetSoundsUnderwater's state

// A sound playing on a reference (MWSE SoundEvent; only the start declared).
struct SoundEvent {
    Reference* m_pReference;   // +0x00
    Sound* m_pSound;           // +0x04
    SoundBuffer* m_pSoundBuffer;   // +0x08
};

// What DataHandler::CreateMaps goes through, named after the console commands
// that ask for it.
enum {
    CELL_TEST_STOP = -1,
    CELL_TEST_EXTERIORS = 1,
    CELL_TEST_INTERIORS = 2,
    CELL_TEST_THREAD = 3,
    CELL_TEST_CREATE_MAPS = 4
};

class DataHandler {
public:
    DataHandler(const char* pcDataFiles, NiNode* pA, NiNode* pB, NiNode* pC, NiNode* pD, NiNode* pE);   // 0x00483620
    void SetShowActorDrawBounds(unsigned char ucShow);   // 0x0048dcb0 (folded): working name
    // Goes on making the map pictures of the cells, one a frame, or with iMode
    // set starts it (the console's CreateMaps). Working name.
    void CreateMaps(int iMode, const char* pcFile);   // 0x0048cfb0: CELL_TEST_*
    void DisplayCells(float fTime);            // 0x00486ff0: the interior, or the nine exterior cells; working name
    bool GetCellChanged();                     // 0x0050e4d0: m_bCellChanged
    void UpdateWater();                        // 0x0048a540: working name
    NiNode* CloneNode(NiNode* pNode);          // 0x0048eb00: working name
    // A clone with geometry of its own; null for null. Working name.
    NiNode* CopyNode(NiNode* pNode);           // 0x0048e930
    void CancelBackgroundLoad();               // 0x0048f900: working name
    void UpdateInteriorLighting(Cell* pCell);  // 0x0048a2d0: working name
    Sound* AddSoundById(const char* pcID, Reference* pReference, int iPlaybackFlags, unsigned char ucVolume, float fPitch, int iUnused);   // 0x0048bcb0
    // The playing event for a sound (on pReference, or on any reference when
    // it is 0), from the sound events and then the temporary ones.
    SoundEvent* GetSoundPlaying(Sound* pSound, Reference* pReference);   // 0x0048bbd0
    // Stops and removes a reference's sound events: light sounds and sounds
    // matching pSound (any when 0), and every temporary sound.
    void RemoveSound(Sound* pSound, Reference* pReference);   // 0x0048c0d0
    // Lowers the frequency of playing sounds (voices excepted) while the
    // player is underwater, and restores it.
    void SetSoundsUnderwater(bool bUnderwater);               // 0x0048cdb0
    void AddSound(Sound* pSound, Reference* pReference, int iPlaybackFlags, unsigned char ucVolume, float fPitch, bool bIsVoiceover, int iUnknown);   // 0x0048bd40
    int KillSounds(int iLevel);              // stops sounds to free channels; 1 = least important
    // Whether the land gets in the way between two points, and where. The line is
    // tested in steps of that length. Working name.
    bool IsLineBlockedByLand(const struct Vector3* pFrom, const struct Vector3* pTo, struct Vector3* pHit, float fStep);   // 0x0048e7a0
    GameSetting* GetGameSetting(int iID);    // 0x00488810: 0 before the data is loaded
    void SetActorCollisionBoxesDisplay(bool bShow, bool bWireframe);   // 0x0048dcc0
    void UpdateCollisionBoxes(NiNode* pRoot);        // shows or hides the collision boxes under a root
    void SetDisplayCellBorders(bool bShow);  // 0x0048e0e0
    void RedrawMap();                        // 0x00485490: after its textures were purged; working name
    void UpdateAllIdles();                   // 0x0048aed0
    // Reattaches the dynamic lights of the loaded exterior cells.
    void UpdateAllLights();                  // 0x00485c50
    // Lights pCell's references with the lights of pFrom. Working name.
    void UpdateCellLighting(Cell* pCell, Cell* pFrom);   // 0x00485a70: callers pass the handler in ECX
    // Lights pTarget with pSource's light, or with the light of a Light
    // spell effect on its mobile. Working name.
    void LightReferenceFrom(Reference* pTarget, Reference* pSource);   // 0x00485d80
    // Starts the looping sounds of a cell's lights and of the torches its
    // actors carry. Working name.
    void StartCellLoopSounds(Cell* pCell);   // 0x00484c10
    // Takes an actor out of the target lists of every actor in the cached
    // cells; the player stays in them while known as a werewolf. Working name.
    void RemoveFromAllTargetLists(class MobileActor* pActor);   // 0x00490580
    // Releases the background-load grid's cells that are no longer in memory
    // and clears the land render buffer. Working name.
    void ClearBackgroundLoadGrid();   // 0x0048eff0
    // Finds a cell in loading state iState: in the background-load grid, in
    // g_aaiBackgroundLoadOrder's order (then the matching 3x3 cell), or in the
    // 3x3 grid row by row. Its grid position goes to *piX, *piY. Working name.
    bool FindCellInLoadingState(int iState, int* piX, int* piY, bool bBackground);   // 0x004901f0
    // Moves the 3x3 grid one step: iDirection 1 and 2 set the central y, 4
    // and 8 the central x, to iCoord, and the row or column that comes into
    // view is loaded. Working names.
    void ShiftExteriorGrid(int iDirection, int iCoord);   // 0x004873d0
    void LoadCellIntoGrid(int iSlotX, int iSlotY, int iGridX, int iGridY);   // 0x00485880
    void CountRecordsToLoad(int iMode);   // 0x0048eb70
    // Sets up the references of a newly loaded exterior cell under its two
    // roots. Working name.
    void SetupCellReferences(NiNode* pStatics, NiNode* pPicks, Cell* pCell);   // 0x00486100
    // Puts an exterior cell in the exterior cell buffer, releasing one that is
    // out of range. Working name.
    void AddExteriorCellToBuffer(Cell* pCell);   // 0x00489ec0
    void UpdateSounds();   // 0x0048b000: from its lock label
    // Plays a random sound of the current region every few seconds (the
    // [Weather] minimum and maximum times), stopping it outside. Working name.
    void UpdateEnvironmentalSounds();   // 0x0048a9e0
    // Marks the 3x3 around a cell as loaded or to load, then resumes the
    // background loading thread unless DontThreadLoad is set. Working name.
    void PrepareGridAroundCell(Cell* pCell);   // 0x00490350
    // Lets the background loading thread finish at normal priority, showing
    // the loading menu (mode 0 never does, mode 2 counts the 3x3, others the
    // kept border cells). Working name.
    void WaitForBackgroundThread(int iMode, int iUnused);   // 0x0048f5f0
    // Releases the oldest buffered exterior cell past the 3x3 that is not
    // being kept at its place; with bOnlyWhenFull only when no slot is free.
    // Working name.
    bool ReleaseOldestExteriorCell(bool bOnlyWhenFull);   // 0x0048fa00
    // Writes the grid edges set in ucEdges as text, such as "[ L T TL ]":
    // 1 top, 2 bottom, 4 left, 8 right, then the corners. Working name.
    void FormatGridEdges(char* pcBuffer, unsigned char ucEdges);   // 0x004879d0
    // Gives each landscape of the 3x3 grid its eight neighbours. Working name.
    void UpdateLandscapeNeighbours();   // 0x0048e150
    // The land's height at a point; false outside the loaded land.
    bool GetLandHeightAtPosition(const NiPoint3* pPoint, float* pfHeight);   // 0x0048e410
    // The land's normal at a point (straight up outside the loaded land).
    bool GetLandNormalAtPosition(const NiPoint3* pPoint, NiPoint3* pNormal);   // 0x0048e530
    // The land mesh under a point; 0 outside the loaded land and in interiors.
    NiTriShape* GetLandShapeAtPosition(const NiPoint3* pPoint);   // 0x0048e660
    Cell* GetExteriorCellByGrid(int iGridX, int iGridY);     // 0x00485820: working name
    Cell* GetCurrentCell();                    // the cell the player is in
    NonDynamicData* GetNonDynamicData() { return m_pNonDynamicData; }   // 0x00431170 out of line
    Cell* GetCurrentInteriorCell();            // 0x004dae60: m_pCurrentInteriorCell
    // One of the nine loaded exterior cells; both run from 0 to 2.
    ExteriorCellData* GetExteriorCellData(int iX, int iY) { return m_apExteriorCellData[iX * 3 + iY]; }
    WaterController* GetWaterController() { return m_pWaterController; }
    // Loaded, or (unless bCurrentOnly) still held in a cell buffer.
    bool IsCellInMemory(Cell* pCell, bool bCurrentOnly);     // 0x00484af0
    void RemoveMobilesFromCell(Cell* pCell);                 // 0x00484d80
    // Gives the cell's actors (the player excepted) mobiles; with no cell, the
    // current interior cell or each loaded exterior cell.
    void AddMobilesToCell(Cell* pCell);                      // 0x00484e50
    void SetDynamicLightingForReference(Reference* pReference);   // 0x00485b00
    void UpdateLightingForReference(Reference* pReference);      // 0x00485e40
    // Works out again what the light a mobile carries falls on. Working name.
    void UpdateLightOfMobile(MobileObject* pMobile);             // 0x00485bc0
    void DeleteWaterController();                                // 0x00484740: working name
    // Finishes placing a reference in a loaded cell: culls it when disabled,
    // keeps the interior's lowest point and updates its scene. Working name.
    void SetupReferenceInCell(Reference* pReference);            // 0x00485fe0
    // Counts the reference as loaded and moves the loading bar (mode 0), then
    // attaches its scene node to the pick root (items, actors, doors and
    // carried lights) or the static root and sets it up in the cell; mode 1
    // only counts, mode 2 does not count. Working name.
    void AttachReferenceToCellRoots(Reference* pReference, NiNode* pStaticRoot, NiNode* pPickRoot, int iMode);   // 0x00486330
    // MWSE addTemporySound.
    void AddTemporarySound(const char* pcPath, Reference* pReference, int iPlaybackFlags, unsigned char ucVolume,
                           float fPitch, bool bIsVoiceover, Sound* pSound);   // 0x0048c2b0
    void UpdateCollisionGroupsForActiveCells(bool bForce);       // 0x00488950
    // Puts a cell list's references into the collision grid. Working name.
    void AddReferencesToCollisionGrid(ReferenceList* pList);      // 0x00488ac0
    void IncrementLoadedRecords(int iCount); // 0x0048ed70
    float GetTotalLoadedRecordsFraction();   // 0x0048ed90: -1 when not loading
    // Sets how many records are to be loaded (0 ends the loading) and restarts the progress. Working name.
    void SetTotalRecords(unsigned int uiTotal, bool bFlag);   // 0x0048ed20
    // The exterior cell at a grid position: from the loaded 3x3 around the player when it is there, else looked up. Working name.
    Cell* GetExteriorCell(int iX, int iY);   // 0x00485820
    // True when the exterior cell buffer holds a cell at the grid position. Working name.
    bool IsExteriorCellBuffered(int iX, int iY);   // 0x00489e40
    // Moves a cell to the end of the used part of the exterior cell buffer, shifting later ones down. Working name.
    void MoveExteriorCellToBufferEnd(Cell* pCell);   // 0x0048a180
    // Drops the interior cells from the buffer, keeping the current one when asked. Working name.
    void ClearInteriorCellBuffer(bool bKeepCurrent);   // 0x00489de0
    // Puts a cell at the front of the interior cell buffer, releasing the last one when it is new. Working name.
    void AddInteriorCellToBuffer(Cell* pCell);   // 0x00489d20
    // Empties every list of the 48x48 collision grid. Working name.
    void ClearCollisionReferenceGrid();   // 0x00488920
    // Unloads the fully loaded cells of the 3x3 around the player. Working name.
    void UnloadLoadedExteriorCells();     // 0x00487040
    // Unloads the grid and releases the buffered cells; with bKeepCurrent the
    // current cell and the cells around it stay. Working name.
    void UnloadCells(bool bKeepCurrent);  // 0x00487070
    // Sets the current cell: the interior one, else the exterior cell under the player. Working name.
    void UpdateCurrentCell();             // 0x0048e360
    // True when the exterior cell at the grid position is in the buffer or inside the 3x3 around the player. Working name.
    bool IsExteriorGridInMemory(int iX, int iY, bool bCurrentOnly);   // 0x00484a30
    // Starts the background loading thread (or just releases its lock when it already runs). Working name.
    void ResumeBackgroundThread();        // 0x0048f940
    // Loads the exterior cells around the central grid cell. Working name.
    void LoadExteriorCells(bool bFlag);   // 0x00484f60
    // Recentres the grid on a position (when no interior cell is current) and loads the cells around it. Working name.
    void SetCentralPosition(const float* pfPosition, bool bFlag);   // 0x00485610
    // Follows a position across the exterior grid: a step to a neighbouring
    // cell goes to the cell loader, a jump recentres the grid. Working name.
    void UpdateCentralPosition(const float* pfPosition);   // 0x00485680
    // Loads the cells beyond the grid ahead of time, and moves the grid once the
    // position is far enough into the next cell. Returns whether it moved.
    int UpdateCellThreadLoader(const float* pfPosition);   // 0x00486620 (MWSE name)
    // For the temple and divine markers: finds the nearest marker to the player (or to the last exterior cell when inside). Working name.
    // The nearest temple or divine marker to the player (from the last
    // exterior cell when inside); 0 for any other marker.
    Reference* FindMarkerNearPlayer(Static* pMarker);   // 0x0048ef40
    // The nearest prison marker and the stolen goods container of its cell. Working name.
    void GetClosestPrisonReferences(Reference** ppMarker, Reference** ppContainer);   // 0x0048ee30
    // Unloads the three cells of one edge of the 3x3 (the direction bit 1, 2, 4 or 8). Working name.
    void UnloadExteriorEdge(int iDirection);   // 0x00487210
    // Releases the cells of the exterior buffer, or with bKeepNeeded only those that are not the current interior cell nor within the 3x3 around the player. Working name.
    void ReleaseBufferedExteriorCells(bool bKeepNeeded);   // 0x0048a1f0
    // The land render data (in the background 5x5 or the 3x3 grid) whose first field is the given pointer. Working name.
    void* FindLandRenderData(void* pOwner);   // 0x004902d0
    // The collision grid list holding the position (x and y are read as a float pair); reports and
    // returns 0 when it is outside the grid. Working name.
    IteratedList* GetCollisionReferenceList(const float* pfPosition, int* piCellX, int* piCellY);   // 0x00488830
    // Asks the background thread to stop and sleeps until it has. Working name.
    void WaitForBackgroundThread();        // 0x0048eb10
    void AllowBackgroundThread();          // 0x0048eb60: working name; undoes the stop that WaitForBackgroundThread asks for

    NonDynamicData* m_pNonDynamicData;                     // +0x0000
    ExteriorCellData* m_apExteriorCellData[9];             // +0x0004
    ExteriorCellData* m_apBackgroundLoadExteriorCellData[25];   // +0x0028
    NiNode* m_pWorldObjectRoot;                            // +0x008C
    NiNode* m_pWorldPickObjectRoot;                        // +0x0090
    NiNode* m_pWorldLandscapeRoot;                         // +0x0094
    void* m_pSunlight;                                     // +0x0098: NiDirectionalLight
    void* m_pFogProperty;                                  // +0x009C
    int m_iCentralGridX;                                   // +0x00A0
    int m_iCentralGridY;                                   // +0x00A4
    bool m_bCellChanged;                                   // +0x00A8
    char m_pad00A9[3];
    Cell* m_pCurrentInteriorCell;                          // +0x00AC
    Cell** m_ppInteriorCellBuffer;                         // +0x00B0
    Cell** m_ppExteriorCellBuffer;                         // +0x00B4
    int m_iLastExteriorCellPositionX;                      // +0x00B8
    int m_iLastExteriorCellPositionY;                      // +0x00BC
    IteratedList m_aakCollisionReferenceGrid[48][48];      // +0x00C0: Reference*
    int m_iCollisionGridOriginX;                           // +0xB4C0: working name
    int m_iCollisionGridOriginY;                           // +0xB4C4
    int m_iCollisionCellX;                                 // +0xB4C8: result of the last lookup
    int m_iCollisionCellY;                                 // +0xB4CC
    IteratedList* m_pSoundEvents;                          // +0xB4D0
    IteratedList* m_pTempSoundEvents;                      // +0xB4D4
    IteratedList* m_pLightSoundEvents;                     // +0xB4D8
    bool m_bShowActorDrawBounds;                           // +0xB4DC
    bool m_bCellTestRunning;                              // +0xB4DD: while set, the map image is saved as an XMAP record
    char m_acUnknownB4DE[6];                               // +0xB4DE
    bool m_bShowCellBorders;                               // +0xB4E4 (MWSE: unknown)
    char m_acUnknownB4E5[3];                               // +0xB4E5
    void* m_pTextures;                                     // +0xB4E8: hash map of source textures
    WaterController* m_pWaterController;                   // +0xB4EC
    unsigned int m_uiTotalRecords;                         // +0xB4F0: records to load
    unsigned int m_uiLoadedRecords;                        // +0xB4F4
    bool m_bLoadingDone;                                   // +0xB4F8
    char m_acUnknownB4F9[3];                               // +0xB4F9
    int m_iBackgroundThreadID;                             // +0xB4FC
    int m_iMainThreadID;                                   // +0xB500
    void* m_hBackgroundThread;                             // +0xB504
    void* m_hMainThread;                                   // +0xB508
    bool m_bUpdateGridString;                              // +0xB50C: the text ToggleGrid shows is out of date
    bool m_bUnknownB50D;                                   // +0xB50D
    bool m_bStopBackgroundThread;                          // +0xB50E: working name
    bool m_bBackgroundThreadAbort;                         // +0xB50F: working name
    char m_acUnknownB510;                                  // +0xB510
    volatile bool m_bBackgroundThreadRunning;                       // +0xB511
    char m_acUnknownB512[2];                               // +0xB512
    int m_iUnknownB514;                                    // +0xB514
    volatile bool m_bBackgroundLoadCancelled;              // +0xB518: working name; cleared when the thread resumes
    char m_acUnknownB519[3];                               // +0xB519
    int m_iThreadSleepTime;                                // +0xB51C
    int m_iCellChangeTime;                                 // +0xB520: how long the last one took, in milliseconds
    char m_acUnknownB524[4];                               // +0xB524
    float m_fDistanceToCellChangeX;                        // +0xB528: working names
    float m_fDistanceToCellChangeY;                        // +0xB52C
    bool m_abCellLoaderReady[4];                           // +0xB530: [0] is set by the first cell change; working name
    CriticalSection* m_pCriticalSectionAudioEvents;        // +0xB534
    CriticalSection* m_pCriticalSection;                   // +0xB538
    bool m_bUseCellTransitionFader;                        // +0xB53C
    char m_acUnknownB53D[3];                               // +0xB53D
    Cell* m_pCurrentCell;                                  // +0xB540
    Cell* m_pLastExteriorCell;                             // +0xB544
    Sound* m_pSoundRegionalRandomSfx;                      // +0xB548
    Sound* m_pCurrentAmbientWaterSound;                    // +0xB54C
    int m_iExteriorCellDataBufferSize;                     // +0xB550
    LandRenderData* m_pExteriorCellDataBuffer;             // +0xB554
};
MW_ASSERT_OFFSET(DataHandler, m_pWorldObjectRoot, 0x8C);
MW_ASSERT_OFFSET(DataHandler, m_pCurrentInteriorCell, 0xAC);
MW_ASSERT_OFFSET(DataHandler, m_pSoundEvents, 0xB4D0);
MW_ASSERT_OFFSET(DataHandler, m_bShowCellBorders, 0xB4E4);
MW_ASSERT_OFFSET(DataHandler, m_pWaterController, 0xB4EC);
MW_ASSERT_OFFSET(DataHandler, m_iBackgroundThreadID, 0xB4FC);
MW_ASSERT_OFFSET(DataHandler, m_pCurrentCell, 0xB540);
MW_ASSERT_SIZE(DataHandler, 0xB558);

extern DataHandler* g_pDataHandler;   // 0x007c67e0

#endif // GAME_DATA_HANDLER_H
