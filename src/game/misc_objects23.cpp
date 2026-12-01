// The Enchantment constructor and destructor.
#include <string.h>
#include <mw/common.h>
#include <ni/NiRefObject.h>

class NiNode : public NiRefObject {
};

// The common base of the object classes (constructor 0x004f0be0, destructor
// 0x004f0ca0; working name).
class Object {
public:
    Object();
    virtual ~Object();
    void FUN_004eed40(int iUnknown);
    int m_iObjectType;           // +0x04
    char m_pad08[0x24 - 8];
    NiPointer<NiNode> m_spSceneNode;   // +0x24
};

extern char DAT_007c6180[];   // an empty string
void TES3_SetStringSlot(char** ppcSlot, const char* pcValue);

struct Effect {
    Effect() {
        m_sEffectID = -1;
        m_cSkill = -1;
        m_cAttribute = -1;
        m_cRange = -1;
        m_iArea = 0;
        m_iDuration = 0;
        m_iMin = 0;
        m_iMax = 0;
    }
    short m_sEffectID;        // +0x00
    signed char m_cSkill;     // +0x02
    signed char m_cAttribute; // +0x03
    signed char m_cRange;     // +0x04
    int m_iArea;              // +0x08
    int m_iDuration;          // +0x0C
    int m_iMin;               // +0x10
    int m_iMax;               // +0x14
};

class Enchantment : public Object {
public:
    Enchantment();
    virtual ~Enchantment();
    char* m_pcId;                 // +0x28
    int m_iCastType;              // +0x2C
    int m_iChargeCost;            // +0x30
    Effect m_aEffects[8];         // +0x34
    unsigned short m_usFlags;     // +0xF4
    char m_padF6[2];
};

Enchantment::Enchantment() {
    m_pcId = 0;
    char szEmpty[32];
    strcpy(szEmpty, DAT_007c6180);
    TES3_SetStringSlot(&m_pcId, szEmpty);
    memset(&m_iCastType, 0, 0xCC);
    m_usFlags |= 1;
    for (int i = 0; i < 8; i++) m_aEffects[i].m_sEffectID = -1;
    m_iObjectType = 0x48434E45;   // ENCH
}

Enchantment::~Enchantment() {
    char szEmpty[32];
    strcpy(szEmpty, DAT_007c6180);
    TES3_SetStringSlot(&m_pcId, szEmpty);
}
