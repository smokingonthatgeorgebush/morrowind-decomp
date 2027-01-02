// TES3::Cell and the reference lists it keeps.
#ifndef GAME_CELL_H
#define GAME_CELL_H

#include <stdlib.h>
#include <string.h>
#include <game/iterated_list.h>
#include <game/object.h>
#include <ni/NiAVObject.h>
#include <ni/NiColor.h>
#include <ni/NiPoint3.h>
#include <ni/NiRefObject.h>

class Cell;
class NiTriShape;
class NonDynamicData;
class Reference;
class NiNode;
class MobileActor;
class Region;
class TES3File;

// An intrusive list: the references link through Object's
// m_pPreviousInCollection/m_pNextInCollection and point back at the list
// through m_pOwningCollection. NonDynamicData's list of every object uses the
// same functions.
class ReferenceList {
public:
    ReferenceList(Cell* pCell);                               // 0x004f1980: the argument is unused
    ~ReferenceList() { Clear(); }
    void Remove(Reference* pReference);                       // 0x004f19a0
    // Both give back pReference.
    Reference* InsertAfter(Reference* pAfter, Reference* pReference);   // 0x004f19f0
    Reference* PushBack(Reference* pReference);               // 0x004f1a40
    void Clear();                                             // 0x004f1a60
    int GetCount();                                           // 0x004ee8b0 (folded)
    Reference* GetNext(Reference* pReference);                // 0x004f1aa0
    Reference* GetHead();                                     // 0x004f1ab0

    int m_iCount;            // +0x00
    Reference* m_pHead;      // +0x04
    Reference* m_pTail;      // +0x08
    Cell* m_pCell;           // +0x0C: the cell that owns the list
};
MW_ASSERT_SIZE(ReferenceList, 0x10);

// A reference that has moved into or out of the cell. Working names.
struct CellMovedReference {
    CellMovedReference() : m_ucFlags(0), m_pReference(0), m_uiSourceID(0), m_pUnknown0C(0) {}
    ~CellMovedReference() {
        if (m_ucFlags & 2) {
            if (m_ucFlags & 4) free(m_pcUnknown0C);
            else free(m_pUnknown0C);
        }
    }

    unsigned char m_ucFlags;           // +0x00: 2 owns the string at +0x0C
    Reference* m_pReference;           // +0x04
    unsigned int m_uiSourceID;         // +0x08
    union {
        char* m_pcUnknown0C;
        void* m_pUnknown0C;
    };                                 // +0x0C
};

// The land under an exterior cell; it also draws the cell's border lines.
// The lowest and highest point of some land. Working name.
struct HeightRange {
    HeightRange() {}
    float m_fMin;   // +0x00
    float m_fMax;   // +0x04
};

class LandTexture;
struct PackedColor;
struct Short3;
struct SignedByte3;

// Where a point of the world is in the land of its cell: in which of the 4x4
// squares, in which of that one's 16x16 fields, and between which vertices.
// Working name.
struct LandPoint {
    float m_fInCellX;                  // +0x00
    float m_fInCellY;                  // +0x04
    float m_fInSquareX;                // +0x08: from the corner of the square
    float m_fInSquareY;                // +0x0C
    int m_iSquareX;                    // +0x10
    int m_iSquareY;                    // +0x14
    int m_iSquare;                     // +0x18: 0 to 15
    float m_fInFieldX;                 // +0x1C: from the corner of the field
    float m_fInFieldY;                 // +0x20
    int m_iFieldX;                     // +0x24
    int m_iFieldY;                     // +0x28
    int m_iShape;                      // +0x2C: each square has 4x4 shapes, with a texture each
    NiPoint3 m_kNearestPosition;       // +0x30: of the nearest vertex, in the world
    int m_iNearestVertex;              // +0x3C
    int m_aiVertices[3];               // +0x40: of the triangle, for GetVertex
    bool m_bOddField;                  // +0x4C: odd fields are split along the other diagonal
    bool m_bUpperTriangle;             // +0x4D
};
MW_ASSERT_SIZE(LandPoint, 0x50);

// Bits of Landscape::m_uiDataFlags. The first three are saved.
enum LandDataFlag {
    LAND_HAS_HEIGHTS = 1,              // and normals, and the heights for the world map
    LAND_HAS_COLORS = 2,
    LAND_HAS_TEXTURES = 4,
    LAND_HAS_SHAPES = 8,               // made for the scene
    LAND_SAVED_FLAGS = 0xFFFFFC07
};

