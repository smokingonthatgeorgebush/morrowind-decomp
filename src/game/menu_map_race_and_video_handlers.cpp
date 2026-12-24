// The map note delete button, the race/sex menu's rotate slider and refresh, the
// render distance slider and the drag bar's double click. Function names are
// working names unless a header already has them.
#include <game/game.h>
#include <game/cell.h>
#include <game/ni_matrix.h>
#include <game/ui.h>
#include <game/world_controller.h>
#include <ni/NiAVObject.h>
#include <windows.h>

extern UI_ID g_idMenuMapNoteEdit;               // 0x007d4800
extern UI_ID g_idMenuMapNoteEdit_click_x;       // 0x007d47f4
extern UI_ID g_idMenuMapNoteEdit_click_y;       // 0x007d47b0
extern UI_ID g_idMenuMapNoteEdit_cell;          // 0x007d47da
extern "C" int __cdecl UI_GetMessageBoxButton();          // 0x005f2160
void __cdecl UI_UpdateMapNotes();                    // 0x005e99c0

bool UI_DeleteMapNote() {                       // 0x005f0c60
    if (UI_GetMessageBoxButton()) return true;
    Element* pNote = UI_FindMenu(g_idMenuMapNoteEdit);
    float afPosition[2];
    PropertyKey kX = *(PropertyKey*)&g_idMenuMapNoteEdit_click_x;
    afPosition[0] = (float)pNote->GetProperty(kX, 1, 0, 0).m_iInteger;
    PropertyKey kY = *(PropertyKey*)&g_idMenuMapNoteEdit_click_y;
    afPosition[1] = (float)pNote->GetProperty(kY, 1, 0, 0).m_iInteger;
    PropertyKey kCell;
    kCell.m_id = g_idMenuMapNoteEdit_cell;
    Cell* pCell = (Cell*)pNote->GetProperty(kCell, 8, 0, 0).m_pPointer;
    pCell->RemoveMapNote(afPosition);
    Element* pMenu = UI_FindMenu(g_idMenuMapNoteEdit);
    if (pMenu) {
        g_pWorldController->m_pMenuController->m_pMenuInputController->m_pTextInputFocus = 0;
        delete pMenu;
    }
    UI_UpdateMapNotes();
    return true;
}

// The part of an NiAVObject the slider below turns.
struct NodeTransform {
    char m_pad00[0x2C];
    NiMatrix3 m_kLocalRotation;                 // +0x2C
};

extern UI_ID g_idMenuRaceSex;                   // 0x007d57c8
extern UI_ID g_idMenuRaceSex_Okbutton;          // 0x007d5822
extern UI_ID g_idMenuRaceSex_SelectedText;      // 0x007d57bc
extern UI_ID g_idMenuRaceSex_Slider;            // 0x007d58a8
extern UI_ID g_idPartScrollBar_current;         // 0x007d8078
extern "C" NiAVObject* g_g007d580c;             // 0x007d580c
extern float g_fRaceSexRotation;                // 0x007d57f4
void __cdecl FUN_0060a4a0();                    // 0x0060a4a0
void __cdecl UI_RaceSexSelectRace(Element* pSelected, int iA, int iB, int iC, Element* pSource);   // 0x0060bb60
bool UI_RequestMenuModeOn(UI_ID id);            // 0x00595230
bool UI_StatReviewEvent(Element* pSource, int iA, int iB, int iC, int iD);   // 0x0060b940

void UI_RefreshRaceSexMenu() {                  // 0x0060bcb0
    FUN_0060a4a0();
    Element* pMenu = UI_FindMenu(g_idMenuRaceSex);
    UI_RequestMenuModeOn(g_idMenuRaceSex);
    if (g_pWorldController->m_pMenuController->m_pMenuInputController->m_abUnknownA0[3] && pMenu) {
        pMenu->TimingUpdate();
        PropertyKey kOk;
        kOk.m_id = g_idMenuRaceSex_Okbutton;
        Element* pOk = (Element*)pMenu->GetProperty(kOk, 8, 0, 0).m_pPointer;
        pOk->SetText((const char*)g_pWorldController->GetGameSettingValue(0x1D));
        pOk->SetProperty((Property)0xFFFF8035, (int)UI_StatReviewEvent, 0x20);
        pMenu->PerformLayout(1);
    }
    PropertyKey kSelected = *(PropertyKey*)&g_idMenuRaceSex_SelectedText;
    Element* pSelected = (Element*)pMenu->GetProperty(kSelected, 8, 0, 0).m_pPointer;
    UI_RaceSexSelectRace(pSelected, 0, 0, 0, pSelected);
    pMenu->PerformLayout(1);
}

