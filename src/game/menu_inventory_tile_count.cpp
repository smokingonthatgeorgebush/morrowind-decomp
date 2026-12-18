// Taking items off an inventory tile and redrawing its count. Function names
// are working names.
#include <game/actor.h>
#include <game/inventory_data.h>
#include <game/mobile.h>
#include <game/object.h>
#include <game/ui.h>
#include <game/world_controller.h>

extern "C" __declspec(dllimport) int sprintf(char* pcBuffer, const char* pcFormat, ...);
extern UI_ID g_idMenuInventory;                     // 0x007d3988
extern UI_ID g_idMenuInventory_count;               // 0x007d3966
char* __cdecl UI_GetTextBuffer();                   // 0x004d51b0: working name
bool __cdecl MenuInventory_OnUpdate(Element* pElement, int iA, int iB, int iC, Element* pSource);   // 0x005cadd0

// NOT MATCHING YET (0x005d0fc0): 475 bytes against 462; the original keeps the
// tile in esi and reuses the count argument's slot, ours takes a stack slot.
// Tried a helper for the weapon title and reordering the empty test.
void SetInventoryTileCount(InventoryTile* pTile, int iCount) {   // 0x005d0fc0
    Element* pElement = pTile->m_pElement;
    Element* pTop = pElement->GetTopLevelParent();
    if (pTile && iCount && pTop) {
        bool bEmpty = false;
        if (pTile->m_iCount == iCount) bEmpty = true;
        else pTile->m_iCount -= iCount;
        bool bBusy = pTop->m_iUpdateReqTimestamp != 0;
        pTop->TimingUpdate();
        if (bEmpty) {
            if (pElement) delete pElement;
            g_pWorldController->m_pInventoryData->RemoveTile(pTile, false);
        } else {
            Element* pCount = pElement->FindChild(g_idMenuInventory_count);
            if (pCount) {
                char* pcBuffer = UI_GetTextBuffer();
                if (pTile->m_iCount > 9999) {
                    sprintf(pcBuffer, "%d%s", pTile->m_iCount / 1000, "k");
                    pCount->SetText(pcBuffer);
                } else if (pTile->m_iCount > 1) {
                    sprintf(pcBuffer, "%d", pTile->m_iCount);
                    pCount->SetText(pcBuffer);
                } else {
                    delete pCount;
                }
            }
        }
        if (!bBusy) pTop->PerformLayout(1);
        g_bMenuInventoryUpdateRequested = true;
        MenuInventory_OnUpdate(UI_FindMenu(g_idMenuInventory), 0xFFFF8044, 0, 0, UI_FindMenu(g_idMenuInventory));
        UI_UpdateEncumbrance();
        const char* pcTitle;
        MobilePlayer* pPlayer = g_pWorldController->GetMobilePlayer();
        if (pPlayer->m_pReadiedWeapon) pcTitle = pPlayer->m_pReadiedWeapon->m_pObject->GetName();
        else pcTitle = (const char*)g_pWorldController->GetGameSettingValue(0x39A);
        Element* pMenu = UI_FindMenu(g_idMenuInventory);
        if (pMenu) {
            pMenu->TimingUpdate();
            pMenu->SetText(pcTitle);
            pMenu->PerformLayout(1);
        }
        UI_UpdateEncumbrance();
        g_bMenuInventoryUpdateRequested = true;
    }
}