// The land of an exterior cell. Working names, except where MWSE is noted.
class Landscape : public BaseObject {
public:
    Landscape();                                              // 0x004c9ff0
    virtual ~Landscape();                                     // 0x004ca1a0
    // The cell's position and the textures; LoadSquares reads the rest.
    virtual bool LoadObjectSpecific(TES3File* pFile);         // 0x004cac10
    virtual bool SaveRecordSpecific(TES3File* pFile);         // 0x004cb5e0
    // Reads the squares from the record into arrays of a whole cell; false if
    // the file cannot be read.
    bool LoadSquares(Short3** ppVertices, SignedByte3** ppNormals, PackedColor** ppColors);   // 0x004caf40
    bool HasData();                                           // 0x004cbba0: whether the record held any land
    bool HasShapes();                                         // 0x004cbbc0
    void ShowBorders(unsigned char ucShow);        // 0x004ce0e0: working name; shows or hides the borders
    // Takes the eight neighbouring landscapes: 0 x-1/y+1, 1 y+1, 2 x+1/y+1,
    // 3 x-1, 4 x+1, 5 x-1/y-1, 6 y-1, 7 x+1/y-1 (0 where there is none).
    // Working name.
    void SetNeighbours(Landscape** ppNeighbours);   // 0x004cbf10
    // Gives every shape its texture and blending again, within this cell only.
    // Working name.
    void RefreshTextures(int iUnused);              // 0x004cc490
    // The land's height at a point of this cell; false outside it. Working name.
    bool GetHeightAtPosition(const NiPoint3* pPoint, float* pfHeight);   // 0x004cd060
    // The land's normal at a point of this cell. Working name.
    bool GetNormalAtPosition(const NiPoint3* pPoint, NiPoint3* pNormal);   // 0x004ccc30
    // The land mesh under a point of this cell. Working name.
    NiTriShape* GetShapeAtPosition(const NiPoint3* pPoint);   // 0x004cd000
    // Finds a point, or the vertex nearest to it; false if it is outside this
    // cell. Working name.
    bool FindPoint(LandPoint* pResult, const NiPoint3* pPoint, bool bNearestVertex);   // 0x004cc750
    // The same for a point that has been found.
    bool GetHeightAt(const LandPoint* pPoint, float* pfHeight);   // 0x004cd0a0: working name
    // The texture there; null for none, or one that is deleted. Working name.
    LandTexture* GetTextureAt(const LandPoint* pPoint);           // 0x004ccfb0
    // Blends the texture of a shape with those next to it. ppNeighbours is as for
    // SetNeighbours, or null to look them up. Working names.
    void BlendTextureAtPosition(const NiPoint3* pPoint, Landscape** ppNeighbours);   // 0x004cd420
    void BlendTextureAt(const LandPoint* pPoint, Landscape** ppNeighbours);        // 0x004cd460
    // A vertex of one of the 4x4 squares, 17x17 each. Working name.
    void GetVertex(int iSquare, int iVertex, NiPoint3* pVertex);   // 0x004ca9e0
    void GetVertexNormal(int iSquare, int iVertex, NiPoint3* pNormal);   // 0x004caaf0: working name
    HeightRange GetHeightRange();                             // 0x004cd220: working name

    // Takes the land out of the scene and lets go of its nodes; always true.
    bool ReleaseSceneNode();                                  // 0x004cb4d0: working name
    // Drops this land's uses of its textures; those nothing else uses are
    // unloaded.
    void ReleaseTextures();                                   // 0x004cdee0: working name
    // Loads the texture files of this land ahead of their use.
    void PreloadTextures();                                   // 0x004cec60: working name

    // Draws the cell on the world map from its 9x9 heights.
    void DrawOnWorldMap(const signed char* pcHeights, unsigned char* pucPixels, unsigned int uiSize);   // 0x004ce800: working name
    // Reads the heights from the record first; false if there are none.
    bool LoadWorldMapHeights(unsigned char* pucPixels);       // 0x004cead0: working name

