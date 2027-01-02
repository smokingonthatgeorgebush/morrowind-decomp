// Opening the repair menu. Function names are working names.
#include <stdio.h>
#include <string.h>
#include <game/actor.h>
#include <game/armor.h>
#include <game/asset_files.h>
#include <game/creature.h>
#include <game/inventory_data.h>
#include <game/item_data.h>
#include <game/magic.h>
#include <game/mobile.h>
#include <game/object_type.h>
#include <game/string_buffer.h>
#include <game/ui.h>
#include <game/ui_element_layout.h>
#include <game/ui_parts.h>
#include <game/world_controller.h>
#include <game/data_handler.h>   // its declarations keep the compiler's load order

extern UI_ID g_idMenuRepair;                  // 0x007d596c
extern UI_ID g_idMenuRepair_ListNumber;       // 0x007d59bc
extern UI_ID g_idMenuRepair_Object;           // 0x007d5980
extern UI_ID g_idMenuRepair_ServiceList;      // 0x007d59f8
extern UI_ID g_idMenuRepair_extra;            // 0x007d5942
extern UI_ID g_idMenuRepair_fill;             // 0x007d59ac
extern UI_ID g_idMenuRepair_object_layout;    // 0x007d59ae
extern UI_ID g_idMenuRepair_quality;          // 0x007d59d4
extern UI_ID g_idMenuRepair_title;            // 0x007d59e4
extern UI_ID g_idMenuRepair_uses;             // 0x007d592c
extern UI_ID g_idPartFillbar_blue;            // 0x007d7a6c
extern UI_ID g_idPartFillbar_current;         // 0x007d7ad8
extern UI_ID g_idPartFillbar_green;           // 0x007d7ad4
extern UI_ID g_idPartFillbar_max;             // 0x007d7ad6
extern UI_ID g_idPartFillbar_red;             // 0x007d7b44
extern char g_szDefaultIconFormat[];          // 0x00775a64: "%s\\Default Icon.tga"
extern char g_szIconPathFormat[];             // 0x00775a78: "%s\\%s"
extern char g_szIconsDir[];                   // 0x00775a80: "Icons"

Element* CreateSkillsMenu(UI_ID id);          // 0x00595400: creates a menu
void UI_BuildRepairMenu(Element* pMenu);      // 0x0060d330
bool UI_RepairObjectEvent(int iA, int iB, int iC, int iD, Element* pElement);               // 0x0060ee00
bool UI_RepairClickItem(Element* pElement, int iEvent, int iA, int iB, Element* pSource);   // 0x0060e260

