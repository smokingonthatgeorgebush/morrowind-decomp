// The map menu and the small map on the HUD: the pictures of the cells, the
// markers of doors and notes, the map of the world and the fog of war.
#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <string>
#include <vector>
#include <game/cell.h>
#include <game/data_handler.h>
#include <game/debug.h>
#include <game/iterated_list.h>
#include <game/menu_frame_calls.h>
#include <game/mobile.h>
#include <game/node_cast.h>
#include <game/node_children.h>
#include <game/node_properties.h>
#include <game/reference.h>
#include <game/render_properties.h>
#include <game/string_buffer.h>
#include <game/ui.h>
#include <game/world_controller.h>

extern UI_ID g_idMenuMap_active_door;         // 0x007d46f4
extern UI_ID g_idMenuMap_cell;                // 0x007d46d8
extern UI_ID g_idMenuMap_first_local;         // 0x007d469a
extern UI_ID g_idMenuMap_first_world;         // 0x007d45ac
extern UI_ID g_idMenuMap_last_door;           // 0x007d472c
extern UI_ID g_idMenuMap_local;               // 0x007d4640
extern UI_ID g_idMenuMap_map_cell;            // 0x007d4752
extern UI_ID g_idMenuMap_map_layout;          // 0x007d4758
extern UI_ID g_idMenuMap_map_pane;            // 0x007d45f0
extern UI_ID g_idMenuMap_note_marker;         // 0x007d469c
extern UI_ID g_idMenuMap_note_marker_x;       // 0x007d45e8
extern UI_ID g_idMenuMap_note_marker_y;       // 0x007d46d0
extern UI_ID g_idMenuMap_object;              // 0x007d45dc
extern UI_ID g_idMenuMap_origin_left;         // 0x007d475a
extern UI_ID g_idMenuMap_origin_top;          // 0x007d46c8
extern UI_ID g_idMenuMap_pane;                // 0x007d4750
extern UI_ID g_idMenuMap_uncovered;           // 0x007d45c0
extern UI_ID g_idMenuMap_world;               // 0x007d476c
extern UI_ID g_idMenuMap_world_map;           // 0x007d4714
extern UI_ID g_idMenuMap_world_map_created;   // 0x007d4664

extern char g_szEmptyString[];                // 0x007c6180

void UI_ShowMapName(const char* pcName);                       // 0x005f5280
void UI_UncoverMapDoor(Element* pElement);                     // 0x005eddd0
void UI_UncoverNearbyMapDoors();                               // 0x005ef890
void UI_UpdateDetectMarkers(int iObjectType, Element* pMenu);  // 0x005ecac0
// Turns a place in the world into one on a map with pictures of iCellSize. Working name.
void UI_ToMapPosition(NiPoint3* pPosition, int iCellSize);     // 0x005ed190

// A cell's picture on the map. Working names.
struct MapCell {
    Texture* GetTexture() { return m_spTexture; }
    Texture* GetFogOfWar() { return m_spFogOfWar; }
    Cell* GetCell() { return m_pCell; }

    NiPointer<Texture> m_spTexture;      // +0x00
    NiPointer<Texture> m_spFogOfWar;     // +0x04
    float m_fLeft;                       // +0x08
    float m_fTop;                        // +0x0C
    Cell* m_pCell;                       // +0x10
    std::vector<Reference*> m_vDoors;    // +0x14
};

// The start of WorldController::m_pMapController.
struct MapController {
    std::vector< std::vector<MapCell> > m_vRows;
};

static inline int GetNoteX(MapNote* p) { return (int)p->m_fX; }
static inline int GetNoteY(MapNote* p) { return (int)p->m_fY; }

#define MAP_CELL_SIZE 0x200
#define SMALL_MAP_CELL_SIZE 0x100
#define MAP_DARK 1
#define CLAMP_BOTH ((TextureMap::ClampMode)0)

static inline PropertyValue ValueOf(int iValue) {
    PropertyValue kValue;
    kValue.m_iInteger = iValue;
    return kValue;
}

static inline PropertyValue ValueOf(void* pValue) {
    PropertyValue kValue;
    kValue.m_pPointer = pValue;
    return kValue;
}

static inline PropertyValue IDValue(UI_ID id) {
    PropertyValue kValue;
    kValue.m_eProperty = id;
    return kValue;
}

