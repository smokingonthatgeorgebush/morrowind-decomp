// The Reference constructor and the Enchantment destructor.
#include <string.h>
#include <mw/common.h>
#include <ni/NiRefObject.h>

class NiNode : public NiRefObject {
};

// The base of Reference (constructor 0x004f0be0; working name).
class ReferenceBase {
public:
    ReferenceBase();
    virtual ~ReferenceBase();
    void FUN_004eed40(int iUnknown);
    int m_iObjectType;           // +0x04
    char m_pad08[0x24 - 8];
    NiPointer<NiNode> m_spSceneNode;   // +0x24
};

class Reference : public ReferenceBase {
public:
    Reference();
    float m_afOrientation[3];    // +0x28
    float m_afPosition[3];       // +0x34 (+0x38 ...)
    int m_i40;                   // +0x40
    void* m_pAttachments;        // +0x44
    int m_i48;                   // +0x48
    int m_i4C;                   // +0x4C
};

Reference::Reference() {
    memset(m_afOrientation, 0, 0x1C);
    m_pAttachments = 0;
    m_iObjectType = 0x52464552;   // REFR
    m_i48 = 0;
    m_i4C = 0;
    m_spSceneNode = 0;
    FUN_004eed40(1);
}

extern char DAT_007c6180[];   // an empty string
void TES3_SetStringSlot(char** ppcSlot, const char* pcValue);

// The common base of the object classes (destructor 0x004f0ca0; working name).
class Object {
public:
    virtual ~Object();
    char m_pad04[0x28 - 4];
};

class Enchantment : public Object {
public:
    virtual ~Enchantment();
    char* m_pcId;   // +0x28
};

Enchantment::~Enchantment() {
    char szEmpty[32];
    strcpy(szEmpty, DAT_007c6180);
    TES3_SetStringSlot(&m_pcId, szEmpty);
}