enum {
    GMST_sUses = 0x26,
    GMST_sQuality = 0x27,
    GMST_sCharges = 0x28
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

static inline PropertyValue PointerValue(void* pValue) {
    PropertyValue kValue;
    kValue.m_pPointer = pValue;
    return kValue;
}

static inline void SetPointer(Element* pElement, UI_ID id, void* pValue) {
    pElement->SetProperty((Property)(unsigned short)id, PointerValue(pValue), 8);
}

// The icon's path in the scratch buffer, or that of the default icon.
static inline void FormatIconPath(BaseObject* pObject) {
    bool bEmpty = false;
    pObject->GetIconPath();
    if (!strlen(pObject->GetIconPath())) bEmpty = true;
    char* pcPath = g_kThreadSafeStringBuffer.Get();
    sprintf(pcPath, g_szIconPathFormat, g_szIconsDir, pObject->GetIconPath());
    if (!ResolveAssetPath(pcPath, 0) || bEmpty) sprintf(pcPath, g_szDefaultIconFormat, g_szIconsDir);
}

static inline int GetSoulValue(Creature* pCreature) {
    return pCreature->m_kData.m_iSoul;
}

// How much of the condition or charge is left, shown in red, and the links between the row and its bar.
#define FILL_BAR(iMax, iCurrent) \
    Element* pBar = pBlock->CreateWidget(UI_PROPERTY_NULL, UI_CreatePartFillbar, false); \
    SetInteger(pBar, UI_PROPERTY_WIDTH, 200); \
    SetInteger(pBar, UI_PROPERTY_HEIGHT, 20); \
    SetFloat(pBar, (Property)(unsigned short)g_idPartFillbar_max, (float)iMax); \
    SetFloat(pBar, (Property)(unsigned short)g_idPartFillbar_current, (float)iCurrent); \
    PropertyValue kRed; \
    kRed.m_fFloat = UI_GetColorRed(UI_PROPERTY_HEALTH_COLOR); \
    pBar->SetProperty((Property)(unsigned short)g_idPartFillbar_red, kRed, 2); \
    pBar->SetProperty((Property)(unsigned short)g_idPartFillbar_green, FloatValue(UI_GetColorGreen(UI_PROPERTY_HEALTH_COLOR)), 2); \
    pBar->SetProperty((Property)(unsigned short)g_idPartFillbar_blue, FloatValue(UI_GetColorBlue(UI_PROPERTY_HEALTH_COLOR)), 2); \
    SetPointer(pImage, g_idMenuRepair_fill, pBar); \
    SetPointer(pRow, g_idMenuRepair_fill, pBar);

// The player's item stacks, starting at the first one.
static inline IteratedList* GetFirstStack() {
    IteratedList* pStacks = g_pWorldController->GetMobilePlayer()->m_pNPCInstance->GetItemStacks();
    pStacks->GetFirst();
    return pStacks;
}

void UI_ShowRepairMenu(InventoryTile* pTile) {   // 0x0060d580
    Element* pMenu = UI_FindMenu((unsigned short)g_idMenuRepair);
    UI_RequestMenuModeOn(0);
    if (!pMenu) {
        pMenu = CreateSkillsMenu((unsigned short)g_idMenuRepair);
        UI_BuildRepairMenu(pMenu);
        SetHandler(pMenu, UI_PROPERTY_SCROLL_UP, (int)UI_ScrollStepEvent);
        pMenu->SetEventHandler(UI_PROPERTY_SCROLL_DOWN, UI_ScrollStepEvent);
    }
    pMenu->TimingUpdate();
    SetPointer(pMenu, g_idMenuRepair_Object, pTile->GetItem());
    SetHandler(pMenu, UI_PROPERTY_BECOME_FRONT, (int)ReturnTrueHandler);
    pMenu->SetWidth(330);
    SetPointer(pMenu, g_idMenuRepair_extra, pTile->GetItemData());
    Element* pList = WidgetScrollPane_GetContentPane(pMenu->Get58((unsigned short)g_idMenuRepair_ServiceList));
    Element* pTitle = pMenu->Get58((unsigned short)g_idMenuRepair_title);
    pTitle->m_iBorderAllSides = 4;
    SetFloat(pTitle, UI_PROPERTY_ALIGN_X, -1.0f);
    Element* pLayout = pMenu->Get58((unsigned short)g_idMenuRepair_object_layout);
    UI_ShowInventoryFor(0, UI_PROPERTY_VISIBILITY_HIDE, 0, 0, 0);
    FormatIconPath(pTile->GetItem());
    char* pcBuffer = g_kThreadSafeStringBuffer.Get();
    pLayout->CreateImage(UI_RegisterID("repairimage"), pcBuffer, false);
    SetInteger(pLayout, UI_PROPERTY_BORDER, 4);
    SetInteger(pLayout, UI_PROPERTY_WIDTH, 32);
    SetInteger(pLayout, UI_PROPERTY_HEIGHT, 32);
    if (pTile->GetItem()->m_kObjectType.Get() == OBJECT_TYPE_REPAIR_TOOL) {
        BaseObject* pTool = pTile->GetItem();
        Element* pLine = pTitle->CreateBlock(UI_PROPERTY_NULL, false);
        SetInteger(pLine, UI_PROPERTY_BORDER, 4);
        pLine->SetAutoWidth(true);
        pLine->SetAutoHeight(true);
        sprintf(pcBuffer, "%s %d  ", SETTING_TEXT(GMST_sUses), pTile->GetItemData()->m_iCondition);
        pLine->CreateLabel((unsigned short)g_idMenuRepair_uses, pcBuffer, false, false);
        pLine = pTitle->CreateBlock(UI_PROPERTY_NULL, false);
        SetInteger(pLine, UI_PROPERTY_BORDER, 4);
        pLine->SetAutoWidth(true);
        pLine->SetAutoHeight(true);
        sprintf(pcBuffer, "%s %0.2f  ", SETTING_TEXT(GMST_sQuality), pTool->GetQuality());
        pLine->CreateLabel((unsigned short)g_idMenuRepair_quality, pcBuffer, false, false);
        IteratedList* pStacks = GetFirstStack();
        for (unsigned int i = 0; i < pStacks->m_uiCount; i++) {
            ItemStack* pStack = (ItemStack*)pStacks->m_pCursor->m_pData;
            int iMax = pStack->m_pObject->GetDurability();
            if ((pStack->m_pObject->m_kObjectType.Get() == OBJECT_TYPE_WEAPON || pStack->m_pObject->m_kObjectType.Get() == OBJECT_TYPE_ARMOR)
                && pStack->m_pVariables) {
                for (unsigned int j = 0; j < pStack->m_pVariables->m_uiSize; j++) {
                    int iCondition = pStack->m_pVariables->m_pData[j]->m_iCondition;
                    if (iCondition < iMax) {
                        FormatIconPath(pStack->m_pObject);
                        Element* pRow = pList->CreateBlock(UI_PROPERTY_NULL, false);
                        pRow->m_fWidthProportional = 1.0f;
                        pRow->SetAutoHeight(true);
                        SetFloat(pRow, UI_PROPERTY_ALIGN_X, -1.0f);
                        pRow->m_iBorderAllSides = 4;
                        pRow->m_iBorderBottom = 10;
                        SetFlag(pRow, UI_PROPERTY_FLOW, UI_PROPERTY_TOP_TO_BOTTOM);
                        pRow->CreateLabel(UI_PROPERTY_NULL, pStack->m_pObject->GetName(), false, false);
                        Element* pBlock = pRow->CreateBlock(UI_PROPERTY_NULL, false);
                        pBlock->m_fWidthProportional = 1.0f;
                        pBlock->SetAutoHeight(true);
                        SetFloat(pBlock, UI_PROPERTY_ALIGN_X, -1.0f);
                        Element* pImage = pBlock->CreateImage(UI_PROPERTY_NULL, pcBuffer, false);
                        SetInteger(pImage, UI_PROPERTY_BORDER, 0);
                        SetInteger(pImage, UI_PROPERTY_BORDER_RIGHT, 20);
                        SetInteger(pImage, UI_PROPERTY_WIDTH, 32);
                        SetInteger(pImage, UI_PROPERTY_HEIGHT, 32);
                        SetHandler(pImage, UI_PROPERTY_HELP, (int)UI_RepairObjectEvent);
                        SetHandler(pImage, UI_PROPERTY_CLICK, (int)UI_RepairClickItem);
                        SetPointer(pImage, g_idMenuRepair_extra, pStack->m_pVariables->m_pData[j]);
                        SetPointer(pImage, g_idMenuRepair_Object, pStack);
                        pImage->SetProperty((Property)(unsigned short)g_idMenuRepair_ListNumber, j, 1);
                        SetPointer(pImage, g_idMenuRepair_title, pRow);
                        FILL_BAR(iMax, iCondition)
                    }
                }
            }
            pStacks->GetNext();
        }
    } else {
        sprintf(pcBuffer, "%s %d  ", SETTING_TEXT(GMST_sCharges), GetSoulValue((Creature*)pTile->GetItemData()->m_iSoul));
        pTitle->CreateLabel((unsigned short)g_idMenuRepair_uses, pcBuffer, false, false);
        IteratedList* pStacks = GetFirstStack();
        for (unsigned int i = 0; i < pStacks->m_uiCount; i++) {
            ItemStack* pStack = (ItemStack*)pStacks->m_pCursor->m_pData;
            if (pStack->m_pObject->GetEnchantment() && pStack->m_pVariables) {
                int iMax = pStack->m_pObject->GetEnchantment()->m_usMaxCharge;
                for (unsigned int j = 0; j < pStack->m_pVariables->m_uiSize; j++) {
                    int iCharge = (int)pStack->m_pVariables->m_pData[j]->m_fCharge;
                    if (iCharge < iMax) {
                        FormatIconPath(pStack->m_pObject);
                        Element* pRow = pList->CreateBlock(UI_PROPERTY_NULL, false);
                        pRow->m_fWidthProportional = 1.0f;
                        pRow->SetAutoHeight(true);
                        pRow->m_iBorderAllSides = 4;
                        pRow->m_iBorderBottom = 10;
                        SetFlag(pRow, UI_PROPERTY_FLOW, UI_PROPERTY_TOP_TO_BOTTOM);
                        pRow->CreateLabel(UI_PROPERTY_NULL, pStack->m_pObject->GetName(), false, false);
                        Element* pBlock = pRow->CreateBlock(UI_PROPERTY_NULL, false);
                        pBlock->m_fWidthProportional = 1.0f;
                        pBlock->SetAutoHeight(true);
                        SetFloat(pBlock, UI_PROPERTY_ALIGN_X, -1.0f);
                        Element* pImage = pBlock->CreateImage(UI_PROPERTY_NULL, pcBuffer, false);
                        SetInteger(pImage, UI_PROPERTY_BORDER, 0);
                        SetInteger(pImage, UI_PROPERTY_WIDTH, 32);
                        SetInteger(pImage, UI_PROPERTY_HEIGHT, 32);
                        SetHandler(pImage, UI_PROPERTY_HELP, (int)UI_RepairObjectEvent);
                        SetHandler(pImage, UI_PROPERTY_CLICK, (int)UI_RepairClickItem);
                        SetPointer(pImage, g_idMenuRepair_Object, pStack);
                        SetPointer(pImage, g_idMenuRepair_extra, pStack->m_pVariables->m_pData[j]);
                        pImage->SetProperty((Property)(unsigned short)g_idMenuRepair_ListNumber, j, 1);
                        SetPointer(pImage, g_idMenuRepair_title, pRow);
                        FILL_BAR(iMax, iCharge)
                    }
                }
            }
            pStacks->GetNext();
        }
    }
    pMenu->PerformLayout(1);
}
