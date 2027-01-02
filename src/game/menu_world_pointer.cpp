// What the pointer is on in the world while a menu is open: the reference whose
// tooltip shows, where an item on the cursor would drop, and what a click does.
#include <math.h>
#include <stdio.h>
#include <string.h>
#include <game/actor.h>
#include <game/actor_animation_controller.h>
#include <game/cell.h>
#include <game/data_handler.h>
#include <game/game_setting_ids.h>
#include <game/input_controller.h>
#include <game/inventory_data.h>
#include <game/item_data.h>
#include <game/mobile.h>
#include <game/mouse_controller.h>
#include <game/node_transform.h>
#include <game/object_type.h>
#include <game/point_argument.h>
#include <game/pointer_assign.h>
#include <game/reference.h>
#include <game/reference_extra_data.h>
#include <game/script.h>
#include <game/string_buffer.h>
#include <game/ui.h>
#include <game/vector3.h>
#include <game/world_controller.h>

extern UI_ID g_idMenuConsole;                    // 0x007d2ecc
extern UI_ID g_idMenuTimePass;                   // 0x007d7448
extern UI_ID g_idPartHelpMenu_object;             // 0x007d7c50
extern UI_ID g_idPartHelpMenu_extra;              // 0x007d7c30
extern UI_ID g_idPartHelpMenu_originallocation;   // 0x007d7bc8
extern UI_ID g_idMenuContents_PickPocket;         // 0x007d3120

void UI_RequestClearHelpMenu();                            // 0x00595e20
void SetConsoleReference(void* pReference);                // 0x005b2f00
void ReportWarning(const char* pcFormat, ...);             // 0x00477400
class ReferenceSceneNode;
Reference* __cdecl GetNodeReference(ReferenceSceneNode* pNode);   // 0x004c3c40

// NiCamera's part that NetImmerse's own header does not declare yet.
class PickCamera {
public:
    // The ray through a pixel of the window.
    bool WindowPointToRay(int iX, int iY, NiPoint3& kOrigin, NiPoint3& kDirection);   // 0x006cda70
};

#define PLAYER g_pWorldController->GetMobilePlayer()
#define MOUSE g_pWorldController->m_pMouseController

// Settings that game_setting_ids.h does not list yet.
enum { GMST_iMaxInfoDist = 0x3D9, GMST_sBarterDialog12 = 0x276 };

// What UpdateWorldPointer found.
enum PointerTarget {
    TARGET_NONE = 0,
    TARGET_OBJECT = 1,
    TARGET_CONSOLE = 2    // anything at any distance, for the console to select
};

// Cursors 3 and 4 as the comments in Morrowind.ini name them.
enum { CURSOR_NONE = -1, CURSOR_NORMAL = 0, CURSOR_PLACE_ITEM = 3, CURSOR_DROP_AT_FEET = 4 };

// NonDynamicData::GetOrCreateExteriorCell takes its point by value, copied
// by the out-of-line function.
class ExteriorCellSource {
public:
    Cell* GetOrCreateExteriorCell(PointArgument kPosition, bool* pbCreated);   // 0x004c1730
};

// Small accessors are inline calls here: their number decides which of the larger
// ones (the smart pointer's assignment and release) VC6 still inlines.
static inline bool IsMenuMode(WorldController* pController) { return pController->m_bFlagMenuMode; }
static inline InputController* GetInput() { return g_pWorldController->m_pInputController; }
static inline InventoryData* GetInventoryData() { return g_pWorldController->m_pInventoryData; }
static inline int GetX(MouseController* pMouse) { return (int)pMouse->m_fCursorX; }
static inline int GetY(MouseController* pMouse) { return (int)pMouse->m_fCursorY; }

static inline void SetRoot(NiPick* pPick, NiAVObject* pRoot) { pPick->m_spRoot = pRoot; }
static inline NiPickRecord* GetClosest(NiPick* pPick) { return pPick->m_kResults.m_ppBase[0]; }
static inline float GetHitDistance(NiPickRecord* pHit) { return pHit->m_fDistance; }
static inline NiAVObject* GetHitObject(NiPickRecord* pHit) { return (NiAVObject*)pHit->m_pObject; }

static inline int GetType(Reference* pReference) { return pReference->m_pBaseObject->m_kObjectType.Get(); }
static inline NiPoint3& GetPosition(Reference* pReference) { return pReference->m_kPosition; }
static inline NiPoint3& GetOrientation(Reference* pReference) { return pReference->m_kOrientation; }

