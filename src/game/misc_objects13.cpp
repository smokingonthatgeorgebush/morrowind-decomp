// The magic-select menu, mouse buttons, game files, statics, constant-effect
// enchantments and active effects.
#include <windows.h>
#include <string.h>
#include <mw/common.h>
#include <game/ui_id.h>

class Element {
public:
    void TimingUpdate();
    void FUN_0057f270(int iUnknown);
    void FUN_00583b70(int iUnknown);
};
extern UI_ID g_idMenuMagicSelect;
Element* UI_FindMenu(UI_ID id);
Element* UI_CreateMenu(UI_ID id);
void FUN_005e6db0(Element* pMenu);   // build the magic-select menu
void FUN_00649e40(Element* pMenu);   // enter menu mode with it

void UI_ShowMagicSelectMenu() {
    Element* pMenu = UI_FindMenu(g_idMenuMagicSelect);
    if (!pMenu) {
        pMenu = UI_CreateMenu(g_idMenuMagicSelect);
        FUN_005e6db0(pMenu);
        pMenu->FUN_0057f270(1);
    }
    pMenu->TimingUpdate();
    pMenu->FUN_00583b70(1);
    FUN_00649e40(pMenu);
}

struct DeviceObjectData8 {   // DirectInput 8's DIDEVICEOBJECTDATA
    DWORD dwOfs;
    DWORD dwData;
    DWORD dwTimeStamp;
    DWORD dwSequence;
    UINT_PTR uAppData;
};
#define MW_COMSLOT(n) virtual HRESULT __stdcall C##n();
class InputDevice8 {
public:
    MW_COMSLOT(0) MW_COMSLOT(1) MW_COMSLOT(2) MW_COMSLOT(3) MW_COMSLOT(4) MW_COMSLOT(5) MW_COMSLOT(6) MW_COMSLOT(7)
    MW_COMSLOT(8) MW_COMSLOT(9)
    virtual HRESULT __stdcall GetDeviceData(DWORD cbObjectData, DeviceObjectData8* rgdod, DWORD* pdwInOut, DWORD dwFlags);
};

class InputController {
public:
    int ReadButtonPressed(DWORD* pdwButton);
    char m_pad00[0x28];
    InputDevice8* m_pMouse;   // +0x28
};

// NOT MATCHING YET (0x00406950): the original loads the button state before
// storing the button number.
int InputController::ReadButtonPressed(DWORD* pdwButton) {
    DWORD dwItems;
    DeviceObjectData8 kData;
    if (m_pMouse) {
        dwItems = 1;
        if (!m_pMouse->GetDeviceData(sizeof(kData), &kData, &dwItems, 0) && dwItems) {
            *pdwButton = kData.dwOfs;
            return (kData.dwData & 0x80) ? 1 : 2;
        }
    }
    return 0;
}

class TES3File {
public:
    char m_pad000[0xC];
    char m_szFileName[0x104];   // +0x00C
};
struct GameFileNode {
    TES3File* m_pFile;
};
class GameFileList {
public:
    GameFileNode* FUN_004f1ab0();                   // first
    GameFileNode* FUN_004d4270(GameFileNode* p);    // next
};

class NonDynamicData {
public:
    TES3File* GetGameFile(const char* pcName);
    char m_pad0000[0xAE60];
    GameFileList* m_pGameFiles;   // +0xAE60
};

TES3File* NonDynamicData::GetGameFile(const char* pcName) {
    GameFileNode* p = m_pGameFiles->FUN_004f1ab0();
    if (pcName) {
        for (; p; p = m_pGameFiles->FUN_004d4270(p)) {
            TES3File* pFile = p->m_pFile;
            if (!_stricmp(pcName, pFile->m_szFileName)) return pFile;
        }
    }
    return 0;
}

void FUN_0047b410(char** ppcString, const char* pcValue);   // replace a heap string

class PhysicalObject {
public:
    PhysicalObject();
    virtual ~PhysicalObject();
    int m_iObjectType;   // +0x04
    char m_pad08[0x30 - 8];
};