    NiPointer<NiNode> m_spSceneNode;   // +0x10 (MWSE sceneNode)
    unsigned int m_uiDataFlags;        // +0x14: which parts the record held (bits 0-2 the land itself)
    unsigned int m_uiFileOffset;       // +0x18 (MWSE)
    NiNode** m_apSquareNodes;          // +0x1C: one for each square, with its shapes (MWSE landNodes)
    Short3** m_apVertices;             // +0x20: packed, by square; null once the shapes have them
    SignedByte3** m_apNormals;         // +0x24
    PackedColor** m_apColors;          // +0x28
    short m_aasTextures[16][16];       // +0x2C: by square and shape, in NonDynamicData::m_pLandTextures; -1 for none
    NiPointer<NiAVObject> m_spBorders; // +0x22C: the lines around the cell, if they were shown
    int m_iGridX;                      // +0x230
    int m_iGridY;                      // +0x234
    HeightRange m_kHeightRange;        // +0x238: FLT_MAX, -FLT_MAX until asked for
};
MW_ASSERT_OFFSET(Landscape, m_iGridX, 0x230);
MW_ASSERT_SIZE(Landscape, 0x240);

// One 16x16 bitmap of the map the player has uncovered. Exterior cells keep
// one; interior cells chain one per map segment. Working names throughout.
class FogOfWar {
public:
    FogOfWar() { memset(m_auiBits, 0, sizeof(m_auiBits)); }
    ~FogOfWar() {}
    virtual int Save(TES3File* pFile);                        // 0x004e2cd0

    // Sets or clears a bit and returns whether it was set.
    bool SetBit(int iX, int iY, bool bSet) {
        int iBit = (iY << 4) + iX;
        int iWord = iBit / 32;
        unsigned int uiMask = 1 << (iBit - iWord * 32);
        unsigned int uiWord = m_auiBits[iWord];
        bool bWasSet = (uiWord & uiMask) != 0;
        if (bSet) m_auiBits[iWord] = uiWord | uiMask;
        else m_auiBits[iWord] = uiWord & ~uiMask;
        return bWasSet;
    }

    unsigned int m_auiBits[8];         // +0x04
};
MW_ASSERT_SIZE(FogOfWar, 0x24);

class InteriorFogOfWar : public FogOfWar {
public:
    InteriorFogOfWar(int iX, int iY) { m_cX = iX; m_cY = iY; m_pNext = 0; }
    ~InteriorFogOfWar();                                      // 0x004e2cf0
    virtual int Save(TES3File* pFile);                        // 0x004e2d50

    signed char m_cX;                  // +0x24
    signed char m_cY;                  // +0x25
    InteriorFogOfWar* m_pNext;         // +0x28
};
MW_ASSERT_SIZE(InteriorFogOfWar, 0x2C);

// A plugin the cell was read from, and where its record starts there.
struct CellSourceMod {
    TES3File* m_pFile;                 // +0x00
    unsigned int m_uiFileOffset;       // +0x04
    int m_iUnknown08;                  // +0x08: -1 when made
};

// The picture of a cell on the map. An interior cell has one with a list of
// segments, each of the same type. Working names throughout.
struct CellMapImage {
    char* m_pcPixels;                  // +0x00
    int m_iX;                          // +0x04
    int m_iY;                          // +0x08
    unsigned short m_usSegmentsX;      // +0x0C
    unsigned short m_usSegmentsY;      // +0x0E
    IteratedList* m_pSegments;         // +0x10: interiors only
    NiPointer<NiRefObject> m_spTexture;   // +0x14
};

// What to do with a corpse in a cell. Working names.
enum CorpseState {
    CORPSE_KEEP = 0,
    CORPSE_CLEAR = 1,
    CORPSE_RESPAWN = 2
};
int GetCorpseState(MobileActor* pActor, float fHoursPassed, bool bIncludeLeveled);   // 0x004e28f0

// The header chunk of a saved map image.
struct CellMapImageHeader {
    char m_bInterior;                  // +0x00
    char m_szName[0x43];               // +0x01
    int m_iCellX;                      // +0x44: for an interior, the segment counts
    int m_iCellY;                      // +0x48
    int m_iImageX;                     // +0x4C
    int m_iImageY;                     // +0x50
};

// A note the player has put on the map. Working names.
struct MapNote {
    float m_fX;                        // +0x00
    float m_fY;                        // +0x04
    int m_iUnknown08;                  // +0x08
    char* m_pcText;                    // +0x0C
};
// A point of a path grid (MWSE PathGrid::Node). Working names.
struct PathGridNode {
    PathGridNode();
    void Link(PathGridNode* pOther, bool bReverse);   // 0x004f3140: working name
    ~PathGridNode();                                  // 0x004f30c0
    void Hide();                                      // 0x004f31a0: takes its scene node away
    void Show(NiNode* pParent, bool bShowConnections); // 0x004f32b0: working name
    void SetNodeName(int iIndex);                     // 0x004f3240: names the scene nodes, for the editor
    // Relative to the cell. Returns pResult. Working name.
    class NiPoint3* GetPosition(class NiPoint3* pResult) const;   // 0x004f3120
    class NiPoint3 GetPosition() const;               // 0x004f3120 (the same function)

