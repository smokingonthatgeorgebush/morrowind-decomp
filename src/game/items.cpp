// Constructors and destructors of item classes. The class names follow the alphabetical order
// of Bethesda's source files in the binary (Activator, Apparatus, Armor, ...,
// Ingredient, Lockpick, Misc, Probe, RepairTool, Static), so they are
// inferred, not attested.
#include <stdlib.h>
#include <string.h>
#include <mw/common.h>

// TES3's linked list; its destructor is 0x0047e280.
class StlList {
public:
    StlList();            // 0x0047e1e0
    virtual ~StlList();
    char m_pad04[0x14 - 4];
};

// The base of the item classes and Static (destructor 0x004eef50).
class PhysicalObject {
public:
    PhysicalObject();     // 0x004eee80
    virtual ~PhysicalObject();
    void FUN_004eed40(int iUnknown);
    bool GetSharedStrings() { return (m_uiFlags >> 3) & 1; }
    int m_iObjectType;        // +0x04
    unsigned int m_uiFlags;   // +0x08: bit 3 = strings owned elsewhere
    char m_pad0C[0x30 - 0xC];
};

struct ItemData16 {
    int m_ai[4];
};

class Apparatus : public PhysicalObject {
public:
    Apparatus();
    virtual ~Apparatus();
    StlList m_kStolenList;    // +0x30
    char m_szName[32];        // +0x44
    char m_szModel[32];       // +0x64
    char* m_pcScript;         // +0x84
    char m_szIcon[32];        // +0x88
    ItemData16 m_kData;       // +0xA8
};

Apparatus::Apparatus() {
    memset(m_szName, 0, sizeof(m_szName));
    memset(m_szModel, 0, sizeof(m_szModel));
    memset(m_szIcon, 0, sizeof(m_szIcon));
    memset(&m_kData, 0, sizeof(m_kData));
    m_pcScript = 0;
    m_iObjectType = 0x41505041;   // APPA
    FUN_004eed40(1);
}

Apparatus::~Apparatus() {
    if (!GetSharedStrings() && m_pcScript) free(m_pcScript);
}

class Ingredient : public PhysicalObject {
public:
    virtual ~Ingredient();
    StlList m_kStolenList;    // +0x30
    char m_pad44[0x84 - 0x44];
    char* m_pcScript;         // +0x84
};

Ingredient::~Ingredient() {
    if (!GetSharedStrings() && m_pcScript) free(m_pcScript);
}

class Lockpick : public PhysicalObject {
public:
    Lockpick();
    virtual ~Lockpick();
    StlList m_kStolenList;    // +0x30
    char m_szName[32];        // +0x44
    char* m_pcScript;         // +0x64
    char m_szModel[32];       // +0x68
    char m_szIcon[32];        // +0x88
    ItemData16 m_kData;       // +0xA8
};

Lockpick::Lockpick() {
    memset(m_szModel, 0, sizeof(m_szModel));
    memset(m_szName, 0, sizeof(m_szName));
    memset(m_szIcon, 0, sizeof(m_szIcon));
    m_pcScript = 0;
    memset(&m_kData, 0, sizeof(m_kData));
    m_iObjectType = 0x4B434F4C;   // LOCK
    FUN_004eed40(1);
}

Lockpick::~Lockpick() {
    if (!GetSharedStrings() && m_pcScript) free(m_pcScript);
}

class Probe : public PhysicalObject {
public:
    Probe();
    virtual ~Probe();
    StlList m_kStolenList;    // +0x30
    char m_szName[32];        // +0x44
    char* m_pcScript;         // +0x64
    char m_szModel[32];       // +0x68
    char m_szIcon[32];        // +0x88
    ItemData16 m_kData;       // +0xA8
};

Probe::Probe() {
    memset(m_szModel, 0, sizeof(m_szModel));
    memset(m_szName, 0, sizeof(m_szName));
    memset(m_szIcon, 0, sizeof(m_szIcon));
    m_pcScript = 0;
    memset(&m_kData, 0, sizeof(m_kData));
    m_iObjectType = 0x424F5250;   // PROB
    FUN_004eed40(1);
}

Probe::~Probe() {
    if (!GetSharedStrings() && m_pcScript) free(m_pcScript);
}

class RepairTool : public PhysicalObject {
public:
    RepairTool();
    virtual ~RepairTool();
    StlList m_kStolenList;    // +0x30
    char m_szName[32];        // +0x44
    char* m_pcScript;         // +0x64
    char m_szModel[32];       // +0x68
    char m_szIcon[32];        // +0x88
    ItemData16 m_kData;       // +0xA8
};

RepairTool::RepairTool() {
    memset(m_szModel, 0, sizeof(m_szModel));
    memset(m_szName, 0, sizeof(m_szName));
    memset(m_szIcon, 0, sizeof(m_szIcon));
    m_pcScript = 0;
    memset(&m_kData, 0, sizeof(m_kData));
    m_iObjectType = 0x41504552;   // REPA
    FUN_004eed40(1);
}