class Static : public PhysicalObject {
public:
    Static();
    virtual ~Static();
    char* m_pcModel;   // +0x30
};

Static::Static() {
    m_pcModel = 0;
    FUN_0047b410(&m_pcModel, 0);
    m_iObjectType = 0x54415453;   // STAT
}

Static::~Static() {
    FUN_0047b410(&m_pcModel, 0);
}

#define MW_VSLOT(n) virtual void V##n();
#define MW_VSLOT8(a) MW_VSLOT(a##0) MW_VSLOT(a##1) MW_VSLOT(a##2) MW_VSLOT(a##3) MW_VSLOT(a##4) MW_VSLOT(a##5) MW_VSLOT(a##6) MW_VSLOT(a##7)
struct Enchantment {
    char m_pad00[0x2C];
    unsigned char m_ucCastType;   // +0x2C: 3 = constant effect
};
class ItemObject {
public:
    MW_VSLOT8(0) MW_VSLOT8(1) MW_VSLOT8(2) MW_VSLOT8(3) MW_VSLOT8(4) MW_VSLOT8(5)
    MW_VSLOT(60) MW_VSLOT(61) MW_VSLOT(62) MW_VSLOT(63)
    virtual Enchantment* GetEnchantment();   // vtable +0xD0
};
struct EquipmentStack {
    ItemObject* m_pObject;   // +0x00
    void* m_pItemData;       // +0x04
};
class ListNode {
public:
    char m_pad00[8];
    EquipmentStack* m_pData;   // +0x08
};
class StlList {
public:
    ListNode* FUN_0047e710();   // first
    ListNode* FUN_0047e720();   // next
};
class ActorObject {
public:
    char m_pad00[0x58];
    StlList m_kEquipment;   // +0x58
};
class Reference {
public:
    char m_pad00[0x28];
    ActorObject* m_pBaseObject;   // +0x28
};
class MagicInstanceController {
public:
    void FUN_00454df0(void* pItemData);   // retire the item's constant effect
};
class WorldController {
public:
    char m_pad00[0x70];
    MagicInstanceController* m_pMagicInstances;   // +0x70
};
extern WorldController* g_pWorldController;

class MobileActor {
public:
    void RemoveEquippedConstantEffectEnchs();
    char m_pad00[0x14];
    Reference* m_pReference;   // +0x14
};

void MobileActor::RemoveEquippedConstantEffectEnchs() {
    if (m_pReference && m_pReference->m_pBaseObject) {
        StlList* pList = &m_pReference->m_pBaseObject->m_kEquipment;
        for (ListNode* p = pList->FUN_0047e710(); p; p = pList->FUN_0047e720()) {
            EquipmentStack* pStack = p->m_pData;
            if (pStack) {
                Enchantment* pEnchantment = pStack->m_pObject->GetEnchantment();
                if (pEnchantment && pEnchantment->m_ucCastType == 3) g_pWorldController->m_pMagicInstances->FUN_00454df0(pStack->m_pItemData);
            }
        }
    }
}

struct ActiveEffectNode {
    ActiveEffectNode* m_pNext;     // +0x00
    ActiveEffectNode* m_pPrev;     // +0x04
    unsigned int m_uiSerial;       // +0x08
    unsigned char m_ucEffectIndex; // +0x0C
};

class MACTActiveEffects {
public:
    bool RemoveBySerial(unsigned int uiSerial, unsigned char ucEffectIndex);
    char m_pad00[4];
    ActiveEffectNode* m_pHead;   // +0x04
    unsigned int m_uiCount;      // +0x08
};

bool MACTActiveEffects::RemoveBySerial(unsigned int uiSerial, unsigned char ucEffectIndex) {
    if (m_uiCount) {
        for (ActiveEffectNode* p = m_pHead->m_pNext; p != m_pHead; p = p->m_pNext) {
            if (p->m_uiSerial == uiSerial && p->m_ucEffectIndex == ucEffectIndex) {
                p->m_pPrev->m_pNext = p->m_pNext;
                p->m_pNext->m_pPrev = p->m_pPrev;
                delete p;
                m_uiCount--;
                return true;
            }
        }
    }
    return false;
}
