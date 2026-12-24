// The inventory menu: its title, and equipping or using the item of a tile.
// Function names are MWSE's.
//
// The two functions belong in one file, in this order. VC6 carries some state
// over from the function it compiled before, and without one the exits of
// UI_EquipInventoryTileToPlayer come out differently.
#include <string>
#include <game/actor.h>
#include <game/alchemy.h>
#include <game/animation_data.h>
#include <game/armor.h>
#include <game/audio_controller.h>
#include <game/book.h>
#include <game/clothing.h>
#include <game/data_handler.h>
#include <game/inventory_data.h>
#include <game/item_data.h>
#include <game/magic.h>
#include <game/magic_instance.h>
#include <game/mobile.h>
#include <game/npc.h>
#include <game/race.h>
#include <game/reference.h>
#include <game/script.h>
#include <game/ui.h>
#include <game/util.h>
#include <game/weapon.h>
#include <game/world_controller.h>
#include <ni/NiNode.h>

void UI_UpdateInventoryWindowTitle() {
    g_bMenuInventoryUpdateRequested = true;
    MenuInventory_OnUpdate(UI_FindMenu(g_idMenuInventory), UI_EVENT_UPDATE, 0, 0, UI_FindMenu(g_idMenuInventory));
    UI_UpdateEncumbrance();
    const char* pcTitle;
    MobilePlayer* pPlayer = g_pWorldController->GetMobilePlayer();
    if (pPlayer->m_pReadiedWeapon) pcTitle = pPlayer->m_pReadiedWeapon->m_pObject->GetName();
    else pcTitle = (const char*)g_pWorldController->GetGameSettingValue(GMST_sSkillHandtohand);
    Element* pMenu = UI_FindMenu(g_idMenuInventory);
    if (pMenu) {
        pMenu->TimingUpdate();
        pMenu->SetText(pcTitle);
        pMenu->PerformLayout(1);
    }
}

extern UI_ID g_idMenuRepair;                    // 0x007d596c
extern bool g_bUpdateInventoryImage;            // 0x007b6d04: cleared while an item is being equipped, so that
                                                // UpdateInventoryCharacterImage(0) does nothing. Working name.
extern bool g_bDeletingPendingEffect;           // 0x007d5764: set by DeletePendingEffect; keeps equipping silent
extern InventoryTile* g_pEnchantTile;           // 0x007d3b68
extern unsigned char g_aucWeaponTypeAnimationGroups[];   // 0x007a8c44: by WeaponType

bool __cdecl UI_InventoryOnUpdateDrag(Element* pElement, int iA, int iB, int iC, Element* pSource);   // 0x005cb530
void UI_InventoryAddTile(int iUnknown, InventoryTile* pTile);   // 0x005cbcc0 (MWSE)
void UI_UpdateInventoryTiles();                 // 0x005cc910 (MWSE)
void UpdateInventoryCharacterImage(int iForce); // 0x005cd2a0
void UI_UpdateArmorRating();                    // 0x005cdc30
void UI_ReadyFirstAmmo();                       // 0x005d13b0
void UI_EatIngredient(BaseObject* pItem, ItemData* pItemData, int iCount);   // 0x005d1b40: working name
void UI_SetMultiFillBar(int iCurrent, int iMax, float fRed, float fGreen, float fBlue);   // 0x005f5410
void FUN_00595350(Element* pElement);           // 0x00595350
void UI_ShowRepairMenu(InventoryTile* pTile);   // 0x0060d580: with a repair tool's tile; working name
bool UI_OpenRepairOrEnchant();                  // 0x005d07d0

// Animation groups of the weapon types that leave the shield alone.
enum {
    ANIM_GROUP_THROW_WEAPON = 0x8C,
    ANIM_GROUP_WEAPON_ONE_HAND = 0x8D
};

// Body parts of armor and clothing (WearablePart::m_cPart).
enum {
    BODY_PART_HEAD = 0,
    BODY_PART_RIGHT_FOOT = 15,
    BODY_PART_LEFT_FOOT = 16
};

const int ARMOR_SLOT_SHIELD = 8;

// ItemData::m_iSoul when it is not a soul but an unset charge (-1.0f).
const int CHARGE_UNSET = 0xBF800000;

// A handler the menu input controller calls for a menu. The third member is
// never set here, as in the original.
struct DeferredCall {
    Element* m_pElement;
    void (*m_pfnHandler)();
    int m_iUnused;
};
struct CallSink {
    void Remove(DeferredCall kCall);            // 0x0058e7d0
};
void DeferredHandler();                         // 0x005d2400