    int m_iX;                          // +0x00
    int m_iY;                          // +0x04
    int m_iZ;                          // +0x08
    IteratedList* m_pConnections;      // +0x0C: a pointer to a node in each
    class PathGrid* m_pPathGrid;       // +0x10
    unsigned char m_ucConnectionCount; // +0x14: number of indices in the file
    char m_pad15[3];
    NiNode* m_pSceneNode;              // +0x18: while the grid is shown
};

MW_ASSERT_OFFSET(PathGridNode, m_ucConnectionCount, 0x14);
MW_ASSERT_SIZE(PathGridNode, 0x1C);

class PathGrid : public BaseObject {
public:
    PathGrid();                                       // 0x004f3b50
    virtual ~PathGrid();                              // 0x004f3c10
    virtual bool SaveRecordSpecific(TES3File* pFile);  // 0x004f3d10
    virtual bool LoadObjectSpecific(TES3File* pFile);  // 0x004f3f80
    void Show();                                      // 0x004f4560
    void Hide();                                      // 0x004f48d0
    void ReleaseNodes(bool bForce);                   // 0x004f44a0: working name
    bool Load();                                      // 0x004f40e0: working name; true when loaded
    virtual void SetObjectModified(bool bModified);   // 0x14 (override): 0x004f3ce0

    NiPointer<NiNode> m_spSceneNode;   // +0x10
    bool m_bUnknown14;                 // +0x14
    char m_pad15[3];
    class Cell* m_pCell;               // +0x18
    short m_sGranularity;              // +0x1C
    unsigned short m_usNodeCount;      // +0x1E
    IteratedList m_kNodes;             // +0x20
    unsigned int m_uiFileOffset;       // +0x34
    bool m_bIsLoaded;                  // +0x38
};
MW_ASSERT_OFFSET(PathGrid, m_pCell, 0x18);
MW_ASSERT_OFFSET(PathGrid, m_kNodes, 0x20);
MW_ASSERT_OFFSET(PathGrid, m_bIsLoaded, 0x38);

#define CELL_FLAG_HAS_WATER 2   // of m_uiCellFlags
#define CELL_FLAG_NO_SLEEP 4

