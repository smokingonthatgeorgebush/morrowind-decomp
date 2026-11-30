// TES3 Armor and Clothing: names of their equipment slots.
#include <mw/common.h>

extern const char* DAT_007944f8[];   // armor slot names
extern const char* DAT_00794524[];   // clothing slot names

class Armor {
public:
    const char* GetSlotName();
    char m_pad000[0xA8];
    int m_iSlot;   // +0xA8
};

const char* Armor::GetSlotName() { return DAT_007944f8[m_iSlot]; }

class Clothing {
public:
    const char* GetSlotName();
    char m_pad000[0xA8];
    signed char m_cSlot;   // +0xA8
};

const char* Clothing::GetSlotName() { return DAT_00794524[m_cSlot]; }