RepairTool::~RepairTool() {
    if (!GetSharedStrings() && m_pcScript) free(m_pcScript);
}

void TES3_SetStringSlot(char** ppcSlot, const char* pcValue);

struct ItemData12 {
    int m_ai[3];
};
struct ItemData20 {
    int m_ai[5];
};

class Misc : public PhysicalObject {
public:
    Misc();
    virtual ~Misc();
    StlList m_kStolenList;    // +0x30
    char* m_pcName;           // +0x44
    char* m_pcScript;         // +0x48
    char* m_pcModel;          // +0x4C
    char* m_pcIcon;           // +0x50
    ItemData12 m_kData;       // +0x54
};

Misc::Misc() {
    m_pcModel = 0;
    m_pcName = 0;
    m_pcScript = 0;
    m_pcIcon = 0;
    TES3_SetStringSlot(&m_pcModel, 0);
    TES3_SetStringSlot(&m_pcName, 0);
    m_pcScript = 0;
    TES3_SetStringSlot(&m_pcIcon, 0);
    memset(&m_kData, 0, sizeof(m_kData));
    m_iObjectType = 0x4353494D;   // MISC
    FUN_004eed40(1);
}

Misc::~Misc() {
    TES3_SetStringSlot(&m_pcModel, 0);
    TES3_SetStringSlot(&m_pcName, 0);
    TES3_SetStringSlot(&m_pcIcon, 0);
    if (!GetSharedStrings() && m_pcScript) free(m_pcScript);
}

class Alchemy : public PhysicalObject {
public:
    virtual ~Alchemy();
    StlList m_kStolenList;    // +0x30
    char* m_pcName;           // +0x44
    char* m_pcScript;         // +0x48
    char* m_pcModel;          // +0x4C
    char* m_pcIcon;           // +0x50
};

Alchemy::~Alchemy() {
    TES3_SetStringSlot(&m_pcName, 0);
    TES3_SetStringSlot(&m_pcModel, 0);
    TES3_SetStringSlot(&m_pcIcon, 0);
    if (!GetSharedStrings() && m_pcScript) free(m_pcScript);
}

// The base of Activator, Container, Door, Light and the leveled lists
// (destructor 0x004f0140; working name, as in misc_objects21.cpp).
class SceneObject {
public:
    SceneObject();        // 0x004f0070
    virtual ~SceneObject();
    void FUN_004eed40(int iUnknown);
    bool GetSharedStrings() { return (m_uiFlags >> 3) & 1; }
    int m_iObjectType;        // +0x04
    unsigned int m_uiFlags;   // +0x08
    char m_pad0C[0x34 - 0xC];
};

extern const char* DAT_007c952c;   // the door animation group list's name

class Door : public SceneObject {
public:
    Door();
    virtual ~Door();
    char m_szName[32];        // +0x34
    char m_szModel[32];       // +0x54
    char* m_pcScript;         // +0x74
    void* m_pOpenSound;       // +0x78
    void* m_pCloseSound;      // +0x7C
};

Door::Door() {
    memset(m_szModel, 0, sizeof(m_szModel));
    memset(m_szName, 0, sizeof(m_szName));
    m_pcScript = 0;
    DAT_007c952c = "objDOOR animGroup List";
    m_pOpenSound = 0;
    m_pCloseSound = 0;
    m_iObjectType = 0x524F4F44;   // DOOR
    FUN_004eed40(1);
}

Door::~Door() {
    if (!GetSharedStrings() && m_pcScript) free(m_pcScript);
}

class Light : public SceneObject {
public:
    virtual ~Light();
    StlList m_kStolenList;    // +0x34
    char* m_pcName;           // +0x48
    char* m_pcScript;         // +0x4C
    char* m_pcModel;          // +0x50
    char* m_pcIcon;           // +0x54
    char m_pad58[0x70 - 0x58];
    char* m_pcSound;          // +0x70
};

Light::~Light() {
    TES3_SetStringSlot(&m_pcModel, 0);
    TES3_SetStringSlot(&m_pcName, 0);
    TES3_SetStringSlot(&m_pcIcon, 0);
    if (!GetSharedStrings()) {
        free(m_pcScript);
        free(m_pcSound);
    }
}

// Body parts of armour and clothing: ids (heap strings) until resolved.
struct WearablePart {
    signed char m_cPart;   // +0x00
    char m_pad01[3];
    char* m_pcMale;        // +0x04
    char* m_pcFemale;      // +0x08
};

class Armor : public PhysicalObject {
public:
    virtual ~Armor();
    StlList m_kStolenList;    // +0x30
    char* m_pcName;           // +0x44
    char* m_pcModel;          // +0x48
    char* m_pcScript;         // +0x4C
    char* m_pcIcon;           // +0x50
    WearablePart m_aParts[7]; // +0x54
    char m_padA8[0xC0 - 0xA8];
    char* m_pcEnchantment;    // +0xC0
};