// A cast for an object that is there; AsNode of node_cast.h also takes none.
static inline NiNode* ToNode(NiAVObject* pObject) { return (NiNode*)(IsNode(pObject) ? pObject : 0); }

static inline void SetState(Element* p, UI_ID id, Property eValue) {
    PropertyValue kValue;
    kValue = ValueOf(eValue);
    p->SetProperty((unsigned short)id, kValue, UI_PROPERTY_TYPE_PROPERTY);
}

static inline void SetInteger(Element* p, UI_ID id, int iValue) {
    PropertyValue kValue = ValueOf(iValue);
    p->SetProperty((unsigned short)id, kValue, 1);
}

static inline void SetPointer(Element* p, UI_ID id, void* pValue) {
    PropertyValue kValue;
    kValue.m_pPointer = pValue;
    p->SetProperty((unsigned short)id, kValue, 8);
}

// Whether a property has one of the constant values. The second form reads the key into a variable first.
#define HAS_STATE(pElement, id, eValue) \
    ((pElement)->GetProperty(*(PropertyKey*)&(id), UI_PROPERTY_TYPE_PROPERTY, 0, 0).m_eProperty == (Property)(eValue))
#define HAS_STATE_BY_KEY(pElement, kKey, id, eValue) \
    ((kKey) = *(PropertyKey*)&(id), (pElement)->GetProperty(kKey, UI_PROPERTY_TYPE_PROPERTY, 0, 0).m_eProperty == (Property)(eValue))

static inline void SetX(Element* p, int iX) {
    if (p->m_iPositionX != iX) p->m_bFlagPosChanged = true;
    p->m_iCachedOffsetX += iX - p->m_iPositionX;
    p->m_iPositionX = iX;
}

static inline void SetY(Element* p, int iY) {
    if (p->m_iPositionY != iY) p->m_bFlagPosChanged = true;
    p->m_iCachedOffsetY += iY - p->m_iPositionY;
    p->m_iPositionY = iY;
}

static inline void SetElementText(Element* pElement, const char* pcText) { pElement->SetTextString(pcText); }

static inline NiPointer<Texture>& ContentTexture(Element* pElement) {
    return *(NiPointer<Texture>*)pElement->m_pad090;
}

static inline void SetContentTexture(Element* pElement, Texture* pTexture) {
    ContentTexture(pElement) = pTexture;
    pElement->m_bFlagContentChanged = true;
    pElement->m_strRawText = g_szEmptyString;
}

static inline void SetContentType(Element* pElement, int iType) {
    pElement->m_bFlagContentChanged = false;
    if (pElement->m_iContentType != iType) pElement->m_bFlagContentChanged = true;
    pElement->m_iContentType = iType;
}

static inline void SetMap(TextureMapArray& kMaps, unsigned int uiIndex, TextureMap* const& rpMap) {
    if (uiIndex < kMaps.m_uiMaxSize) {
        if (uiIndex >= kMaps.m_uiSize) {
            kMaps.m_uiSize = uiIndex + 1;
            if (rpMap) kMaps.m_uiCount++;
        } else if (rpMap) {
            if (!kMaps.m_ppMaps[uiIndex]) kMaps.m_uiCount++;
        } else if (kMaps.m_ppMaps[uiIndex]) {
            kMaps.m_uiCount--;
        }
        kMaps.m_ppMaps[uiIndex] = rpMap;
    }
}

static inline void SetDarkMap(TexturingProperty* pTexturing, TextureMap* pMap) {
    if (pMap != pTexturing->GetMaps().m_ppMaps[MAP_DARK]) {
        delete pTexturing->GetMaps().m_ppMaps[MAP_DARK];
        SetMap(pTexturing->GetMaps(), MAP_DARK, pMap);
    }
}

static inline void SetBaseClampMode(TexturingProperty* pTexturing, TextureMap::ClampMode eMode) {
    TextureMap* pMap = pTexturing->GetMaps().m_ppMaps[TexturingProperty::MAP_BASE];
    if (!pMap) {
        pMap = new TextureMap;
        SetMap(pTexturing->GetMaps(), TexturingProperty::MAP_BASE, pMap);
    }
    pMap->m_eClampMode = eMode;
}

