// Refreshing the rest and wait menu. Function names are working names.
#include <game/mobile.h>
#include <game/ui.h>
#include <game/world_controller.h>

extern UI_ID g_idMenuRestWait;                      // 0x007d5b90
extern UI_ID g_idMenuRestWait_boolrest;             // 0x007d5b98
extern UI_ID g_idMenuRestWait_untilhealed_button;   // 0x007d5a5e
extern UI_ID g_idMenuRestWait_rest_button;          // 0x007d5a54
extern UI_ID g_idMenuRestWait_wait_button;          // 0x007d5b20
extern UI_ID g_idMenuRestWait_label_text;           // 0x007d5a9c

int __cdecl UI_HoursUntilHealed();                  // 0x0060f900: working name

// NOT MATCHING YET (0x00610290): the original keeps one stack local where ours keeps two,
// and allocates the four element pointers differently. Tried named, reused and inline keys.
void __cdecl UI_RefreshRestMenu(bool bRest) {   // 0x00610290
    Element* pMenu = UI_FindMenu(g_idMenuRestWait);
    pMenu->TimingUpdate();
    if (bRest) {
        PropertyValue kOne;
        kOne.m_iInteger = 1;
        pMenu->SetProperty((Property)(unsigned short)g_idMenuRestWait_boolrest, kOne, 1);
    }
    PropertyKey kKey;
    kKey.m_id = g_idMenuRestWait_untilhealed_button;
    Element* pHealed = (Element*)pMenu->GetProperty(kKey, 8, 0, 0).m_pPointer;
    kKey = *(PropertyKey*)&g_idMenuRestWait_rest_button;
    Element* pRest = (Element*)pMenu->GetProperty(kKey, 8, 0, 0).m_pPointer;
    kKey = *(PropertyKey*)&g_idMenuRestWait_wait_button;
    Element* pWait = (Element*)pMenu->GetProperty(kKey, 8, 0, 0).m_pPointer;
    kKey = *(PropertyKey*)&g_idMenuRestWait_label_text;
    Element* pLabel = (Element*)pMenu->GetProperty(kKey, 8, 0, 0).m_pPointer;
    pHealed->SetProperty(UI_PROPERTY_Y_VISIBLE, bRest && UI_HoursUntilHealed() >= 1 ? (int)UI_PROPERTY_TRUE : (int)UI_PROPERTY_FALSE, 0x10);
    pRest->SetProperty(UI_PROPERTY_Y_VISIBLE, bRest ? (int)UI_PROPERTY_TRUE : (int)UI_PROPERTY_FALSE, 0x10);
    pWait->SetProperty(UI_PROPERTY_Y_VISIBLE, bRest ? (int)UI_PROPERTY_FALSE : (int)UI_PROPERTY_TRUE, 0x10);
    pLabel->SetText((const char*)g_pWorldController->GetGameSettingValue(bRest ? 0x2E9 : 0x39));
    if (g_pWorldController->GetMobilePlayer()->m_uiActorFlags >> 10 & 1) {
        pLabel->SetText((const char*)g_pWorldController->GetGameSettingValue(GMST_sWerewolfRestMessage));
    }
    pMenu->PerformLayout(1);
    pMenu->TimingUpdate();
    pMenu->PerformLayout(1);
}
