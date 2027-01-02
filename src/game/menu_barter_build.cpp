// Building the barter menu. Function names are working names.
#include <stdio.h>
#include <game/actor.h>
#include <game/global_variable.h>
#include <game/inventory_data.h>
#include <game/mobile.h>
#include <game/string_buffer.h>
#include <game/ui.h>
#include <game/ui_element_layout.h>
#include <game/ui_id.h>
#include <game/ui_parts.h>
#include <game/world_controller.h>

extern UI_ID g_idMenuBarter_Goldbutton;       // 0x007d26a8
extern UI_ID g_idMenuBarter_MagicFilter;      // 0x007d26ac
extern UI_ID g_idMenuBarter_bucket;           // 0x007d26b6
extern UI_ID g_idMenuBarter_WeaponFilter;     // 0x007d26c0
extern UI_ID g_idMenuBarter_arrowup;          // 0x007d26c2
extern UI_ID g_idMenuBarter_arrowdown;        // 0x007d26e0
extern UI_ID g_idMenuBarter_scrollpane;       // 0x007d26e2
extern UI_ID g_idMenuBarter_Price;            // 0x007d2724
extern UI_ID g_idMenuBarter_FilterOnOff;      // 0x007d274c
extern UI_ID g_idMenuBarter_Offerbutton;      // 0x007d2774
extern UI_ID g_idMenuBarter_Wornfilter;       // 0x007d2780
extern UI_ID g_idMenuBarter_BarterGold;       // 0x007d27c8
extern UI_ID g_idMenuBarter_MiscFilter;       // 0x007d2850
extern UI_ID g_idMenuBarter_ApparelFilter;    // 0x007d2852
extern UI_ID g_idMenuBarter_Cancelbutton;     // 0x007d2858
extern UI_ID g_idMenuBarter_yourgold;         // 0x007d2864
extern char g_szZeroText[];                   // 0x0078637c: "0"

Element* CreateSkillsMenu(UI_ID id);          // 0x00595400: creates a menu
bool UI_BarterOnUpdate(Element* pElement, int iEvent, int iA, int iB, Element* pSource);       // 0x005a3e80
bool UI_BarterEventFilter(Element* pElement, int iEvent, int iA, int iB, Element* pSource);    // 0x005a7640
bool UI_BarterFilterClick(Element* pElement, int iEvent, int iA, int iB, Element* pSource);    // 0x005a51d0
bool UI_BarterClickTile(Element* pElement, int iEvent, int iA, int iB, Element* pSource);      // 0x005a4180
bool UI_BarterPressedA(int iA, int iB, int iC, int iD, int iE);                                // 0x005a7ab0
bool UI_BarterPressedB(int iA, int iB, int iC, int iD, int iE);                                // 0x005a7b10
bool UI_BarterPriceDownHeld(int iA, int iB, int iC, int iD, int iE);                           // 0x005a7b70
bool UI_BarterPriceUpHeld(int iA, int iB, int iC, int iD, int iE);                             // 0x005a7c40
bool UI_ShowBarterGold();                     // 0x005a3b00
bool UI_AcceptBarter();                       // 0x005a6e80
bool UI_MakeBarterOffer();                    // 0x005a6f90
void UI_SetButtonState1(Element* pButton);    // 0x00639e20
void UI_WidgetButton_UpdateStateColor(Element* pButton, int iState, int iA, int iB, Element* pSource);   // 0x00639e60
extern "C" void FUN_00648c10(Element* pElement);   // 0x00648c10

enum {
    GMST_sWeaponTab = 0x1F,
    GMST_sApparelTab = 0x20,
    GMST_sMagicTab = 0x21,
    GMST_sMiscTab = 0x22,
    GMST_sAllTab = 0x24,
    GMST_sBarterDialog8 = 0x272,
    GMST_sYourGold = 0x314,
    GMST_sSellerGold = 0x315,
    GMST_sMaxSale = 0x316,
    GMST_sTotalCost = 0x317,
    GMST_fBarterGoldResetDelay = 0x437
};

#define SETTING_TEXT(iSetting) ((const char*)g_pWorldController->GetGameSettingValue(iSetting))

static inline PropertyValue FloatValue(float fValue) {
    PropertyValue kValue;
    kValue.m_fFloat = fValue;
    return kValue;
}