// The element's fields, as the game reads and sets them. Working names.
static inline UI_ID GetID(Element* p) { return p->m_id; }
static inline bool IsShown(Element* p) { return p->m_bVisibleAtLastUpdate; }
static inline int GetX(Element* p) { return p->m_iPositionX; }
static inline int GetY(Element* p) { return p->m_iPositionY; }
static inline Element* GetParent(Element* p) { return p->m_pParent; }
static inline void SetConsumesMouseEvents(Element* p, bool b) { p->m_bFlagConsumeMouseEvents = b; }

static inline void SetImageScale(Element* p, float fX, float fY) {
    p->m_fImageScaleX = fX;
    p->m_fImageScaleY = fY;
}

static inline void SetAlignment(Element* p, float fX, float fY) {
    p->m_fAbsolutePositionAlignX = fX;
    p->m_fAbsolutePositionAlignY = fY;
}

static inline MapNote* GetCurrentNote(IteratedList* pNotes) { return (MapNote*)pNotes->m_pCursor->GetData(); }

void UI_UpdateMapNotes() {   // 0x005e99c0
    Element* pMenu = UI_FindMenu((unsigned short)g_idMenuMap);
    Element* pMulti = UI_FindMenu((unsigned short)g_idMenuMulti);
    SetState(pMenu, g_idMenuMap_first_world, UI_PROPERTY_TRUE);
    SetState(pMenu, g_idMenuMap_first_local, UI_PROPERTY_TRUE);
    bool bVisible = IsShown(pMenu);
    pMenu->SetVisible(true);
    pMenu->TimingUpdate();
    if (pMulti) pMulti->TimingUpdate();

    MapController* pMap = (MapController*)g_pWorldController->m_pMapController;
    SetInteger(pMenu, g_idMenuMap_origin_left, (int)floor(pMap->m_vRows[0][0].m_fLeft + 0.5f));
    SetInteger(pMenu, g_idMenuMap_origin_top, (int)floor(pMap->m_vRows[0][0].m_fTop + 0.5f));

    Cell* pCurrentCell = g_pDataHandler->GetCurrentCell();
    char* pcName = g_kThreadSafeStringBuffer.Get();
    if (g_pDataHandler->m_bCellTestRunning && !pCurrentCell->IsInterior()) {
        sprintf(pcName, "%s, %d %d", pCurrentCell->GetObjectID(), pCurrentCell->GetExteriorGridX(), pCurrentCell->GetExteriorGridY());
        SetElementText(pMenu, pcName);
        UI_ShowMapName(pcName);
    } else {
        SetElementText(pMenu, pCurrentCell->GetObjectID());
        UI_ShowMapName(pCurrentCell->GetObjectID());
    }

    int iMenus = 1;
    int iCellSize = MAP_CELL_SIZE;
    float fScale = 2.0f;
    Element* pMapMenu = pMenu;
    Element* pRow;
    Element* pPane = pMenu->Get58((unsigned short)g_idMenuMap_pane);
    Element* pMapPane = pMenu->Get58((unsigned short)g_idMenuMap_map_pane);
    if (pMulti) iMenus = 2;
    do {
        int iRows = pMap->m_vRows.size();
        int iColumns = 0;
        int iRow, iColumn;
        for (iRow = 0; iRow < iRows; iRow++) iColumns = __max(iColumns, pMap->m_vRows[iRow].size());

        // The markers still marked at the end are not used any more.
        Element** it;
        it = pPane->m_vChildren.begin();
        Element** itPaneEnd = pPane->m_vChildren.end();
        for (; it != itPaneEnd; ++it) {
            if (GetID(*it) == g_idMenuMap_active_door) SetState(*it, g_idMenuMap_active_door, UI_PROPERTY_FALSE);
        }

        Element** itRow = pMapPane->m_vChildren.begin();
        for (iRow = 0; iRow < iRows; ++itRow, iRow++) {
            if (itRow == pMapPane->m_vChildren.end()) {
                pRow = pMapPane->CreateBlock((unsigned short)g_idMenuMap_map_layout, false);
                pRow->SetAutoWidth(true);
                pRow->SetAutoHeight(true);
                SetConsumesMouseEvents(pRow, false);
                itRow = pMapPane->m_vChildren.end() - 1;
            } else {
                pRow = *itRow;
            }
            Element** itCell = pRow->m_vChildren.begin();
            for (iColumn = 0; iColumn < iColumns; ++itCell, iColumn++) {
                Element* pImage;
                if (itCell == pRow->m_vChildren.end()) {
                    pImage = pRow->CreateImage((unsigned short)g_idMenuMap_map_cell, g_szEmptyString, false);
                    pImage->SetProperty(UI_PROPERTY_IS_PART, IDValue(g_idMenuMap_map_cell), UI_PROPERTY_TYPE_PROPERTY);
                    SetImageScale(pImage, fScale, fScale);
                    pImage->SetWidth(iCellSize);
                    pImage->SetHeight(iCellSize);
                    SetConsumesMouseEvents(pImage, false);
                    itCell = pRow->m_vChildren.end() - 1;
                } else {
                    pImage = *itCell;
                }
                if (iColumn < pMap->m_vRows[iRow].size()) {
                    SetContentTexture(pImage, 0);
                    SetContentTexture(pImage, pMap->m_vRows[iRow][iColumn].GetTexture());
                    SetPointer(pImage, g_idMenuMap_cell, pMap->m_vRows[iRow][iColumn].GetCell());
                }
            }
            --itCell;
            while (itCell + 1 != pRow->m_vChildren.end()) delete *(itCell + 1);
        }
        --itRow;
        while (itRow + 1 != pMapPane->m_vChildren.end()) delete *(itRow + 1);
        pMenu->PerformLayout(1);
        pMenu->TimingUpdate();
        SetState(pMenu, g_idMenuMap_last_door, UI_PROPERTY_NULL);

        for (iRow = 0; iRow < iRows; iRow++) {
            for (iColumn = 0; iColumn < iColumns; iColumn++) {
                int iDoors = pMap->m_vRows[iRow][iColumn].m_vDoors.size();
                if (!iDoors) continue;
                int iDoor = 0;
                PropertyKey kKey;
                it = pPane->m_vChildren.begin();
                Element** itMarkerEnd = pPane->m_vChildren.end();
                for (; it != itMarkerEnd;) {
                    Element* pMarker = *it;
                    if (GetID(pMarker) == g_idMenuMap_active_door && HAS_STATE(pMarker, g_idMenuMap_active_door, UI_PROPERTY_FALSE)
                            && HAS_STATE_BY_KEY(pMarker, kKey, g_idMenuMap_note_marker, UI_PROPERTY_FALSE)) {
                        Reference* pDoor = pMap->m_vRows[iRow][iColumn].m_vDoors[iDoor];
                        NiPoint3 kPosition;
                        kPosition = pDoor->m_kPosition;
                        if (GetID(pMapMenu) == g_idMenuMap) UI_ToMapPosition(&kPosition, MAP_CELL_SIZE);
                        else UI_ToMapPosition(&kPosition, SMALL_MAP_CELL_SIZE);
                        int iX = (int)floor(kPosition.x - 2.5f);
                        int iY = (int)floor(kPosition.y + 2.5f);
                        SetState(pMarker, g_idMenuMap_active_door, UI_PROPERTY_TRUE);
                        SetPointer(pMarker, g_idMenuMap_object, pDoor);
                        SetPointer(pMarker, g_idMenuMap_cell, pMap->m_vRows[iRow][iColumn].GetCell());
                        SetX(pMarker, iX);
                        SetY(pMarker, iY);
                        pMarker->SetPaletteColour(UI_PROPERTY_NORMAL_COLOR);
                        SetState(pMarker, g_idMenuMap_note_marker, UI_PROPERTY_FALSE);
                        SetState(pMarker, g_idMenuMap_uncovered, UI_PROPERTY_FALSE);
                        pMarker->SetVisible(false);
                        UI_UncoverMapDoor(pMarker);
                        iDoor++;
                    }
                    ++it;
                    if (iDoor >= iDoors) break;
                }
                while (iDoor < iDoors) {
                    Reference* pDoor = pMap->m_vRows[iRow][iColumn].m_vDoors[iDoor];
                    NiPoint3 kPosition;
                    kPosition = pDoor->m_kPosition;
                    if (GetID(pMapMenu) == g_idMenuMap) UI_ToMapPosition(&kPosition, MAP_CELL_SIZE);
                    else UI_ToMapPosition(&kPosition, SMALL_MAP_CELL_SIZE);
                    int iX = (int)floor(kPosition.x - 2.5f);
                    int iY = (int)floor(kPosition.y + 2.5f);
                    Element* pMarker = pPane->CreateImage((unsigned short)g_idMenuMap_active_door, "textures\\door_icon.tga", false);
                    pMarker->SetWidth(3);
                    pMarker->SetHeight(3);
                    SetState(pMarker, g_idMenuMap_active_door, UI_PROPERTY_TRUE);
                    SetPointer(pMarker, g_idMenuMap_object, pDoor);
                    SetPointer(pMarker, g_idMenuMap_cell, pMap->m_vRows[iRow][iColumn].GetCell());
                    pMarker->SetProperty(UI_PROPERTY_SCALE, ValueOf(UI_PROPERTY_FALSE), UI_PROPERTY_TYPE_PROPERTY);
                    SetAlignment(pMarker, -32668.0f, -32668.0f);
                    SetConsumesMouseEvents(pMarker, false);
                    SetX(pMarker, iX - 2);
                    SetY(pMarker, iY + 2);
                    pMarker->SetPaletteColour(UI_PROPERTY_NORMAL_COLOR);
                    SetState(pMarker, g_idMenuMap_note_marker, UI_PROPERTY_FALSE);
                    SetState(pMarker, g_idMenuMap_uncovered, UI_PROPERTY_FALSE);
                    pMarker->SetVisible(false);
                    UI_UncoverMapDoor(pMarker);
                    iDoor++;
                }
            }
        }

        if (GetID(pMapMenu) == g_idMenuMap) {
            int iLastRowY = 0;
            Element* pImage;
            for (pImage = pPane->FindChildByTag58(g_idMenuMap_map_cell); pImage;
                 pImage = pPane->FindChildAfterTag58((unsigned short)g_idMenuMap_map_cell, &pImage)) {
                iLastRowY = GetY(GetParent(pImage));
            }
            for (pImage = pPane->FindChildByTag58((unsigned short)g_idMenuMap_map_cell); pImage;
                 pImage = pPane->FindChildAfterTag58((unsigned short)g_idMenuMap_map_cell, &pImage)) {
                PropertyKey kCell = *(PropertyKey*)&g_idMenuMap_cell;
                Cell* pCell = (Cell*)pImage->GetProperty(kCell, 8, 0, 0).m_pPointer;
                if (pCell) {
                    // An interior's notes go by its last picture.
                    if (!pCell->IsInterior() || (GetX(pImage) == 0 && GetY(GetParent(pImage)) == iLastRowY)) {
                        IteratedList* pNotes = pCell->m_pMapNotes;
                        if (pNotes) {
                            int iNotes = pNotes->GetCount();
                            if (iNotes) {
                                MapNote* pNote = (MapNote*)pNotes->GetFirst()->GetData();
                                int iNote = 0;
                                PropertyKey kKey;
                                it = pPane->m_vChildren.begin();
                                Element** itNoteEnd = pPane->m_vChildren.end();
                                for (; it != itNoteEnd;) {
                                    Element* pMarker = *it;
                                    if (GetID(pMarker) == g_idMenuMap_active_door && HAS_STATE(pMarker, g_idMenuMap_active_door, UI_PROPERTY_FALSE)
                                        && HAS_STATE_BY_KEY(pMarker, kKey, g_idMenuMap_note_marker, UI_PROPERTY_TRUE)) {
                                        pMarker->SetFilename("icons\\map_marker_red.tga");
                                        if (pCell->IsInterior()) {
                                            SetX(pMarker, GetNoteX(pNote) << 4);
                                            SetY(pMarker, GetNoteY(pNote) << 4);
                                        } else {
                                            SetX(pMarker, GetX(pImage) + GetX(GetParent(pImage)) + (GetNoteX(pNote) << 4));
                                            SetY(pMarker, GetY(pImage) + GetY(GetParent(pImage)) + (GetNoteY(pNote) << 4));
                                        }
                                        SetState(pMarker, g_idMenuMap_active_door, UI_PROPERTY_TRUE);
                                        SetState(pMarker, g_idMenuMap_object, UI_PROPERTY_NULL);
                                        SetPointer(pMarker, g_idMenuMap_cell, pCell);
                                        pMarker->SetVisible(true);
                                        pMarker->SetPaletteColour(UI_PROPERTY_NORMAL_COLOR);
                                        SetState(pMarker, g_idMenuMap_uncovered, UI_PROPERTY_TRUE);
                                        SetState(pMarker, g_idMenuMap_note_marker, UI_PROPERTY_TRUE);
                                        SetInteger(pMarker, g_idMenuMap_note_marker_x, GetNoteX(pNote));
                                        SetInteger(pMarker, g_idMenuMap_note_marker_y, GetNoteY(pNote));
                                        iNote++;
                                        pNotes->GetNext();
                                        if (!pNotes->m_pCursor) break;
                                        pNote = GetCurrentNote(pNotes);
                                    }
                                    ++it;
                                    if (iNote >= iNotes) break;
                                }
                                while (iNote < iNotes) {
                                    Element* pMarker = pPane->CreateImage((unsigned short)g_idMenuMap_active_door, "icons\\map_marker_red.tga", false);
                                    if (pCell->IsInterior()) {
                                        SetX(pMarker, GetNoteX(pNote) << 4);
                                        SetY(pMarker, GetNoteY(pNote) << 4);
                                    } else {
                                        SetX(pMarker, GetX(pImage) + GetX(GetParent(pImage)) + (GetNoteX(pNote) << 4));
                                        SetY(pMarker, GetY(pImage) + GetY(GetParent(pImage)) + (GetNoteY(pNote) << 4));
                                    }
                                    SetState(pMarker, g_idMenuMap_active_door, UI_PROPERTY_TRUE);
                                    SetState(pMarker, g_idMenuMap_object, UI_PROPERTY_NULL);
                                    SetPointer(pMarker, g_idMenuMap_cell, pCell);
                                    pMarker->SetVisible(true);
                                    pMarker->SetPaletteColour(UI_PROPERTY_NORMAL_COLOR);
                                    SetState(pMarker, g_idMenuMap_uncovered, UI_PROPERTY_TRUE);
                                    SetState(pMarker, g_idMenuMap_note_marker, UI_PROPERTY_TRUE);
                                    SetInteger(pMarker, g_idMenuMap_note_marker_x, GetNoteX(pNote));
                                    SetInteger(pMarker, g_idMenuMap_note_marker_y, GetNoteY(pNote));
                                    pMarker->SetWidth(7);
                                    pMarker->SetHeight(7);
                                    pMarker->SetProperty(UI_PROPERTY_SCALE, ValueOf(UI_PROPERTY_FALSE), UI_PROPERTY_TYPE_PROPERTY);
                                    SetAlignment(pMarker, -32668.0f, -32668.0f);
                                    SetConsumesMouseEvents(pMarker, false);
                                    iNote++;
                                    pNotes->GetNext();
                                    if (!pNotes->m_pCursor) break;
                                    pNote = GetCurrentNote(pNotes);
                                }
                            }
                        }
                    }
                }
            }
        }

        Element** const itFirst = pPane->m_vChildren.begin();
        it = itFirst;
        for (; it != pPane->m_vChildren.end();) {
            if (GetID(*it) == g_idMenuMap_active_door && HAS_STATE(*it, g_idMenuMap_active_door, UI_PROPERTY_FALSE)) {
                Element* pMarker = *it;
                pPane->m_vChildren.erase(it);
                delete pMarker;
            } else {
                ++it;
            }
        }
        UI_UncoverNearbyMapDoors();

        pMapMenu = pMulti;
        pPane = pMulti->Get58((unsigned short)g_idMenuMap_pane);
        pMapPane = pMulti->Get58((unsigned short)g_idMenuMap_map_pane);
        iCellSize = SMALL_MAP_CELL_SIZE;
        fScale = 1.0f;
    } while (--iMenus);

    pMenu->TimingUpdate();
    if (g_pWorldController->GetMobilePlayer()->GetActorBit(MOBILE_BIT_WEREWOLF)) {
        UI_UpdateDetectMarkers('_CPN', UI_FindMenu((unsigned short)g_idMenuMap));
        UI_UpdateDetectMarkers('_CPN', UI_FindMenu((unsigned short)g_idMenuMulti));
    } else {
        UI_UpdateDetectMarkers('AERC', UI_FindMenu((unsigned short)g_idMenuMap));
        UI_UpdateDetectMarkers('AERC', UI_FindMenu((unsigned short)g_idMenuMulti));
    }
    UI_UpdateMapAndMultiMenus('HCNE');
    UI_UpdateMapAndMultiMenus('KCOL');

    Element* pLocal = pMenu->Get58((unsigned short)g_idMenuMap_local);
    Element* pWorld = pMenu->Get58((unsigned short)g_idMenuMap_world);
    bool bLocalShown = IsShown(pLocal);
    bool bWorldShown = IsShown(pWorld);
    if (pLocal && !bLocalShown) pLocal->SetVisible(true);
    if (pWorld && !bWorldShown) pWorld->SetVisible(true);
    pMenu->PerformLayout(1);
    pMenu->TimingUpdate();
    pMenu->SetVisible(bVisible);

    Element* pWorldMap = pMenu->Get58((unsigned short)g_idMenuMap_world_map);
    PropertyKey kKey;
    if (IsShown(pWorldMap) && HAS_STATE_BY_KEY(pMenu, kKey, g_idMenuMap_world_map_created, UI_PROPERTY_FALSE)) {
        SetContentTexture(pWorldMap, (Texture*)(NiSourceTexture*)g_pDataHandler->GetNonDynamicData()->m_spMapTexture);
        Texture* pTexture = ContentTexture(pWorldMap);
        NiAVObject* pNode = pWorldMap->m_pSceneNode;
        if (pTexture && pNode && ToNode(pNode)) {
            pNode = NODE_CHILDREN(ToNode(pNode))->GetAt(0);
            if (pNode) {
                TexturingProperty* pTexturing = (TexturingProperty*)(NiProperty*)pNode->GetProperty(PROPERTY_TEXTURING);
                pTexturing->SetBaseTexture(pTexture);
            }
        }
        pNode->UpdateProperties();
        pNode->Update(0.0f, false, true);
        SetState(pMenu, g_idMenuMap_world_map_created, UI_PROPERTY_TRUE);
        SetContentType(pWorldMap, UI_PROPERTY_NULL);
        pWorldMap->SetVisible(true);
    }

    pPane = pMenu->Get58((unsigned short)g_idMenuMap_map_pane);
    if (!(g_pWorldController->m_pMenuController->GetGameplayFlags() & GAMEPLAY_FLAG_FOG_OF_WAR_DISABLED)) {
        for (unsigned int uiRow = 0; uiRow < pMap->m_vRows.size(); uiRow++) {
            pRow = pPane->m_vChildren[uiRow];
            for (unsigned int uiColumn = 0; uiColumn < pMap->m_vRows[uiRow].size(); uiColumn++) {
                Element* pImage = pRow->m_vChildren[uiColumn];
                NiAVObject* pNode = pImage->m_pSceneNode;
                if (pNode && ToNode(pNode)) {
                    NiAVObject* pBlock = NODE_CHILDREN(ToNode(pNode))->GetAt(0);
                    if (!pBlock) {
                        ReportWarning("Menumap :: darkmap - block is not a node");
                    } else {
                        TexturingProperty* pTexturing = (TexturingProperty*)(NiProperty*)pBlock->GetProperty(PROPERTY_TEXTURING);
                        if (!pTexturing) ReportWarning("MenuMap: map block has no texturing property");
                        TextureMap* pDark = pTexturing->GetMaps().m_ppMaps[MAP_DARK];
                        if (!pDark) {
                            SetDarkMap(pTexturing, new TextureMap(pMap->m_vRows[uiRow][uiColumn].GetFogOfWar(), 0, CLAMP_BOTH, TextureMap::FILTER_BILINEAR));
                            SetBaseClampMode(pTexturing, CLAMP_BOTH);
                        } else {
                            pDark->m_spTexture = 0;
                            pDark->m_spTexture = pMap->m_vRows[uiRow][uiColumn].GetFogOfWar();
                        }
                    }
                }
            }
        }
    }

    if (pLocal && !bLocalShown) pLocal->SetVisible(false);
    if (pWorld && !bWorldShown) pWorld->SetVisible(false);
    UI_UpdateMapMarkers(pMenu, 0);
    UI_UpdateMapMarkers(pMulti, 0);
    pMenu->PerformLayout(1);
    pMulti->PerformLayout(1);
    UI_MapFrameUpdate(pMenu, UI_PROPERTY_TRUE, 0, 0, pMenu);
}