struct ElementStringSink {
    void SetTextValue(std::string strText);     // 0x00580d20
};

// Element::SetText (0x0058ad30), which VC6 inlines here.
static inline void SetElementText(Element* pElement, const char* pcText) {
    ((ElementStringSink*)pElement)->SetTextValue(pcText);
}

#define GetMessageText(iGameSetting) ((const char*)g_pWorldController->GetGameSettingValue(iGameSetting))

// Accessors of the player. The first four copy the pointer to a local, and that
// matters: with these, UI_EquipInventoryTileToPlayer has more locals than VC6
// keeps track of, which changes the order of its instructions.
static inline Reference* GetReference(MobileActor* pMobile) { Reference* pReference = pMobile->m_pReference; return pReference; }
static inline Reference* GetFirstPersonReference(MobilePlayer* pPlayer) { Reference* pReference = pPlayer->m_pFirstPersonReference; return pReference; }
static inline Actor* GetActor(MobilePlayer* pPlayer) { Actor* pActor = pPlayer->m_pNPCInstance; return pActor; }
static inline EquipmentStack* GetReadiedWeapon(MobilePlayer* pPlayer) { EquipmentStack* pWeapon = pPlayer->m_pReadiedWeapon; return pWeapon; }
static inline EquipmentStack* GetReadiedAmmo(MobilePlayer* pPlayer) { return pPlayer->m_pReadiedAmmo; }
static inline int GetAmmoCount(MobilePlayer* pPlayer) { return (unsigned short)pPlayer->m_sReadiedAmmoCount; }
static inline void SetAmmoCount(MobilePlayer* pPlayer, int iCount) { pPlayer->m_sReadiedAmmoCount = iCount; }
static inline int GetLastAmmoCount(MobilePlayer* pPlayer) { return pPlayer->m_iLastUsedAmmoCount; }
static inline void SetLastAmmoCount(MobilePlayer* pPlayer, int iCount) { pPlayer->m_iLastUsedAmmoCount = iCount; }
// Actor flag 0x80000000 (no MWSE name): the body parts need to be updated.
static inline bool GetBodyPartsChanged(MobilePlayer* pPlayer) { return (pPlayer->m_uiActorFlags >> 31) & 1; }
static inline void ClearBodyPartsChanged(MobilePlayer* pPlayer) { pPlayer->m_uiActorFlags &= 0x7FFFFFFF; }

static inline BaseObject* GetObject(EquipmentStack* pStack) { return pStack->m_pObject; }
static inline signed char GetWeaponType(Weapon* pWeapon) { return pWeapon->m_cWeaponType; }

// The body of UI_UpdateInventoryWindowTitle, with Element::SetText inlined.
static inline void RefreshInventoryMenu() {
    g_bMenuInventoryUpdateRequested = true;
    MenuInventory_OnUpdate(UI_FindMenu(g_idMenuInventory), UI_EVENT_UPDATE, 0, 0, UI_FindMenu(g_idMenuInventory));
    UI_UpdateEncumbrance();
    const char* pcTitle;
    MobilePlayer* pPlayer = g_pWorldController->GetMobilePlayer();
    if (GetReadiedWeapon(pPlayer)) pcTitle = GetReadiedWeapon(pPlayer)->m_pObject->GetName();
    else pcTitle = GetMessageText(GMST_sSkillHandtohand);
    Element* pMenu = UI_FindMenu(g_idMenuInventory);
    if (pMenu) {
        pMenu->TimingUpdate();
        SetElementText(pMenu, pcTitle);
        pMenu->PerformLayout(1);
    }
}

static inline void RemoveDeferredCall() {
    DeferredCall kCall;
    kCall.m_pfnHandler = DeferredHandler;
    kCall.m_pElement = UI_FindMenu(g_idMenuInventory);
    ((CallSink*)g_pWorldController->m_pMenuController->m_pMenuInputController)->Remove(kCall);
}

static inline void DeleteHelpMenu() {
    Element* pHelp = UI_FindHelpLayerMenu(UI_ID_HELP_LAYER);
    if (pHelp) delete pHelp;
}

static inline bool IsPlayerBeast() {
    return ((NPCInstance*)g_pWorldController->GetMobilePlayer()->m_pNPCInstance)->m_pNPC->GetRace()->GetBeast();
}

