// Click and drag handlers of the map, barter, preferences and inventory menus.
// Function names are working names.
#include <game/cell.h>
#include <game/debug.h>
#include <game/game.h>
#include <game/reference.h>
#include <game/ui.h>
#include <game/world_controller.h>

extern UI_ID g_idMenuPrefs;                         // 0x007d522c
extern UI_ID g_idMenuPrefs_trans_slider;            // 0x007d5168
extern UI_ID g_idPartScrollBar_current;             // 0x007d8078
extern UI_ID g_idMenuMap_cell;                      // 0x007d46d8
extern UI_ID g_idMenuMap_object;                    // 0x007d45dc
extern UI_ID g_idMenuMap_note_marker;               // 0x007d469c
extern UI_ID g_idMenuMap_note_marker_x;             // 0x007d45e8
extern UI_ID g_idMenuMap_note_marker_y;             // 0x007d46d0
extern UI_ID g_idPartHelpMenu_brick;                // 0x007d7c60
extern UI_ID g_idPartHelpMenu_object;               // 0x007d7c50
extern UI_ID g_idPartHelpMenu_main;                 // 0x007d7b60
extern Element* g_pUIMainRoot;                      // 0x007d1c28
extern Element* g_pUIHelpRoot;                      // 0x007d1c74

Element* __cdecl CreateTooltipMenu(UI_ID id);            // 0x00595a40
void __cdecl UI_AddTravelMarkerHelp(Cell* pCell, Element* pMain);   // 0x005f0da0: working name
void __cdecl UI_ApplyTransparency(Element* pElement);   // 0x00602200: working name

// Applies the menu transparency to a root element and its children.
inline void UI_SetRootTransparency(Element* pRoot) {
    if (pRoot) {
        if ((short)pRoot->GetProperty((int)0xFFFF8051, 0x10, 0, 0).m_eProperty == (short)0x80BD) {
            pRoot->SetMenuAlpha(g_pWorldController->m_fMenuAlpha);
            pRoot->UpdateSceneColour();
            pRoot->UpdateSceneNodeIfShown(true);
        }
        for (Element** it = pRoot->m_vChildren.begin(), **pEnd = pRoot->m_vChildren.end(); it != pEnd; ++it)
            UI_ApplyTransparency(*it);
    }
}

static inline int GetScrollCurrent(Element* pScrollBar) {
    PropertyKey kCurrent;
    kCurrent.m_id = g_idPartScrollBar_current;
    return pScrollBar->GetProperty(kCurrent, 1, 0, 0).m_iInteger;
}

bool UI_OnTransparencySlider() {   // 0x00602030
    Element* pMenu = UI_FindMenu(g_idMenuPrefs);
    Element* pSlider = pMenu->Get58(g_idMenuPrefs_trans_slider);
    g_pWorldController->m_fMenuAlpha = GetScrollCurrent(pSlider) * 0.01f;
    UI_SetRootTransparency(g_pUIMainRoot);
    UI_SetRootTransparency(g_pUIHelpRoot);
    return true;
}

bool __cdecl UI_ShowMapNoteHelp(int iA, int iB, int iC, int iD, Element* pSource) {   // 0x005ef720
    PropertyKey kMarker = *(PropertyKey*)&g_idMenuMap_note_marker;
    if ((short)pSource->GetProperty(kMarker, 0x10, 0, 0).m_eProperty == (short)0x80BD) {
        PropertyKey kCell = *(PropertyKey*)&g_idMenuMap_cell;
        Cell* pCell = (Cell*)pSource->GetProperty(kCell, 8, 0, 0).m_pPointer;
        float afPosition[2];
        PropertyKey kX = *(PropertyKey*)&g_idMenuMap_note_marker_x;
        afPosition[0] = (float)pSource->GetProperty(kX, 1, 0, 0).m_iInteger;
        PropertyKey kY = *(PropertyKey*)&g_idMenuMap_note_marker_y;
        afPosition[1] = (float)pSource->GetProperty(kY, 1, 0, 0).m_iInteger;
        MapNote* pNote = pCell->FindMapNote(afPosition);
        if (pNote) {
            Element* pBrick = 0;
            Element* pOld = UI_FindHelpLayerMenu((UI_ID)0xFFFF8105);
            if (pOld) {
                PropertyKey kBrick;
                kBrick.m_id = g_idPartHelpMenu_brick;
                pBrick = (Element*)pOld->GetProperty(kBrick, 8, 0, 0).m_pPointer;
            }
            if (pBrick != pSource) {
                Element* pHelp = CreateTooltipMenu((UI_ID)0xFFFF8105);
                pHelp->SetProperty((Property)(unsigned short)g_idPartHelpMenu_brick, (int)pSource, 8);
                PropertyValue kObject;
                kObject.m_iInteger = 0xFFFF80B4;
                pHelp->SetProperty((Property)(unsigned short)g_idPartHelpMenu_object, kObject, 0x10);
                Element* pMain = pHelp->Get58(g_idPartHelpMenu_main);
                PropertyValue kWidth;
                kWidth.m_iInteger = 500;
                pMain->SetProperty((Property)0xFFFF802F, kWidth, 1);
                pMain->CreateLabel((UI_ID)0xFFFF80B4, pNote->m_pcText, 0, 0);
                pMain->SetVisible(true);
                UI_ExpireHelpMenu();
            }
        }
    }
    return true;
}

bool __cdecl UI_ShowMapObjectHelp(int iA, int iB, int iC, int iD, Element* pSource) {   // 0x005ef600
    PropertyKey kObject = *(PropertyKey*)&g_idMenuMap_object;
    Reference* pReference = (Reference*)pSource->GetProperty(kObject, 8, 0, 0).m_pPointer;
    if (!pReference->m_pBaseObject) {
        DebugTrace("You have a bad door with no data and bad extra");
        return false;
    }
    if (pReference) {
        Element* pBrick = 0;
        Element* pOld = UI_FindHelpLayerMenu((UI_ID)0xFFFF8105);
        if (pOld) {
            PropertyKey kBrick;
            kBrick.m_id = g_idPartHelpMenu_brick;
            pBrick = (Element*)pOld->GetProperty(kBrick, 8, 0, 0).m_pPointer;
        }
        if (pBrick != pSource) {
            Element* pMain = CreateTooltipMenu((UI_ID)0xFFFF8105);
            pMain->SetProperty((Property)(unsigned short)g_idPartHelpMenu_brick, (int)pSource, 8);
            pMain->SetProperty((Property)(unsigned short)g_idPartHelpMenu_object, (int)pReference, 8);
            pMain = pMain->Get58(g_idPartHelpMenu_main);
            if (pReference->GetAttachedTravelDestination()) {
                Cell* pCell = ((TravelDestination*)pReference->GetAttachedTravelDestination())->m_pCell;
                pMain->CreateLabel((UI_ID)0xFFFF80B4, pCell->GetObjectID(), 0, 0);
                UI_AddTravelMarkerHelp(((TravelDestination*)pReference->GetAttachedTravelDestination())->m_pCell, pMain);
            }
            pMain->SetVisible(true);
            UI_ExpireHelpMenu();
        }
    }
    return true;
}
