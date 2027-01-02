// The map menu's per-frame update while the mouse is over the map: the help
// menu of the nearest door marker on the local map, and of the cell under the
// cursor on the world map.
#include <math.h>
#include <string.h>
#include <game/cell.h>
#include <game/data_handler.h>
#include <game/map_texture_manager.h>   // its declarations keep the compiler's load order
#include <game/menu_frame_calls.h>
#include <game/mouse_controller.h>
#include <game/ui_element_dimensions.h>
#include <game/world_controller.h>

extern UI_ID g_idMenuMap_active_door;   // 0x007d46f4
extern UI_ID g_idMenuMap_last_door;     // 0x007d472c
extern UI_ID g_idMenuMap_local;         // 0x007d4640
extern UI_ID g_idMenuMap_note_marker;   // 0x007d469c
extern UI_ID g_idMenuMap_world_map;     // 0x007d4714
extern UI_ID g_idPartHelpMenu_brick;    // 0x007d7c60
extern Cell* g_pMapHoverCell;           // 0x007d4644: working name; the cell the world map's help menu is for

Element* CreateTooltipMenu(UI_ID id);                                       // 0x00595a40
void UI_ClearAndHideHelpMenu();                                             // 0x00595e30
void __cdecl UI_AddTravelMarkerHelp(Cell* pCell, Element* pMain);           // 0x005f0da0: working name
bool __cdecl UI_ShowMapNoteHelp(int iA, int iB, int iC, int iD, Element* pSource);     // 0x005ef720
bool __cdecl UI_ShowMapObjectHelp(int iA, int iB, int iC, int iD, Element* pSource);   // 0x005ef600

// SetProperty with the property type, for an unsigned id.
class MapElement : public Element {
public:
    void SetPropertyProperty(unsigned short usProperty, Property eValue);   // 0x005dcbc0 (folded): working name
};

#define SQUARE(i) ((i) * (i))
#define LARGER(a, b) ((a) > (b) ? (a) : (b))
#define SMALLER(a, b) ((a) < (b) ? (a) : (b))
#define DISTANCE(a, b) (LARGER(a, b) - SMALLER(a, b))

static inline double MarkerDistance(int iCursorX, int iCursorY, Element* pMarker) {
    const int iMarkerX = pMarker->m_iAbsoluteX;
    const int iMarkerY = pMarker->m_iAbsoluteY;
    return sqrt((double)(SQUARE(DISTANCE(iCursorX, iMarkerX)) + SQUARE(DISTANCE(iCursorY, iMarkerY))));
}

static inline void SetMarkerColour(Element* pMarker, UI_ID idColour) {
    pMarker->SetPaletteColour(idColour);
    pMarker->UpdateSceneColour();
    pMarker->UpdateSceneNodeIfShown(false);
}

static inline bool IsActiveMarker(Element** it) {
    if (it[-1]->m_id != g_idMenuMap_active_door) return false;
    PropertyKey kActive = *(PropertyKey*)&g_idMenuMap_active_door;
    if ((short)it[-1]->GetProperty(kActive, 0x10, 0, 0).m_eProperty == UI_PROPERTY_TRUE) return it[-1]->m_bVisibleAtLastUpdate;
    return false;
}

static inline bool IsHelpFor(Element* pHelp, Element* pMarker) {
    PropertyKey kBrick;
    kBrick.m_id = g_idPartHelpMenu_brick;
    PropertyValue kShown;
    kShown = pHelp->GetProperty(kBrick, 8, 0, 0);
    return kShown.m_pPointer == pMarker;
}