Armor::~Armor() {
    if (!GetSharedStrings()) {
        if (m_pcEnchantment) free(m_pcEnchantment);
        for (int i = 0; i < 7; i++) {
            if (m_aParts[i].m_pcMale) free(m_aParts[i].m_pcMale);
            m_aParts[i].m_pcMale = 0;
            if (m_aParts[i].m_pcFemale) free(m_aParts[i].m_pcFemale);
            m_aParts[i].m_pcFemale = 0;
        }
    }
    TES3_SetStringSlot(&m_pcModel, 0);
    TES3_SetStringSlot(&m_pcName, 0);
    TES3_SetStringSlot(&m_pcIcon, 0);
    if (!GetSharedStrings() && m_pcScript) free(m_pcScript);
}

class Clothing : public PhysicalObject {
public:
    virtual ~Clothing();
    StlList m_kStolenList;    // +0x30
    char* m_pcName;           // +0x44
    char* m_pcScript;         // +0x48
    char* m_pcModel;          // +0x4C
    char* m_pcIcon;           // +0x50
    WearablePart m_aParts[7]; // +0x54
    char m_padA8[0xB4 - 0xA8];
    char* m_pcEnchantment;    // +0xB4
};

Clothing::~Clothing() {
    if (!GetSharedStrings()) {
        if (m_pcEnchantment) free(m_pcEnchantment);
        for (int i = 0; i < 7; i++) {
            if (m_aParts[i].m_pcMale) free(m_aParts[i].m_pcMale);
            m_aParts[i].m_pcMale = 0;
            if (m_aParts[i].m_pcFemale) free(m_aParts[i].m_pcFemale);
            m_aParts[i].m_pcFemale = 0;
        }
    }
    TES3_SetStringSlot(&m_pcModel, 0);
    TES3_SetStringSlot(&m_pcName, 0);
    TES3_SetStringSlot(&m_pcIcon, 0);
    if (!GetSharedStrings() && m_pcScript) free(m_pcScript);
}

extern char* DAT_007ca44c;   // the text of the book being read

class Book : public PhysicalObject {
public:
    Book();
    virtual ~Book();
    StlList m_kStolenList;    // +0x30
    char* m_pcName;           // +0x44
    char* m_pcScript;         // +0x48
    char* m_pcModel;          // +0x4C
    char* m_pcIcon;           // +0x50
    ItemData20 m_kData;       // +0x54
    char* m_pcEnchantment;    // +0x68
};

Book::Book() {
    m_pcModel = 0;
    m_pcName = 0;
    m_pcScript = 0;
    m_pcIcon = 0;
    TES3_SetStringSlot(&m_pcModel, 0);
    TES3_SetStringSlot(&m_pcName, 0);
    m_pcScript = 0;
    TES3_SetStringSlot(&m_pcIcon, 0);
    memset(&m_kData, 0, sizeof(m_kData));
    delete DAT_007ca44c;
    DAT_007ca44c = 0;
    m_iObjectType = 0x4B4F4F42;   // BOOK
    m_pcEnchantment = 0;
    FUN_004eed40(1);
}

Book::~Book() {
    delete DAT_007ca44c;
    DAT_007ca44c = 0;
    if (!GetSharedStrings() && m_pcEnchantment) free(m_pcEnchantment);
    TES3_SetStringSlot(&m_pcModel, 0);
    TES3_SetStringSlot(&m_pcName, 0);
    TES3_SetStringSlot(&m_pcIcon, 0);
    if (!GetSharedStrings() && m_pcScript) free(m_pcScript);
}

struct LeveledEntry {
    void* m_pObject;
    unsigned short m_usLevel;
};
class LeveledList {
public:
    struct Node {
        char m_pad00[8];
        LeveledEntry* m_pData;   // +0x08
    };
    virtual ~LeveledList();
    Node* FUN_0047e710();           // first
    Node* FUN_0047e720();           // next
    void FUN_0047e610(Node* pNode); // remove
    unsigned int m_uiCount;         // +0x04
};

class LeveledCreature : public SceneObject {
public:
    virtual ~LeveledCreature();
    LeveledList* m_pEntries;   // +0x34
};

LeveledCreature::~LeveledCreature() {
    if (GetSharedStrings()) {
        if (m_pEntries->m_uiCount) {
            for (LeveledList::Node* p = m_pEntries->FUN_0047e710(); p; p = m_pEntries->FUN_0047e720()) {
                delete p->m_pData;
                m_pEntries->FUN_0047e610(p);
            }
        }
    } else {
        void* p = m_pEntries;
        free(p);
        m_pEntries = 0;
    }
    delete m_pEntries;
}