static inline bool CoversHead(Armor* pArmor) {
    bool bFound = false;
    for (int i = 0; i < 7 && !bFound; i++) {
        if (pArmor->m_akParts[i].m_cPart == BODY_PART_HEAD) bFound = true;
    }
    return bFound;
}

static inline bool CoversFeet(Armor* pArmor) {
    bool bFound = false;
    for (int i = 0; i < 7 && !bFound; i++) {
        if (pArmor->m_akParts[i].m_cPart == BODY_PART_LEFT_FOOT || pArmor->m_akParts[i].m_cPart == BODY_PART_RIGHT_FOOT) bFound = true;
    }
    return bFound;
}

static inline bool CoversFeet(Clothing* pClothing) {
    bool bFound = false;
    for (int i = 0; i < 7 && !bFound; i++) {
        if (pClothing->m_akParts[i].m_cPart == BODY_PART_RIGHT_FOOT || pClothing->m_akParts[i].m_cPart == BODY_PART_LEFT_FOOT) bFound = true;
    }
    return bFound;
}

// The steps below are macros because the original repeats their code in every
// branch and reads the tile again after each call.
#define PLAYER g_pWorldController->GetMobilePlayer()

// Sets a short variable of an item's script, if the item has a script and the
// script has the variable.
#define SET_SCRIPT_SHORT(pData, pcName, sValue) \
    if (pData && pData->m_pScript) { \
        int iIndex; \
        const char* pcVariable = pcName; \
        short sNewValue = sValue; \
        char cType = ((Script*)pData->m_pScript)->GetLocalVarIndexAndType(pcVariable, &iIndex); \
        if (cType == 's') pData->m_pVariables->m_psShortValues[iIndex] = sNewValue; \
    }

// Says why the item can not be used now, and puts it back.
#define REFUSE(iGameSetting) { \
        UI_ShowMessageBox(GetMessageText(iGameSetting), 0, true); \
        g_bUpdateInventoryImage = true; \
        UI_InventoryAddTile(1, pTile); \
        UI_UpdateInventoryTiles(); \
        RefreshInventoryMenu(); \
        return false; \
    }

// Takes one item off a tile that holds several; pTile becomes the tile of
// that one item.
#define TAKE_ONE_ITEM() \
    if (pTile->GetCount() > 1) { \
        pTile = g_pWorldController->m_pInventoryData->SplitTile(&pTile, 1); \
        pTile->SetFlags(TILE_FLAGS_EQUIPPED); \
        pTile->SetElement(0); \
        UI_InventoryAddTile(1, pTile); \
        UI_FindHelpLayerMenu(UI_ID_HELP_LAYER); \
    }

// Creates the item's data if it has none, and lists it in the player's stack.
#define ENSURE_ITEM_DATA() \
    if (!pTile->GetItemData()) { \
        ItemStack* pStack = GetActor(PLAYER)->GetInventory()->FindItemStack(pTile->GetItem()); \
        pTile->m_pItemData = CreateItemData(pTile->GetItem()); \
        pItemData = pTile->GetItemData(); \
        if (pItemData) { \
            if (!pStack->m_pVariables) pStack->m_pVariables = new ItemDataArray; \
            pStack->m_pVariables->AddFirstEmpty(pTile->GetItemData()); \
        } \
    }