static inline void SetFloat(Element* pElement, Property eProperty, float fValue) {
    pElement->SetProperty(eProperty, FloatValue(fValue), 2);
}

static inline void SetInteger(Element* pElement, Property eProperty, int iValue) {
    pElement->SetProperty(eProperty, IntegerValue(iValue), 1);
}

static inline void SetFlag(Element* pElement, Property eProperty, Property eValue) {
    pElement->SetProperty(eProperty, IntegerValue(eValue), 0x10);
}

static inline void SetHandler(Element* pElement, Property eProperty, int iHandler) {
    pElement->SetProperty(eProperty, iHandler, 0x20);
}

static inline float GetHoursPassed() {
    float fDays = g_pWorldController->m_pGvarDaysPassed->m_fValue;
    float fHour = g_pWorldController->m_pGvarGameHour->m_fValue;
    return fDays * 24.0f + fHour;
}

// The merchant gets its gold back some hours after the last reset.
static inline int GetBarterGold(MobileActor* pActor) { return pActor->m_iBarterGold; }
static inline float GetLastBarterHour(MobileActor* pActor) { return pActor->m_kActionData.m_usLastBarterHoursPassed; }
static inline void SetLastBarterHour(MobileActor* pActor, float fHour) { pActor->m_kActionData.m_usLastBarterHoursPassed = (unsigned short)fHour; }

#define FILTER_BUTTON(id, iSetting) \
    pButton = pFilters->CreateWidget((unsigned short)id, UI_CreatePartButton, false); \
    pButton->SetText(SETTING_TEXT(iSetting)); \
    SetInteger(pButton, (Property)(unsigned short)g_idMenuBarter_FilterOnOff, 0); \
    UI_SetButtonState1(pButton); \
    UI_WidgetButton_UpdateStateColor(pButton, 0, 0, 0, pButton); \
    SetInteger(pButton, UI_PROPERTY_BORDER, 0); \
    SetFloat(pButton, UI_PROPERTY_ALIGN_X, 0.5f); \
    SetHandler(pButton, UI_PROPERTY_CLICK, (int)UI_BarterFilterClick); \
    pButton->m_iBorderAllSides = 0; \
    pButton->m_iBorderLeft = 2;

