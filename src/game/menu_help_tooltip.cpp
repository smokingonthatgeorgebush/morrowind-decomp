// Barter menu: hovering an item tile raises the help tooltip for it.
#include <game/ui.h>
#include <game/world_controller.h>

extern UI_ID g_idUnknown7D7C60;                 // 0x007d7c60
extern UI_ID g_idMenuBarter_Object;                 // 0x007d26a0
extern UI_ID g_idMenuContents_Object;           // 0x007d3148
extern UI_ID g_idMenuContents_extra;            // 0x007d2fc4
extern UI_ID g_idMenuBarter_extra;                 // 0x007d2794

Element* CreateTooltipMenu(UI_ID id);                // 0x00595a40
void* UI_GetCharacterImageItem();                           // 0x005cdd70

bool UI_BarterItemHover(int iA, int iB, int iC, int iD, Element* pSource) {
    Element* pTile = pSource->FindPartRootOrComponent(UI_PROPERTY_NULL);
    Element* pHelp = CreateTooltipMenu(UI_ID_HELP_MENU);
    pHelp->SetFlag57F2(1);
    pHelp->SetProperty(g_idUnknown7D7C60, (int)pTile, 8);
    PropertyKey kObject = *(PropertyKey*)&g_idMenuBarter_Object;
    void* pObject = pTile->GetProperty(kObject, 8, 0, 0).m_pPointer;
    PropertyKey kExtra = *(PropertyKey*)&g_idMenuBarter_extra;
    void* pExtra = pTile->GetProperty(kExtra, 8, 0, 0).m_pPointer;
    g_pWorldController->m_pMenuController->m_pMenuInputController->DisplayObjectTooltip(pObject, pExtra, 0);
    return true;
}

bool UI_ContentsItemHover(int iA, int iB, int iC, int iD, Element* pSource) {
    PropertyKey kObject = *(PropertyKey*)&g_idMenuContents_Object;
    void* pObject = pSource->GetProperty(kObject, 8, 0, 0).m_pPointer;
    PropertyKey kExtra = *(PropertyKey*)&g_idMenuContents_extra;
    void* pExtra = pSource->GetProperty(kExtra, 8, 0, 0).m_pPointer;
    if (!pObject) {
        pObject = UI_GetCharacterImageItem();
        if (!pObject) return false;
    }
    g_pWorldController->m_pMenuController->m_pMenuInputController->DisplayObjectTooltip(pObject, pExtra, 0);
    return true;
}
