// Scaling the book menu's model to the view. The function name is a working
// name.
#include <ni/NiAVObject.h>
#include <ni/NiPoint3.h>
#include <game/node_transform.h>
#include <game/ui.h>
#include <game/world_controller.h>

extern UI_ID g_idMenuBook;                      // 0x007d2a18

void UI_ScaleBookMenu(int iMenu) {              // 0x005ac520
    // 0x80B4 stands for the book menu itself.
    if ((unsigned short)iMenu == 0x80B4) iMenu = (unsigned short)g_idMenuBook;
    Element* pMenu = UI_FindMenu((UI_ID)iMenu);
    if (pMenu) {
        NiAVObject* pNode = pMenu->m_pSceneNode;
        NodeTransform* pTransform = (NodeTransform*)pNode;
        NiPoint3 kPosition;
        kPosition.x = pTransform->m_kLocalPosition.x;
        kPosition.y = pTransform->m_kLocalPosition.y;
        kPosition.z = pTransform->m_kLocalPosition.z;
        float fScale = 640.0f / (g_pWorldController->m_iViewWidth * 0.9f);
        PropertyValue kScale;
        kScale.m_fFloat = fScale;
        pMenu->SetProperty(UI_PROPERTY_CURSOR_SCALE, kScale, 2);
        kPosition.y = (fScale - 1.0f) * g_pWorldController->m_fProjectionDistance;
        pTransform->m_kLocalPosition = kPosition;
        pNode->Update(0.0f, false, true);
    }
}