bool UI_RotateRaceSexHead() {                   // 0x0060c900
    Element* pMenu = UI_FindMenu(g_idMenuRaceSex);
    if (pMenu) {
        PropertyKey kSlider = *(PropertyKey*)&g_idMenuRaceSex_Slider;
        Element* pSlider = (Element*)pMenu->GetProperty(kSlider, 8, 0, 0).m_pPointer;
        if (g_g007d580c) {
            PropertyKey kCurrent;
            kCurrent.m_id = g_idPartScrollBar_current;
            int iValue = pSlider->GetProperty(kCurrent, 1, 0, 0).m_iInteger;
            if (iValue < 50) iValue -= 50;
            else iValue += 50;
            g_fRaceSexRotation = iValue * -0.0628318548f;
            NiMatrix3 kRotation;
            kRotation.MakeZRotation(g_fRaceSexRotation);
            ((NodeTransform*)g_g007d580c)->m_kLocalRotation.Assign(kRotation);
            g_g007d580c->Update(0.0f, false, true);
        }
    }
    return true;
}

extern UI_ID g_idPartDragMenu_last_click;       // 0x007d7a1c
extern UI_ID g_idPartDragMenu_has_changed;      // 0x007d78fa
extern UI_ID g_idPartDragMenu_on_end_drag;      // 0x007d7946
bool __cdecl UI_DragMenuDoubleClick(Element* pElement, int iProperty, int iA, int iB, int iC);   // 0x0063d640
extern bool g_bUnknown7D207D;                   // 0x007d207d
typedef void (__cdecl* DragCallback)(Element* pSource, int iProperty, int iA, int iB, Element* pElement);

bool UI_DragMenuClick(Element* pElement, int iProperty, int iA, int iB, int iC) {   // 0x0063d220
    Element* pParent = pElement->GetTopLevelParent();
    PropertyKey kClick = *(PropertyKey*)&g_idPartDragMenu_last_click;
    DWORD dwLast = pElement->GetProperty(kClick, 1, 0, 0).m_iInteger;
    DWORD dwNow = GetTickCount();
    if (dwNow - dwLast < GetDoubleClickTime()) {
        UI_DragMenuDoubleClick(pElement, 0xFFFF8038, iA, iB, iC);
    }
    pElement->SetProperty((Property)(unsigned short)g_idPartDragMenu_last_click, (int)dwNow, 1);
    PropertyKey kChanged;
    kChanged.m_id = g_idPartDragMenu_has_changed;
    if ((unsigned short)pParent->GetProperty(kChanged, 0x10, 0, 0).m_iInteger == 0x80BD) {
        DragCallback pCallback = (DragCallback)pParent->GetProperty((unsigned short)g_idPartDragMenu_on_end_drag, 0x20, 0, 0).m_pPointer;
        if (pCallback) pCallback(pParent, (unsigned short)g_idPartDragMenu_on_end_drag, 0, 0, pParent);
    }
    g_bUnknown7D207D = false;
    return true;
}

extern UI_ID g_idMenuVideo;                     // 0x007d7718
extern UI_ID g_idMenuVideo_RenderSlider;        // 0x007d76e4

bool UI_UpdateRenderDistance(Element* pSlider) {   // 0x00638140
    if (pSlider) {
        PropertyKey kCurrent;
        kCurrent.m_id = g_idPartScrollBar_current;
        float fDistance = pSlider->GetProperty(kCurrent, 2, 0, 0).m_fFloat + 2500.0f;
        if (fDistance < 2500.0f) {
            fDistance = 2500.0f;
        } else if (fDistance > 7168.0f) {
            fDistance = 7168.0f;
        }
        Element* pMenu = UI_FindMenu(g_idMenuVideo);
        if (pMenu) {
            PropertyKey kRender = *(PropertyKey*)&g_idMenuVideo_RenderSlider;
            Element* pRender = (Element*)pMenu->GetProperty(kRender, 8, 0, 0).m_pPointer;
            if (pRender) {
                PropertyValue kValue;
                kValue.m_fFloat = fDistance - 2500.0f;
                pRender->SetProperty((Property)(unsigned short)g_idPartScrollBar_current, kValue, 2);
            }
        }
        WorldControllerRenderCamera::CameraData* pCamera = &g_pWorldController->m_kWorldCamera.m_kCameraData;
        pCamera->m_fFarPlaneDistance = fDistance;
        pCamera->UpdateFrustum();
        pCamera = &g_pWorldController->m_kShadowCamera.m_kCameraData;
        pCamera->m_fFarPlaneDistance = fDistance;
        pCamera->UpdateFrustum();
    }
    return true;
}