class Cell : public BaseObject {
public:
    Cell();                                                   // 0x004db500
    virtual ~Cell();                                          // 0x004db660
    virtual bool LoadObjectSpecific(TES3File* pFile);         // 0x04 (override): 0x004dcbb0
    // Working names.
    bool GetFlag10();                                         // 0x004de030
    void SetFlag10(bool bSet);                                // 0x004de040
    unsigned char GetCellFlags();                             // 0x00403c70 (folded): the low byte of m_uiCellFlags
    void SetCellFlags(unsigned char ucFlags);                 // 0x004db9c0: the low byte of m_uiCellFlags
    // Reads one reference record into pReference (MWSE loadReference).
    static bool __cdecl LoadReference(Reference* pReference, TES3File* pFile, bool bMustBeInMaster, bool bAddToCell, Cell* pCell);   // 0x004de380
    // Reads one reference again as the file has it. The log calls it ReloadReference.
    bool ReloadReference(TES3File* pFile, Reference* pResult, unsigned int uiReferenceID);   // 0x004e0ab0
    NiNode* GetOrCreatePickObjectsRoot();                     // 0x004e2680: working name
    NiNode* GetOrCreateStaticObjectsRoot();                   // 0x004e2330: working name (makes the pick root first)
    const char* GetNameOrEmpty();                             // 0x004b3120 (folded)
    ReferenceList* GetTemporaryRefs();                        // 0x004de060
    int GetReferenceCount();                                  // 0x004de070
    void SetInterior(bool bInterior);                         // 0x004e2300
    const char* GetDisplayName();                             // 0x004e2590
    void SetLandscape(Landscape* pLandscape);                 // 0x004e2820
    void SetPathGrid(PathGrid* pPathGrid);                    // 0x004e2860
    void SetWaterLevel(float fWaterLevel);                    // 0x004e2890: interiors only
    void ProcessMovedReference(CellMovedReference* pMoved);   // 0x004dc260
    void ProcessMovedReferences();                            // 0x004dc410
    CellMovedReference* FindMovedReference(Reference* pReference);   // 0x004dc440
    void RemoveMovedReference(CellMovedReference* pMoved);    // 0x004dc550: does not delete it
    void DeleteMovedReferences();                             // 0x004dc590
    Landscape* GetOrCreateLandscape();                        // 0x004e2790: 0 for interiors
    PathGrid* GetPathGrid();                                  // 0x004e2850: m_pPathGrid
    void ProcessMovedReferenceFor(Reference* pReference);     // 0x004dc200
    void ClearFogOfWar();                                     // 0x004e2d90
    bool SetExteriorFogOfWar(int iX, int iY, bool bSet);      // 0x004e2de0
    bool SetInteriorFogOfWar(int iSegmentX, int iSegmentY, int iX, int iY, bool bSet);   // 0x004e2e80
    InteriorFogOfWar* FindInteriorFogOfWar(int iSegmentX, int iSegmentY, bool bCreate);  // 0x004e2f00
    unsigned int* GetInteriorFogOfWarBits(int iSegmentX, int iSegmentY);                 // 0x004e2ff0
    bool HasSourceMod(TES3File* pFile);                       // 0x004e3010
    MapNote* FindMapNote(const float* pfPosition);            // 0x004e36d0
    void RemoveMapNote(const float* pfPosition);              // 0x004e38d0
    void RemoveAllMapNotes();                                 // 0x004e3950
    // With no image, these two use the cell's own.
    void DeleteMapImage(CellMapImage* pImage);                // 0x004e3550
    void PurgeMapTextures(CellMapImage* pImage);              // 0x004e3660
    // The interior colours, tinted when the camera is under water.
    void GetAmbientColor(NiColor* pColor);                    // 0x004e2030
    void GetSunColor(NiColor* pColor);                        // 0x004e20f0
    void GetFogColor(NiColor* pColor);                        // 0x004e21c0
    float GetFogDensity();                                    // 0x004e2280
    float GetWaterLevel();                                    // 0x004e28b0
    unsigned int* GetExteriorFogOfWarBits();                  // 0x004e2fe0
    void SetLastModifyingFile(TES3File* pFile, int iUnused);  // 0x004e31e0
    void AddMovedReference(Reference* pReference);            // 0x004dc480
    // Resolves the object ids of the references after loading.
    void ResolveReferences(NonDynamicData* pData);            // 0x004db8c0
    void ResolveCell004dc610();                               // 0x004dc610
    bool LoadReferences(CellSourceMod* pMod);                 // 0x004dd6a0
    bool LoadAllReferences();                                 // 0x004dd650
    bool LoadWaterLevel();                                    // 0x004e0990
    bool GetInteriorFlag() { return m_uiCellFlags & 1; }
    // An interior that does not behave like an exterior.
    bool HasOwnWater() {
        unsigned char ucFlags = (unsigned char)m_uiCellFlags;
        return (ucFlags & 1) && !(ucFlags & 0x80);
    }
    Reference* GetNorthMarker();                              // 0x004e2ba0
    // Whether a reference belongs in the cell's saved record.
    static bool __cdecl ShouldSaveReference(bool bChangesOnly, Reference* pReference, TES3File* pFile,
        bool bKeepLeveled, bool bKeepMoved);                  // 0x004e12f0: working names
    // Takes the reference out of its list into this cell's, keeping track of
    // the cell it came from.
    void AddReference(Reference* pReference);                 // 0x004dc0a0
    // Working names. The first moves the temporary references to the
    // persistent list; loose items past the limit go into a loot bag.
    void StoreTemporaryRefs();                                // 0x004ddde0
    void ReleaseObjectRoots(bool bUnknown);                   // 0x004e2480
    // Clears or respawns the corpses that are due; returns how many
    // references it touched.
    int UpdateCorpses();                                      // 0x004e29b0: working name
    // Draws the cell's object roots from the camera in use. Working name.
    void DisplayObjects(float fTime);                       // 0x004e3490
    // Puts the loot bag where the object was, resting on the same ground.
    Reference* CreateLootBag(Reference* pReference);          // 0x004ddc70: working name
    void AddMapNote(const float* pfPosition, int iUnknown08, const char* pcText);   // 0x004e3730
    void SaveMapImage(TES3File* pFile);                       // 0x004e3050
    void SetModified(bool bModified);                         // 0x004e1cf0: flag 0x8
    bool GetCellModified();                                   // 0x004e1ce0 (folded): the same flag; working name
    bool IsInterior();                                        // 0x004e22f0
    bool BehavesAsExterior();                                 // 0x004e2320: working name
    // The first persistent, temporary or actor reference.
    Reference* GetFirstReference();                           // 0x004dbb80
    // Searches the actor, persistent and temporary lists; with bSkipDeleted
    // a match flagged deleted is passed over.
    Reference* GetReferenceBySourceID(unsigned int uiSourceID, bool bSkipDeleted);   // 0x004dbab0
    // The same in one of the cell's lists. Working names.
    Reference* FindReferenceByTargetID(unsigned int uiTargetID, bool bSkipDeleted, ReferenceList* pList);   // 0x004dba10
    Reference* FindReferenceBySourceID(unsigned int uiSourceID, bool bSkipDeleted, ReferenceList* pList);   // 0x004dba60
    // Working names.
    Reference* FindReferenceOfObject(BaseObject* pObject, bool bSkipDeleted);   // 0x004dbd60
    Reference* FindReferenceOfID(const char* pcID, bool bSkipDeleted);          // 0x004dbbc0: working name
    // iType is 'NPC_', 'CREA' or another object type (MWSE getFirstObjectOfType).
    Reference* GetFirstReferenceOfType(int iType, bool bSkipDeleted);           // 0x004dbef0
    virtual void SetName(const char* pcName);                 // 0x10C (override): 0x004e25e0
    // Working name: the region of an exterior cell (and of an interior cell
    // flagged to behave like one).
    Region* GetRegion();
    int GetExteriorGridX();
    void SetGridX(int iX);
    int GetExteriorGridY();
    void SetGridY(int iY);
    void InsertReference(Reference* pReference);