// Equips or uses the item of an inventory tile. Returns whether the item was
// taken care of: false for a refusal, an apparatus or a book, and for a potion
// or an ingredient whether one was split off a larger tile.
//
// The item's script sees OnPCEquip = 1 here, unless its PCSkipEquip is 1: then
// nothing is equipped.
//
// Quirks of the original, kept as they are:
// - For a repair tool, the player's stack is checked for null before its item
//   data is created but not before it is used.
// - A soul gem without a soul shows its message and then runs into the default
//   case, and so does an enchanted misc item after its magic is activated.
// - The caller's iUnknown is never read.
bool UI_EquipInventoryTileToPlayer(InventoryTile* pTile, int iUnknown) {   // 0x005ce130
    Element* pMenu = UI_FindMenu(g_idMenuInventory);
    g_bUpdateInventoryImage = false;
    bool bWeaponDrawn = PLAYER->GetFlagWeaponDrawn();
    Element* pMulti = UI_FindMenu(g_idMenuMulti);
    if (pMenu) {
        SET_SCRIPT_SHORT(pTile->GetItemData(), "OnPCEquip", 1)
        if (pTile->GetItemData() && pTile->GetItemData()->m_pScript) {
            int iIndex;
            if (((Script*)pTile->GetItemData()->m_pScript)->GetLocalVarIndexAndType("PCSkipEquip", &iIndex) == 's' && pTile->GetItemData()->m_pVariables->m_psShortValues[iIndex] == 1) {
                pMenu->TimingUpdate();
                UI_InventoryAddTile(1, pTile);
                pMenu->PerformLayout(1);
                g_bUpdateInventoryImage = true;
                return false;
            }
        }
        SET_SCRIPT_SHORT(pTile->GetItemData(), "OnPCEquip", 0)
        if (pTile->m_iTileType == TILE_TYPE_INVENTORY || pTile->m_iTileType == TILE_TYPE_UNKNOWN_10) {
            if (pTile->GetFlags() == TILE_FLAGS_BARTERED) {
                UI_ShowMessageBox(GetMessageText(GMST_sInventoryMenu1), 0, true);
                g_bUpdateInventoryImage = true;
                return true;
            }
            pTile->m_iTileType = TILE_TYPE_INVENTORY;
            BaseObject* pItem = pTile->GetItem();
            ItemData* pItemData = pTile->GetItemData();
            bool bUpdateAnimation = false;
            bool bSplit = false;
            UI_FindHelpLayerMenu(UI_ID_HELP_LAYER);
            switch (pItem->m_kObjectType.Get()) {
            case 'KCOL':   // LOCK: a lockpick
            case 'BORP':   // PROB: a probe
                g_pWorldController->PlayItemUpDownSound(pTile->GetItem(), 0, 0);
                TAKE_ONE_ITEM()
                ENSURE_ITEM_DATA()
                SetElementText(pMenu, pTile->GetItem()->GetName());
                GetActor(PLAYER)->EquipItem(pItem, pItemData, 0, PLAYER);
                PLAYER->SetReadiedWeapon(GetActor(PLAYER)->GetEquippedWeapon());
                if (bWeaponDrawn) PLAYER->OnWeaponEquip();
                else if (!g_bDeletingPendingEffect) g_pWorldController->PlayItemUpDownSound(pTile->GetItem(), 0, GetReference(PLAYER));
                pTile->SetFlags(TILE_FLAGS_EQUIPPED);
                bUpdateAnimation = true;
                SET_SCRIPT_SHORT(pTile->GetItemData(), "OnPCEquip", 1)
                break;
            case 'PAEW': {   // WEAP
                Weapon* pWeapon = (Weapon*)pItem;
                if (GetWeaponType(pWeapon) < WEAPON_TYPE_THROWN) {
                    TAKE_ONE_ITEM()
                    if (pItemData && pItemData->m_iCondition < 1) {
                        UI_ShowMessageBox(GetMessageText(GMST_sInventoryMessage1), 0, true);
                        UI_InventoryOnUpdateDrag(pMenu, 0, 0, 0, pMenu);
                        g_bUpdateInventoryImage = true;
                        return false;
                    }
                    if (!pTile->GetItemData()) {
                        ItemStack* pStack = GetActor(PLAYER)->GetInventory()->FindItemStack(pTile->GetItem());
                        if (!pStack) {
                            g_bUpdateInventoryImage = true;
                            return true;
                        }
                        pTile->m_pItemData = CreateItemData(pTile->GetItem());
                        pItemData = pTile->GetItemData();
                        if (pItemData) {
                            if (!pStack->m_pVariables) pStack->m_pVariables = new ItemDataArray;
                            pStack->m_pVariables->AddFirstEmpty(pTile->GetItemData());
                        }
                    }
                }
                if (pWeapon->m_cWeaponType < WEAPON_TYPE_ARROW) SetElementText(pMenu, pTile->GetItem()->GetName());
                switch (g_aucWeaponTypeAnimationGroups[pWeapon->m_cWeaponType]) {
                case ANIM_GROUP_THROW_WEAPON:
                    if (PLAYER->m_pReadiedWeapon) {
                        if (PLAYER->m_pReadiedWeapon->m_pObject == pTile->m_pItem) {
                            SetAmmoCount(PLAYER, pTile->GetCount() + GetAmmoCount(PLAYER));
                            goto equipped;
                        }
                        SetAmmoCount(PLAYER, pTile->GetCount());
                    }
                    break;
                case ANIM_GROUP_WEAPON_ONE_HAND:
                    break;
                default:
                    GetReference(PLAYER)->UpdateShield();
                    GetFirstPersonReference(PLAYER)->UpdateShield();
                    PLAYER->m_pReadiedShield = 0;
                    PLAYER->SetTorchSlot(0);
                    break;
                }
                bWeaponDrawn = PLAYER->GetFlagWeaponDrawn();
                GetActor(PLAYER)->EquipItem(pWeapon, pItemData, 0, PLAYER);
                if (GetReadiedAmmo(PLAYER) == PLAYER->m_pReadiedWeapon) UI_ReadyFirstAmmo();
                EquipmentStack* pEquipped;
                pEquipped = GetActor(PLAYER)->GetEquippedWeapon();
                PLAYER->SetReadiedWeapon(pEquipped);
                if (pWeapon && pWeapon->m_cWeaponType >= WEAPON_TYPE_THROWN) {
                    PLAYER->m_pReadiedAmmo = pEquipped;
                    SetAmmoCount(PLAYER, pTile->GetCount());
                }
                if (bWeaponDrawn) PLAYER->OnWeaponEquip();
                else if (!g_bDeletingPendingEffect) g_pWorldController->PlayItemUpDownSound(pTile->GetItem(), 0, GetReference(PLAYER));
                bUpdateAnimation = true;
            equipped:
                pTile->SetFlags(TILE_FLAGS_EQUIPPED);
                SET_SCRIPT_SHORT(pTile->GetItemData(), "OnPCEquip", 1)
                break;
            }
            case 'OMRA': {   // ARMO
                Armor* pArmor = (Armor*)pItem;
                if (IsPlayerBeast() && CoversHead(pArmor)) {
                    UI_ShowMessageBox(GetMessageText(GMST_sNotifyMessage13), 0, true);
                    g_bUpdateInventoryImage = true;
                    return false;
                }
                if (IsPlayerBeast() && CoversFeet(pArmor)) {
                    UI_ShowMessageBox(GetMessageText(GMST_sNotifyMessage14), 0, true);
                    g_bUpdateInventoryImage = true;
                    return false;
                }
                g_pWorldController->PlayItemUpDownSound(pTile->GetItem(), 0, 0);
                TAKE_ONE_ITEM()
                ENSURE_ITEM_DATA()
                if (pItemData && pItemData->m_iCondition < 1) {
                    UI_ShowMessageBox(GetMessageText(GMST_sInventoryMessage1), 0, true);
                    g_bUpdateInventoryImage = true;
                    UI_InventoryOnUpdateDrag(pMenu, 0, 0, 0, pMenu);
                    return false;
                }
                if (pArmor->m_iSlot == ARMOR_SLOT_SHIELD) {
                    GetActor(PLAYER)->EquipItem(pItem, pItemData, 0, PLAYER);
                    PLAYER->m_pReadiedShield = GetActor(PLAYER)->GetEquippedArmorBySlot(ARMOR_SLOT_SHIELD);
                    if (PLAYER->m_pReadiedWeapon || !PLAYER->GetFlagWeaponDrawn()) GetReference(PLAYER)->UpdateEquippedModel();
                    bUpdateAnimation = true;
                    pTile->SetFlags(TILE_FLAGS_EQUIPPED);
                } else {
                    GetActor(PLAYER)->EquipItem(pItem, pItemData, 0, PLAYER);
                    pTile->SetFlags(TILE_FLAGS_EQUIPPED);
                    SET_SCRIPT_SHORT(pTile->GetItemData(), "OnPCEquip", 1)
                }
                break;
            }
            case 'OMMA': {   // AMMO
                GetActor(PLAYER)->EquipItem(pItem, pItemData, 0, PLAYER);
                g_pWorldController->PlayItemUpDownSound(pTile->GetItem(), 0, 0);
                EquipmentStack* pAmmo = GetActor(PLAYER)->GetEquippedAmmo();
                if (PLAYER->m_pReadiedWeapon) {
                    if (((Weapon*)PLAYER->m_pReadiedWeapon->m_pObject)->m_cWeaponType < WEAPON_TYPE_THROWN) {
                        if (pAmmo != GetReadiedAmmo(PLAYER)) {
                            PLAYER->m_pReadiedAmmo = pAmmo;
                            SetAmmoCount(PLAYER, pTile->GetCount());
                            SetLastAmmoCount(PLAYER, pTile->GetCount());
                            if (bWeaponDrawn && ((Weapon*)PLAYER->m_pReadiedWeapon->m_pObject)->m_cWeaponType == WEAPON_TYPE_CROSSBOW && PLAYER->HasUsableAmmo()) PLAYER->LoadReadiedAmmo();
                        } else {
                            SetAmmoCount(PLAYER, GetAmmoCount(PLAYER) + pTile->GetCount());
                            SetLastAmmoCount(PLAYER, GetLastAmmoCount(PLAYER) + pTile->GetCount());
                        }
                    } else {
                        SetLastAmmoCount(PLAYER, GetLastAmmoCount(PLAYER) + pTile->GetCount());
                    }
                } else {
                    if (pAmmo != GetReadiedAmmo(PLAYER)) {
                        PLAYER->m_pReadiedAmmo = pAmmo;
                        SetAmmoCount(PLAYER, pTile->GetCount());
                        SetLastAmmoCount(PLAYER, pTile->GetCount());
                    } else {
                        SetLastAmmoCount(PLAYER, GetLastAmmoCount(PLAYER) + pTile->GetCount());
                        SetAmmoCount(PLAYER, GetAmmoCount(PLAYER) + pTile->GetCount());
                    }
                }
                pTile->SetFlags(TILE_FLAGS_EQUIPPED);
                DeleteHelpMenu();
                SET_SCRIPT_SHORT(pTile->GetItemData(), "OnPCEquip", 1)
                break;
            }
            case 'TOLC':   // CLOT
                g_pWorldController->PlayItemUpDownSound(pTile->GetItem(), 0, 0);
                TAKE_ONE_ITEM()
                ENSURE_ITEM_DATA()
                if (IsPlayerBeast() && CoversFeet((Clothing*)pItem)) {
                    UI_ShowMessageBox(GetMessageText(GMST_sNotifyMessage15), 0, true);
                    g_bUpdateInventoryImage = true;
                    UI_InventoryOnUpdateDrag(pMenu, 0, 0, 0, pMenu);
                    return false;
                }
                GetActor(PLAYER)->EquipItem(pItem, pItemData, 0, PLAYER);
                pTile->SetFlags(TILE_FLAGS_EQUIPPED);
                SET_SCRIPT_SHORT(pTile->GetItemData(), "OnPCEquip", 1)
                break;
            case 'HGIL':   // LIGH
                g_pWorldController->PlayItemUpDownSound(pTile->GetItem(), 0, 0);
                TAKE_ONE_ITEM()
                ENSURE_ITEM_DATA()
                GetActor(PLAYER)->EquipItem(pItem, pItemData, 0, PLAYER);
                pTile->SetFlags(TILE_FLAGS_EQUIPPED);
                PLAYER->SetTorchSlot(GetActor(PLAYER)->GetEquippedLight());
                if (PLAYER->m_pReadiedWeapon || !PLAYER->GetFlagWeaponDrawn()) {
                    ((BodyPartManager*)GetReference(PLAYER)->GetAttachedBodyPartManager())->FUN_00473970(pItem);
                    ((BodyPartManager*)GetFirstPersonReference(PLAYER)->GetAttachedBodyPartManager())->FUN_00473970(pItem);
                }
                if (GetReference(PLAYER)->GetAttachedLightData()) {
                    GetReference(PLAYER)->GetAttachedAnimationData()->UpdateTextKeys(0);
                    g_pDataHandler->SetDynamicLightingForReference(GetReference(PLAYER));
                }
                bUpdateAnimation = true;
                SET_SCRIPT_SHORT(pTile->GetItemData(), "OnPCEquip", 1)
                break;
            case 'APER':   // REPA: a repair tool
                if (PLAYER->GetTargetActorList()->m_uiCount) REFUSE(GMST_sInventoryMessage2)
                g_pWorldController->PlayItemUpDownSound(pTile->GetItem(), 0, 0);
                if (pTile->GetCount() > 1) {
                    pTile = g_pWorldController->m_pInventoryData->SplitTile(&pTile, 1);
                    pTile->SetElement(0);
                    pTile->SetFlags(TILE_FLAGS_EQUIPPED);
                    UI_FindHelpLayerMenu(UI_ID_HELP_LAYER);
                }
                if (UI_FindMenu(g_idMenuRepair)) {
                    g_bUpdateInventoryImage = true;
                    return true;
                }
                if (!pTile->GetItemData()) {
                    ItemStack* pStack = GetActor(PLAYER)->GetInventory()->FindItemStack(pTile->GetItem());
                    pTile->m_pItemData = CreateItemData(pTile->GetItem());
                    if (pTile->GetItemData()) {
                        if (pStack && !pStack->m_pVariables) pStack->m_pVariables = new ItemDataArray;
                        pStack->m_pVariables->AddFirstEmpty(pTile->GetItemData());
                    }
                }
                RemoveDeferredCall();
                UI_ShowRepairMenu(pTile);
                g_bUpdateInventoryImage = true;
                return true;
            case 'APPA':   // APPA: an alchemy apparatus
                SET_SCRIPT_SHORT(pTile->GetItemData(), "OnPCEquip", 1)
                if (PLAYER->GetTargetActorList()->m_uiCount) REFUSE(GMST_sInventoryMessage3)
                g_pWorldController->PlayItemUpDownSound(pTile->GetItem(), 0, 0);
                if (UI_FindMenu(g_idMenuAlchemy)) {
                    g_bUpdateInventoryImage = true;
                    return true;
                }
                UI_InventoryAddTile(1, pTile);
                UI_FindHelpLayerMenu(UI_ID_HELP_LAYER);
                RemoveDeferredCall();
                UI_ShowAlchemyMenu();
                g_bUpdateInventoryImage = true;
                return false;
            case 'HCLA': {   // ALCH: a potion
                SET_SCRIPT_SHORT(pTile->GetItemData(), "OnPCEquip", 1)
                if (pTile->GetCount() > 1) {
                    pTile = g_pWorldController->m_pInventoryData->SplitTile(&pTile, 1);
                    bSplit = true;
                }
                Alchemy* pPotion = new Alchemy;
                pPotion->Copy(pItem, 0);
                pPotion->SetID(g_szEmptyString);
                g_pDataHandler->GetNonDynamicData()->AddNewObject(pPotion);
                EquipmentStack kStack;
                kStack.m_pObject = pPotion;
                kStack.m_pItemData = pItemData;
                MagicSourceCombo* pCombo = new MagicSourceCombo;
                pCombo->m_ucSourceType = MAGIC_SOURCE_ALCHEMY;
                pCombo->m_pGeneric = kStack.m_pObject;
                g_pWorldController->m_pMagicInstanceController->ActivateEquippedMagic(GetReference(PLAYER), &kStack, pCombo);
                GetActor(PLAYER)->GetInventory()->RemoveItemCount(PLAYER, pTile->GetItem(), pTile->GetItemData(), pTile->GetCount(), false);
                g_pWorldController->m_pInventoryData->RemoveTile(pTile, true);
                AudioController* pAudio = g_pWorldController->m_pAudioController;
                g_pDataHandler->AddSoundById("Swallow", 0, 0, pAudio->m_ucVolumeEffects * pAudio->m_ucVolumeMaster / 250, 1.0f, 0);
                UI_UpdateEncumbrance();
                RemoveDeferredCall();
                DeleteHelpMenu();
                delete pCombo;
                g_bUpdateInventoryImage = true;
                return bSplit;
            }
            case 'KOOB':   // BOOK
                if (PLAYER->GetTargetActorList()->m_uiCount) REFUSE(GMST_sInventoryMessage4)
                if (pTile->GetItemData() && pTile->GetItemData()->m_pScript) {
                    int iIndex;
                    if (((Script*)pTile->GetItemData()->m_pScript)->GetLocalVarIndexAndType("OnPCEquip", &iIndex) == 's') pTile->GetItemData()->m_pVariables->m_psShortValues[iIndex] = 0;
                    if (((Script*)pTile->GetItemData()->m_pScript)->GetLocalVarIndexAndType("PCSkipEquip", &iIndex) == 's') pTile->GetItemData()->m_pVariables->m_psShortValues[iIndex] = 1;
                }
                ((Book*)pTile->GetItem())->TeachSkill(PLAYER);
                DeleteHelpMenu();
                g_pWorldController->m_pInventoryData->AddTile(pTile);
                UI_UpdateInventoryTiles();
                RemoveDeferredCall();
                g_bUpdateInventoryImage = true;
                return false;
            case 'RGNI': {   // INGR
                bool bTaken = false;
                if (pTile->GetCount() > 1) {
                    pTile = g_pWorldController->m_pInventoryData->SplitTile(&pTile, 1);
                    bTaken = true;
                }
                UI_EatIngredient(pItem, pTile->GetItemData(), pTile->GetCount());
                g_pWorldController->m_pInventoryData->RemoveTile(pTile, true);
                DeleteHelpMenu();
                g_bUpdateInventoryImage = true;
                return bTaken;
            }
            case 'CSIM':   // MISC
                if (IsSoulGem(pTile->GetItem())) {
                    if (pItemData && pItemData->m_iSoul && pItemData->m_iSoul != CHARGE_UNSET) {
                        if (PLAYER->GetTargetActorList()->m_uiCount) REFUSE(GMST_sInventoryMessage5)
                        SET_SCRIPT_SHORT(pTile->GetItemData(), "OnPCEquip", 1)
                        UI_ShowQuestionBox(GetMessageText(GMST_sDoYouWantTo), GetMessageText(GMST_sRechargeEnchantment), GetMessageText(GMST_sMakeEnchantment), 0);
                        Element* pMessage = UI_FindMenu(g_idMenuMessage);
                        g_pEnchantTile = pTile;
                        if (pMessage) pMessage->SetProperty((Property)(unsigned short)g_idMenuMessage_on_result, (int)UI_OpenRepairOrEnchant, 0x20);
                        FUN_00595350(pMessage);
                        g_bUpdateInventoryImage = true;
                        return true;
                    }
                    UI_ShowMessageBox(GetMessageText(GMST_sNotifyMessage32), 0, true);
                } else if (pItem->GetEnchantment()) {
                    ENSURE_ITEM_DATA()
                    EquipmentStack kStack;
                    kStack.m_pObject = pItem;
                    kStack.m_pItemData = pItemData;
                    MagicSourceCombo* pCombo = new MagicSourceCombo;
                    pCombo->m_ucSourceType = MAGIC_SOURCE_ENCHANTMENT;
                    pCombo->m_pEnchantment = pItem->GetEnchantment();
                    g_pWorldController->m_pMagicInstanceController->ActivateEquippedMagic(GetReference(PLAYER), &kStack, pCombo);
                    SET_SCRIPT_SHORT(pTile->GetItemData(), "OnPCEquip", 1)
                } else {
                    g_bUpdateInventoryImage = true;
                    SET_SCRIPT_SHORT(pTile->GetItemData(), "OnPCEquip", 1)
                    return true;
                }
            default:
                g_bUpdateInventoryImage = true;
                SET_SCRIPT_SHORT(pTile->GetItemData(), "OnPCEquip", 1)
                return true;
            }
            SET_SCRIPT_SHORT(pItemData, "OnPCEquip", 1)
            if (GetBodyPartsChanged(PLAYER)) {
                if (g_pWorldController->m_bFlagMenuMode || pMenu->m_bVisibleAtLastUpdate) {
                    GetReference(PLAYER)->UpdateBipedParts();
                    GetReference(PLAYER)->GetSceneNode()->Update(0.0f, false, true);
                    GetFirstPersonReference(PLAYER)->UpdateBipedParts();
                    GetFirstPersonReference(PLAYER)->GetSceneNode()->Update(0.0f, false, true);
                    ClearBodyPartsChanged(PLAYER);
                    PLAYER->UpdateOffhand();
                }
            } else if (bUpdateAnimation) {
                GetReference(PLAYER)->GetAttachedAnimationData()->UpdateTextKeys(0);
                GetFirstPersonReference(PLAYER)->GetAttachedAnimationData()->UpdateTextKeys(0);
                g_bMenuInventoryUpdateRequested = true;
            }
            UI_UpdateArmorRating();
            g_bUpdateInventoryImage = true;
            UpdateInventoryCharacterImage(0);
        }
        g_bMenuInventoryUpdateRequested = true;
        pTile->m_iTileType = TILE_TYPE_INVENTORY;
        g_bUpdateInventoryImage = true;
        if (pMulti) {
            EquipmentStack* pStack = PLAYER->m_pReadiedWeapon;
            if (pStack) {
                UI_SetCurrentMagicIcon(pStack);
                if (pStack->m_pItemData) {
                    UI_SetMultiFillBar(pStack->m_pItemData->m_iCondition, GetObject(pStack)->GetDurability(), 0.5f, 0.5f, 1.0f);
                } else {
                    UI_SetMultiFillBar(pStack->m_pObject->GetDurability(), pStack->m_pObject->GetDurability(), 0.5f, 0.5f, 0.5f);
                }
            } else {
                UI_SetCurrentMagicIcon(0);
                UI_SetMultiFillBar(1, 1, 1.0f, 0.5f, 0.5f);
            }
        }
    }
    g_bUpdateInventoryImage = true;
    return true;
}