void UI_BuildBarterMenu(Element* pExisting) {   // 0x005a2f00
    Element* pMenu = pExisting;
    if (GetBarterGold(GetBarterActor()) != GetBarterActor()->GetActorBase()->GetBaseBarterGold()) {
        int iNow = (int)GetHoursPassed();
        int iReset = (int)(GetLastBarterHour(GetBarterActor()) + g_pWorldController->GetFloatGameSetting(GMST_fBarterGoldResetDelay));
        if (iNow >= iReset) {
            GetBarterActor()->ResetBarterGold();
            SetLastBarterHour(GetBarterActor(), GetHoursPassed());
        }
    } else if (GetLastBarterHour(GetBarterActor()) == 0.0f) {
        SetLastBarterHour(GetBarterActor(), GetHoursPassed());
    }

    Element* pInventory = UI_FindMenu((unsigned short)g_idMenuInventory);
    pInventory->TimingUpdate();
    if (!pMenu) pMenu = CreateSkillsMenu((unsigned short)g_idMenuBarter);
    Element* pParent = pMenu->m_pParent;
    pMenu->ReleaseContents(1);
    pMenu->Reinitialize();
    pMenu->ReattachToParent(pParent);
    pMenu->TimingUpdate();
    pMenu->CreateWidget((unsigned short)g_idMenuBarter, UI_CreatePartDragMenu, true);
    SetInteger(pMenu, UI_PROPERTY_X_LOC, 0);
    SetInteger(pMenu, UI_PROPERTY_Y_LOC, 0);
    SetInteger(pMenu, UI_PROPERTY_WIDTH, 350);
    SetInteger(pMenu, UI_PROPERTY_HEIGHT, 270);
    if (pMenu->m_iMinWidth != 350) pMenu->m_bFlagSizeChanged = true;
    pMenu->m_iMinWidth = 350;
    SetFloat(pMenu, UI_PROPERTY_MAX_WIDTH, g_pWorldController->m_iViewWidth * 0.85f);
    SetInteger(pMenu, UI_PROPERTY_MIN_HEIGHT, 220);
    SetFloat(pMenu, UI_PROPERTY_MAX_HEIGHT, g_pWorldController->m_iViewHeight * 0.85f);
    SetHandler(pMenu, UI_PROPERTY_UPDATE, (int)UI_BarterOnUpdate);
    SetFlag(pMenu, UI_PROPERTY_FLOW, UI_PROPERTY_TOP_TO_BOTTOM);
    SetHandler(pMenu, UI_PROPERTY_UNFOCUS, (int)UI_BarterEventFilter);
    SetFlag(pMenu, UI_PROPERTY_SAVABLE_MENU, UI_PROPERTY_TRUE);

    Element* pMain = UI_GetDragMenuMain(pMenu);
    Element* pFilters = pMain->CreateBlock(UI_PROPERTY_NULL, false);
    pFilters->m_fWidthProportional = 1.0f;
    pFilters->SetAutoHeight(true);
    pFilters->m_iBorderAllSides = 4;
    Element* pButton;
    FILTER_BUTTON(g_idMenuBarter_Wornfilter, GMST_sAllTab)
    FILTER_BUTTON(g_idMenuBarter_WeaponFilter, GMST_sWeaponTab)
    FILTER_BUTTON(g_idMenuBarter_ApparelFilter, GMST_sApparelTab)
    FILTER_BUTTON(g_idMenuBarter_MagicFilter, GMST_sMagicTab)
    FILTER_BUTTON(g_idMenuBarter_MiscFilter, GMST_sMiscTab)

    Element* pScrollPane = pMain->CreateWidget((unsigned short)g_idMenuBarter_scrollpane, FUN_00648c10, false);
    pScrollPane->SetAutoWidth(false);
    pScrollPane->SetAutoHeight(false);
    SetInteger(pScrollPane, UI_PROPERTY_HEIGHT, 100);
    SetInteger(pScrollPane, UI_PROPERTY_WIDTH, 200);
    pScrollPane->m_iBorderAllSides = 4;
    Element* pFrame = UI_GetScrollPaneFrame(pScrollPane);
    SetInteger(pFrame, UI_PROPERTY_MIN_HEIGHT, 44);
    SetInteger(pFrame, UI_PROPERTY_MIN_WIDTH, 44);
    SetHandler(pFrame, UI_PROPERTY_CLICK, (int)UI_BarterClickTile);

    Element* pOffer = pMain->CreateBlock(UI_PROPERTY_NULL, false);
    pOffer->m_fWidthProportional = 1.0f;
    pOffer->SetAutoHeight(true);
    SetFloat(pOffer, UI_PROPERTY_ALIGN_X, -1.0f);
    SetFloat(pOffer, UI_PROPERTY_ALIGN_Y, 0.5f);
    pOffer->m_iBorderAllSides = 4;
    char* pcBuffer = g_kThreadSafeStringBuffer.Get();

    Element* pBlock = pOffer->CreateBlock(UI_PROPERTY_NULL, false);
    pBlock->SetAutoWidth(true);
    pBlock->SetAutoHeight(true);
    SetFloat(pBlock, UI_PROPERTY_ALIGN_X, -1.0f);
    SetFloat(pBlock, UI_PROPERTY_ALIGN_Y, 0.5f);
    pBlock->m_iBorderTop = 5;
    SetFlag(pBlock, UI_PROPERTY_FLOW, UI_PROPERTY_TOP_TO_BOTTOM);
    Element* pUp = pBlock->CreateWidget((unsigned short)g_idMenuBarter_arrowup, UI_CreatePartButton, false);
    pUp->RemoveProperty(UI_PROPERTY_CLICK);
    pUp->SetText("+");
    pUp->m_iBorderAllSides = 1;
    SetFloat(pUp, UI_PROPERTY_ALIGN_X, 0.5f);
    pUp->SetWidth(30);
    SetHandler(pUp, UI_PROPERTY_PRESSED, (int)UI_BarterPressedA);
    SetHandler(pUp, UI_PROPERTY_STILL_PRESSED, (int)UI_BarterPriceDownHeld);
    pUp->SetAutoWidth(false);
    Element* pDown = pBlock->CreateWidget((unsigned short)g_idMenuBarter_arrowdown, UI_CreatePartButton, false);
    pDown->RemoveProperty(UI_PROPERTY_CLICK);
    pDown->SetText("-");
    SetFloat(pDown, UI_PROPERTY_ALIGN_X, 0.5f);
    pDown->SetWidth(30);
    SetHandler(pDown, UI_PROPERTY_PRESSED, (int)UI_BarterPressedB);
    SetHandler(pDown, UI_PROPERTY_STILL_PRESSED, (int)UI_BarterPriceUpHeld);
    pDown->SetAutoWidth(false);
    pDown->m_iBorderAllSides = 1;

    pBlock = pOffer->CreateBlock((unsigned short)g_idMenuBarter_Price, false);
    pBlock->SetAutoWidth(true);
    pBlock->SetAutoHeight(true);
    SetFlag(pBlock, UI_PROPERTY_FLOW, UI_PROPERTY_TOP_TO_BOTTOM);
    SetFloat(pBlock, UI_PROPERTY_ALIGN_X, 0.5f);
    sprintf(pcBuffer, "%s", SETTING_TEXT(GMST_sTotalCost));
    pBlock->CreateLabel(UI_PROPERTY_NULL, pcBuffer, false, false);
    pBlock->CreateLabel(UI_PROPERTY_NULL, g_szZeroText, false, false);

    pBlock = pOffer->CreateBlock(UI_PROPERTY_NULL, false);
    pBlock->SetAutoWidth(true);
    pBlock->SetAutoHeight(true);
    SetFlag(pBlock, UI_PROPERTY_FLOW, UI_PROPERTY_TOP_TO_BOTTOM);
    sprintf(pcBuffer, "%s %d", SETTING_TEXT(GMST_sYourGold), g_pWorldController->GetMobilePlayer()->GetGoldHeld());
    pBlock->CreateLabel((unsigned short)g_idMenuBarter_yourgold, pcBuffer, false, false);
    sprintf(pcBuffer, "%s %d", SETTING_TEXT(GMST_sSellerGold), GetBarterGold(GetBarterActor()));
    pBlock->CreateLabel((unsigned short)g_idMenuBarter_BarterGold, pcBuffer, false, false);

    Element* pRow = pMain->CreateBlock(UI_PROPERTY_NULL, false);
    pRow->m_fWidthProportional = 1.0f;
    pRow->SetAutoHeight(true);
    SetFloat(pRow, UI_PROPERTY_ALIGN_X, 1.0f);
    SetFloat(pRow, UI_PROPERTY_ALIGN_Y, 1.0f);
    SetFlag(pRow, UI_PROPERTY_FLOW, UI_PROPERTY_LEFT_TO_RIGHT);
    pButton = pRow->CreateWidget((unsigned short)g_idMenuBarter_Goldbutton, UI_CreatePartButton, false);
    SetHandler(pButton, UI_PROPERTY_CLICK, (int)UI_ShowBarterGold);
    pButton->SetText(SETTING_TEXT(GMST_sMaxSale));
    SetFloat(pButton, UI_PROPERTY_ALIGN_X, 0.5f);
    pButton->m_iBorderAllSides = 4;
    Element* pButtons = pRow->CreateBlock(UI_PROPERTY_NULL, false);
    pButtons->m_fWidthProportional = 1.0f;
    pButtons->SetAutoHeight(true);
    SetFloat(pButtons, UI_PROPERTY_ALIGN_X, 1.0f);
    SetFloat(pButtons, UI_PROPERTY_ALIGN_Y, 1.0f);
    pButton = pButtons->CreateWidget((unsigned short)g_idMenuBarter_Offerbutton, UI_CreatePartButton, false);
    pButton->SetText(SETTING_TEXT(GMST_sBarterDialog8));
    SetHandler(pButton, UI_PROPERTY_CLICK, (int)UI_MakeBarterOffer);
    pButton->m_iBorderAllSides = 4;
    pButton = pButtons->CreateWidget((unsigned short)g_idMenuBarter_Cancelbutton, UI_CreatePartButton, false);
    pButton->SetText(SETTING_TEXT(GMST_sCancel));
    SetHandler(pButton, UI_PROPERTY_CLICK, (int)UI_AcceptBarter);
    pButton->m_iBorderAllSides = 4;
    pInventory->PerformLayout(true);
    Element* pBucket = pMain->CreateBlock((unsigned short)g_idMenuBarter_bucket, false);
    pBucket->SetFlag57F2(0);
}