static inline int GetInteger(Element* pElement, PropertyKey kKey) { return pElement->GetProperty(kKey, 1, 0, 0).m_iInteger; }
static inline void* GetPointer(Element* pElement, UI_ID id) {
    PropertyKey kKey;
    kKey.m_id = id;
    return pElement->GetProperty(kKey, 8, 0, 0).m_pPointer;
}

// The order of the sum shows in the code, and differs between these two.
static inline float GetCameraDistance(const NiPoint3& kHead, const NiPoint3& kCamera) {
    float fX = kHead.x - kCamera.x;
    float fY = kHead.y - kCamera.y;
    float fZ = kHead.z - kCamera.z;
    float fSquared = fX * fX;
    fSquared += fZ * fZ;
    fSquared += fY * fY;
    return (float)sqrt(fSquared);
}

static inline double GetDropDistance(const NiPoint3& kFrom, const NiPoint3& kTo) {
    Vector3 kDifference;
    kDifference.Set(kFrom.x - kTo.x, kFrom.y - kTo.y, kFrom.z - kTo.z);
    return kDifference.GetLength();
}

void MenuInputController::UpdateWorldPointer() {   // 0x0058f810
    if (!IsMenuMode(g_pWorldController)) {
        if (m_pTooltipReference) UI_RequestClearHelpMenu();
        return;
    }
    if (!PLAYER) return;
    if (!g_pWorldController->m_kWorldCamera.m_spRoot) return;
    if (UI_FindMenu(g_idMenuTimePass)) return;

    Element* pConsole = UI_FindMenu(g_idMenuConsole);
    Element* pCarried = UI_FindHelpLayerMenu(UI_ID_CURSOR_ICON);
    bool bConsole = pConsole && pConsole->m_bVisibleAtLastUpdate;
    bool b3rdPerson = PLAYER->Is3rdPerson();
    bool bOverMenu = false;
    bool bInReach = true;
    int iFound = TARGET_NONE;
    int iX = (int)MOUSE->m_fCursorX + (g_pWorldController->m_iViewWidth >> 1);
    int iY = (g_pWorldController->m_iViewHeight >> 1) - (int)MOUSE->m_fCursorY;

    float fTelekinesis = PLAYER->HasTelekinesis() != 0.0f ? (float)(unsigned int)PLAYER->GetTelekinesis() : 0.0f;
    float fInfoDistance = (float)g_pWorldController->GetGameSettingValue(GMST_iMaxInfoDist);
    float fReach = fInfoDistance + fTelekinesis;
    if (b3rdPerson) {
        // The ray starts at the camera, the reach at the head.
        NodeTransform* pHead = NODE_TRANSFORM(((PlayerAnimationController*)PLAYER->GetAnimationController())->m_pFirstPersonHeadCameraNode);
        NiPoint3 kHead;
        kHead = pHead->m_kWorldPosition;
        fReach += GetCameraDistance(kHead, NODE_TRANSFORM(g_pWorldController->m_kWorldCamera.m_spCameraRoot)->m_kLocalPosition);
    }

    NiPoint3 kOrigin, kDirection;
    ((PickCamera*)(NiCamera*)g_pWorldController->m_kWorldCamera.m_kCameraData.GetCamera())->WindowPointToRay(iX, iY, kOrigin, kDirection);

    if (pCarried) {
        PhysicalObject* pObject = (PhysicalObject*)GetPointer(pCarried, g_idPartHelpMenu_object);
        int iCursor = CURSOR_NONE;
        NiPoint3 kPoint;
        Reference* pHit = 0;
        if (FindDropPoint(pObject, &kOrigin, &kDirection, (float)g_pWorldController->GetGameSettingValue(GMST_iMaxActivateDist), &kPoint, &pHit)) iCursor = CURSOR_PLACE_ITEM;
        const int& iShape = iCursor;   // VC6 works the test out beforehand without the reference
        if (iShape == CURSOR_NONE) iCursor = CURSOR_DROP_AT_FEET;
        MouseController* pMouse = MOUSE;
        if (pMouse->m_iCursor != iCursor) {
            pMouse->SetCursor(iCursor, 0);
            NiMatrix3 kRotation;
            kRotation.MakeYRotation(0.0f);
            NODE_TRANSFORM(MOUSE->GetCurrentCursor())->SetLocalRotation(kRotation);
        }
    }

    if (bConsole) fReach = 0.0f;
    SetRoot(this, g_pDataHandler->m_pWorldPickObjectRoot);
    if (PickObjects(kOrigin, kDirection, false, fReach)) {
        iFound = TARGET_OBJECT;
    } else {
        bInReach = false;
        if (fReach < 0.0001f) {
            if (PickObjects(kOrigin, kDirection, false, 0.0f)) {
                iFound = TARGET_CONSOLE;
            } else {
                SetRoot(this, g_pDataHandler->m_pWorldObjectRoot);
                if (PickObjects(kOrigin, kDirection, false, 0.0f)) iFound = TARGET_CONSOLE;
            }
        }
    }

    if (iFound) {
        NiPickRecord* pHit = GetClosest(this);
        NiAVObject* pNode = 0;
        bool bHasReference = false;
        if (pHit) {
            float fDistance = GetHitDistance(pHit);
            pNode = GetHitObject(pHit);
            if (bInReach && fDistance <= fReach) {
                SetRoot(this, g_pDataHandler->m_pWorldObjectRoot);
                if ((iFound == TARGET_OBJECT && PickObjects(kOrigin, kDirection, false, fReach)) ||
                    (iFound == TARGET_CONSOLE && PickObjects(kOrigin, kDirection, false, 0.0f))) {
                    pHit = GetClosest(this);
                    if (pHit && GetHitDistance(pHit) < fDistance) {
                        bInReach = false;
                        if (bConsole) iFound = TARGET_CONSOLE;
                    }
                }
                // Telekinesis does not reach people, activators, books or doors to elsewhere.
                if (fTelekinesis > 0.0f && fDistance > fInfoDistance && pNode) {
                    Reference* pReference = GetNodeReference((ReferenceSceneNode*)pNode);
                    if (pReference) {
                        switch (GetType(pReference)) {
                        case OBJECT_TYPE_NPC:
                        case OBJECT_TYPE_CREATURE:
                        case OBJECT_TYPE_ACTIVATOR:
                        case OBJECT_TYPE_BOOK:
                            iFound = TARGET_NONE;
                            bInReach = false;
                            pNode = 0;
                            break;
                        case OBJECT_TYPE_DOOR:
                            if (pReference->GetAttachedTravelDestination()) {
                                iFound = TARGET_NONE;
                                bInReach = false;
                                pNode = 0;
                            }
                            break;
                        }
                    }
                }
            } else if (bConsole) {
                bInReach = false;
                iFound = TARGET_CONSOLE;
            }
            // The hit is a shape somewhere below the reference's own node.
            while (pNode) {
                ReferenceExtraData* pData = AsReferenceData(FIRST_EXTRA_DATA(pNode));
                if (pData) {
                    bHasReference = true;
                    Reference* pReference = pData->GetReference();
                    if (pReference && GetType(pReference) == OBJECT_TYPE_ACTIVATOR &&
                        strlen(pReference->GetBaseObject()->GetName()) == 0) {
                        bInReach = false;
                    }
                    if (pReference != m_pTooltipReference) {
                        if ((iFound == TARGET_CONSOLE || bInReach) && (fReach < 0.0001f || fDistance <= fReach)) {
                            m_pTooltipReference = pReference;
                            DisplayObjectTooltip(pReference, 0, 0);
                        } else {
                            UI_RequestClearHelpMenu();
                        }
                    }
                    break;
                }
                pNode = NODE_TRANSFORM(pNode)->GetParent();
            }
        }
        if (!bHasReference && m_pTooltipReference) UI_RequestClearHelpMenu();
    }
    ClearResults();
    SetRoot(this, 0);
    if (iFound == TARGET_NONE && m_pTooltipReference) UI_RequestClearHelpMenu();

    if (!GetInput()->TestMouseButton(0, 2)) return;
    Element* pMenu = UI_FindMenu(g_idMenuContents);
    if (pMenu) bOverMenu = pMenu->CheckMouseEventInElement(GetX(MOUSE), GetY(MOUSE));
    pMenu = UI_FindMenu(g_idMenuAlchemy);
    if (pMenu && !bOverMenu) bOverMenu = pMenu->CheckMouseEventInElement(GetX(MOUSE), GetY(MOUSE));
    pMenu = UI_FindMenu(g_idMenuInventory);
    if (pMenu && !bOverMenu) bOverMenu = pMenu->CheckMouseEventInElement(GetX(MOUSE), GetY(MOUSE));
    pMenu = UI_FindMenu(g_idMenuBarter);
    if (pMenu && !bOverMenu) bOverMenu = pMenu->CheckMouseEventInElement(GetX(MOUSE), GetY(MOUSE));
    if (bOverMenu) return;

    pCarried = UI_FindHelpLayerMenu(UI_ID_CURSOR_ICON);
    if (pCarried) {
        int iCount = 1;
        BaseObject* pObject = (BaseObject*)GetPointer(pCarried, g_idPartHelpMenu_object);
        ItemData* pItemData = (ItemData*)GetPointer(pCarried, g_idPartHelpMenu_extra);
        InventoryTile* pTile = (InventoryTile*)GetPointer(pCarried, g_idPartHelpMenu_originallocation);
        PhysicalObject* pItem = 0;
        if (!pTile) {
            pTile = new InventoryTile;
            pTile->SetFromStack(pObject, pItemData, TILE_TYPE_INVENTORY, PLAYER->GetNPCInstance()->GetInventory(), 1, 1);
            pTile->m_iCount = 1;
        }
        if (pTile) {
            pItem = (PhysicalObject*)pTile->GetItem();
            pItemData = pTile->GetItemData();
            iCount = pTile->GetCount();
        }
        if (pTile->IsBound()) {
            UI_ShowMessageBox((const char*)g_pWorldController->GetGameSettingValue(GMST_sBarterDialog12), 0, true);
            return;
        }
        if (pItem) {
            NiPoint3 kPoint;
            Reference* pHit = 0;
            FindDropPoint(pItem, &kOrigin, &kDirection, (float)g_pWorldController->GetGameSettingValue(GMST_iMaxActivateDist), &kPoint, &pHit);
            if (PLAYER && (float)GetDropDistance(GetPosition(PLAYER->GetReference()), kPoint) > 232000000.0f) {
                char* pcBuffer = g_kThreadSafeStringBuffer.Get();
                sprintf(pcBuffer, "GetDropPlacement trying to place object '%s' too far!\npos = (%.2f, %.2f, %.2f)\norigin = (%.2f, %.2f, %.2f)\ndir =  (%.2f, %.2f, %.2f)",
                    pItem->GetObjectID(), kPoint.x, kPoint.y, kPoint.z, kOrigin.x, kOrigin.y, kOrigin.z, kDirection.x, kDirection.y, kDirection.z);
                ReportWarning(pcBuffer);
            }
            if (!UI_FindMenu(g_idMenuBarter)) {
                bool bCreated = false;
                Cell* pCell = g_pDataHandler->m_pCurrentInteriorCell;
                if (!pCell) {
                    pCell = ((ExteriorCellSource*)g_pDataHandler->GetNonDynamicData())->GetOrCreateExteriorCell(kPoint, &bCreated);
                }
                pCell->GetOrCreateStaticObjectsRoot();
                kDirection = GetOrientation(PLAYER->GetReference());
                if (pTile && pTile->GetItemData() && pTile->GetItemData()->m_pScript) {
                    int iIndex;
                    if (((Script*)pTile->GetItemData()->m_pScript)->GetLocalVarIndexAndType("OnPCDrop", &iIndex) == 's') {
                        pTile->GetItemData()->m_pVariables->m_psShortValues[iIndex] = 1;
                    }
                }
                PLAYER->GetNPCInstance()->GetInventory()->DropItem(PLAYER, pItem, pItemData, iCount, kPoint, kDirection, false);
                GetInventoryData()->RemoveTile(pTile, true);
                UI_UpdateInventoryWindowTitle();
                MOUSE->SetCursor(CURSOR_NORMAL, 0);
                delete pCarried;
            }
        }
    } else if (m_pTooltipReference) {
        if (bConsole) {
            SetConsoleReference(m_pTooltipReference);
        } else if (bInReach) {
            unsigned char ucUse = 1;   // 2 for a book; passed on as the bool's byte
            switch (GetType(m_pTooltipReference)) {
            case OBJECT_TYPE_NPC:
            case OBJECT_TYPE_CREATURE:
            case OBJECT_TYPE_ACTIVATOR:
            case OBJECT_TYPE_DOOR:
            case OBJECT_TYPE_STATIC:
            case OBJECT_TYPE_CONTAINER:
                return;
            case OBJECT_TYPE_BOOK:
                ucUse = 2;
                break;
            }
            if (UI_FindMenu(g_idMenuBarter)) return;
            if (UI_FindMenu(g_idMenuContents)) {
                PropertyKey kKey;
                kKey.m_id = g_idMenuContents_PickPocket;
                if (GetInteger(UI_FindMenu(g_idMenuContents), kKey)) return;
            }
            m_pTooltipReference->Activate(PLAYER->GetReference(), *(bool*)&ucUse);
        }
    }
}
