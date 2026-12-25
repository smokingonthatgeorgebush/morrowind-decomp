// Scaling the book menu's model to the view. The function name is a working
// name.
#include <ni/NiAVObject.h>
#include <ni/NiPoint3.h>
#include <game/ui.h>
#include <game/world_controller.h>

extern UI_ID g_idMenuBook;                      // 0x007d2a18

// The part of NiAVObject that this file moves; include/ni does not declare it yet.
struct NodePlacement {
    char m_pad00[0x30];
    NiPoint3 m_kTranslate;
};

void UI_ScaleBookMenu(int iMenu) {              // 0x005ac520
    // 0x80B4 stands for the book menu itself.
    if ((unsigned short)iMenu == 0x80B4) iMenu = (unsigned short)g_idMenuBook;
    Element* pMenu = UI_FindMenu((UI_ID)iMenu);
    if (pMenu) {
        NiAVObject* pNode = pMenu->m_pSceneNode;
        NodePlacement* pPlacement = (NodePlacement*)pNode;
        NiPoint3 kPosition;
        kPosition.x = pPlacement->m_kTranslate.x;
        kPosition.y = pPlacement->m_kTranslate.y;
        kPosition.z = pPlacement->m_kTranslate.z;
        float fScale = 640.0f / (g_pWorldController->m_iViewWidth * 0.9f);
        PropertyValue kScale;
        kScale.m_fFloat = fScale;
        pMenu->SetProperty(UI_PROPERTY_CURSOR_SCALE, kScale, 2);
        kPosition.y = (fScale - 1.0f) * g_pWorldController->m_fProjectionDistance;
        pPlacement->m_kTranslate = kPosition;
        pNode->Update(0.0f, false, true);
    }
}
