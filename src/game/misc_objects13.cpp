// Mouse buttons, statics and active effects.
#include <windows.h>
#include <string.h>
#include <mw/common.h>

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