bool UI_MapDragStep(Element*, int, int iData0, int iData1, Element* pSource) {   // 0x005eefe0
    PropertyValue kLast;
    Element* pMenu = UI_FindMenu(g_idMenuMap);
    MouseController* pMouse = g_pWorldController->m_pMouseController;
    const int iCursorX = (int)pMouse->m_fCursorX - 3;
    const int iCursorY = (int)pMouse->m_fCursorY;
    WorldController* pWorld = g_pWorldController;
    const bool bLayoutPending = pMenu->m_iUpdateReqTimestamp != 0;
    double fNearest = 9999999.0;
    Element* pNearest = 0;

    if (pMenu->m_bVisibleAtLastUpdate && pWorld->m_pMenuController->m_idMenuModeRequest == UI_PROPERTY_NULL) {
        Element* pLocal = pMenu->FindChild(g_idMenuMap_local);
        if (pLocal->m_bVisibleAtLastUpdate) {
            for (Element** it = pSource->m_vChildren.end(), **pBegin = pSource->m_vChildren.begin(); it != pBegin; --it) {
                if (!IsActiveMarker(it)) continue;
                double fDistance = MarkerDistance(iCursorX, iCursorY, it[-1]);
                if (fDistance < fNearest) {
                    fNearest = fDistance;
                    pNearest = it[-1];
                }
            }
            PropertyKey kLastDoor = *(PropertyKey*)&g_idMenuMap_last_door;
            kLast = pMenu->GetProperty(kLastDoor, 0x10, 0, 0);
            const bool bNoLastDoor = (short)kLast.m_eProperty == UI_PROPERTY_TRUE;
            PropertyKey kLastPointer = *(PropertyKey*)&g_idMenuMap_last_door;
            kLast = pMenu->GetProperty(kLastPointer, 8, 0, 0);
            Element* pLast = (Element*)kLast.m_pPointer;
            if (fNearest < 15.0) {
                if (pNearest != pLast) {
                    Element* pHelp = UI_FindHelpLayerMenu(UI_ID_HELP_MENU);
                    if (pHelp && IsHelpFor(pHelp, pNearest)) {
                        UI_ClearAndHideHelpMenu();
                    } else {
                        PropertyKey kMarker = *(PropertyKey*)&g_idMenuMap_note_marker;
                        if ((short)pNearest->GetProperty(kMarker, 0x10, 0, 0).m_eProperty == UI_PROPERTY_TRUE) {
                            const int iY = pNearest->m_iAbsoluteY;
                            const int iX = pNearest->m_iAbsoluteX;
                            UI_ShowMapNoteHelp((int)pMenu->GetTopLevelParent(), UI_PROPERTY_OVER, iX, iY, pNearest);
                        } else {
                            const int iY = pNearest->m_iAbsoluteY;
                            const int iX = pNearest->m_iAbsoluteX;
                            UI_ShowMapObjectHelp((int)pMenu->GetTopLevelParent(), UI_PROPERTY_OVER, iX, iY, pNearest);
                        }
                        if (pLast) SetMarkerColour(pLast, UI_PROPERTY_NORMAL_COLOR);
                        SetMarkerColour(pNearest, UI_PROPERTY_NORMAL_PRESSED_COLOR);
                        pMenu->SetProperty((Property)g_idMenuMap_last_door, (int)pNearest, 8);
                    }
                }
            } else if (pLast || bNoLastDoor) {
                if (pLast && !bNoLastDoor) SetMarkerColour(pLast, UI_PROPERTY_NORMAL_COLOR);
                PropertyValue kNone;
                kNone.m_iInteger = UI_PROPERTY_NULL;
                pMenu->SetProperty((Property)g_idMenuMap_last_door, kNone, 0x10);
                UI_ClearAndHideHelpMenu();
            }
        } else {
            Element* pImage = pMenu->FindChild(g_idMenuMap_world_map);
            const int iOriginX = pImage->m_iAbsoluteX;
            const int iX = (int)((iData0 - iOriginX + 8) * (512.0f / UI_GetWidth(pImage)));
            const int iOriginY = pImage->m_iAbsoluteY;
            const int iY = (int)((iOriginY - iData1 + 8) * (512.0f / UI_GetHeight(pImage)));
            Cell* pCell = g_pDataHandler->GetNonDynamicData()->GetCellAtMapPixel(iX, iY);
            Element* pHelp = UI_FindHelpLayerMenu(UI_ID_HELP_MENU);
            if (pCell != g_pMapHoverCell || (pCell && (!pHelp || !pHelp->m_bVisibleAtLastUpdate))) {
                if (!pCell) {
                    UI_ClearAndHideHelpMenu();
                } else if (!pHelp || !pHelp->m_bVisibleAtLastUpdate || !g_pMapHoverCell ||
                    _stricmp(pCell->GetNameOrEmpty(), g_pMapHoverCell->GetNameOrEmpty())) {
                    pHelp = CreateTooltipMenu(UI_ID_HELP_MENU);
                    pHelp->CreateLabel(UI_PROPERTY_NULL, pCell->GetNameOrEmpty(), 0, 0);
                    UI_AddTravelMarkerHelp(pCell, pHelp);
                    pHelp->SetFlag57F2(1);
                }
                g_pMapHoverCell = pCell;
            }
        }
        if (!bLayoutPending && pMenu->m_iUpdateReqTimestamp) pMenu->PerformLayout(true);
    } else {
        FrameCall kCall;
        kCall.m_pElement = pSource;
        kCall.m_pfnHandler = UI_MapDragStep;
        pWorld->m_pMenuController->m_pMenuInputController->RemoveFrameCall(kCall);
        Element* pMap = UI_FindMenu(g_idMenuMap);
        PropertyKey kDoor = *(PropertyKey*)&g_idMenuMap_last_door;
        Element* pDoor = (Element*)pMap->GetProperty(kDoor, 8, 0, 0).m_pPointer;
        if (pDoor) {
            SetMarkerColour(pDoor, UI_PROPERTY_NORMAL_COLOR);
            ((MapElement*)pMap)->SetPropertyProperty(g_idMenuMap_last_door, UI_PROPERTY_NULL);
        }
    }
    return true;
}