    char* m_pcName;                    // +0x10
    NiPointer<NiNode> m_pPickObjectsRoot;     // +0x14
    unsigned int m_uiCellFlags;        // +0x18: bit 0 interior, bit 1 has water
    // +0x1C..+0x2B: exterior cells keep these; interior cells reuse the
    // bytes for their ambient/sun/fog colours and fog density.
    union {
        unsigned int m_uiRegionMapColor;   // exteriors
        unsigned int m_uiAmbientColor;     // interiors
    };                                 // +0x1C
    union {
        Landscape* m_pLandscape;           // exteriors
        unsigned int m_uiSunColor;         // interiors
    };                                 // +0x20
    union {
        int m_iGridX;                      // exteriors
        unsigned int m_uiFogColor;         // interiors
    };                                 // +0x24
    union {
        int m_iGridY;                      // exteriors
        float m_fFogDensity;               // interiors
    };                                 // +0x28
    NiPointer<NiNode> m_pStaticObjectsRoot;   // +0x2C
    ReferenceList m_kActors;           // +0x30
    ReferenceList m_kPersistentRefs;   // +0x40
    IteratedList* m_pMovedReferences;  // +0x50: CellMovedReference*
    IteratedList* m_pMoveRefSourceIDs; // +0x54
    ReferenceList m_kTemporaryRefs;    // +0x58
    IteratedList m_kAllSourceMods;     // +0x68
    union {
        FogOfWar* m_pFogOfWar;                 // exteriors
        InteriorFogOfWar* m_pInteriorFogOfWar; // interiors
    };                                 // +0x7C
    TES3File* m_pLastModifyingFile;    // +0x80
    CellMapImage* m_pMapImage;         // +0x84
    IteratedList* m_pMapNotes;         // +0x88
    PathGrid* m_pPathGrid;             // +0x8C
    union {
        float m_fWaterLevel;           // interiors
        Region* m_pRegion;             // exteriors
    };                                 // +0x90
};
MW_ASSERT_OFFSET(Cell, m_uiCellFlags, 0x18);
MW_ASSERT_OFFSET(Cell, m_iGridX, 0x24);
MW_ASSERT_OFFSET(Cell, m_kActors, 0x30);
MW_ASSERT_OFFSET(Cell, m_kPersistentRefs, 0x40);
MW_ASSERT_OFFSET(Cell, m_kTemporaryRefs, 0x58);
MW_ASSERT_OFFSET(Cell, m_pMapNotes, 0x88);
MW_ASSERT_SIZE(Cell, 0x94);

// Reads the record of the creature a leveled list spawned (from its LVCR on)
// into pLeveled and ties it to pReference. False if the record broke off;
// *piNextTag is then the subrecord it stopped at. Working names.
bool LoadLeveledReference(Reference* pReference, Reference* pLeveled, TES3File* pFile, bool bMustBeInMaster,
    bool bAddToCell, Cell* pCell, int* piNextTag);   // 0x004de0a0

#endif // GAME_CELL_H
