// Destructors of item classes. The class names follow the alphabetical order
// of Bethesda's source files in the binary (Activator, Apparatus, Armor, ...,
// Ingredient, Lockpick, Misc, Probe, RepairTool, Static), so they are
// inferred, not attested.
#include <stdlib.h>
#include <mw/common.h>

// TES3's linked list; its destructor is 0x0047e280.
class StlList {
public:
    virtual ~StlList();
    char m_pad04[0x14 - 4];
};

// The base of the item classes and Static (destructor 0x004eef50).
class PhysicalObject {
public:
    virtual ~PhysicalObject();
    bool GetSharedStrings() { return (m_uiFlags >> 3) & 1; }
    int m_iObjectType;        // +0x04
    unsigned int m_uiFlags;   // +0x08: bit 3 = strings owned elsewhere
    char m_pad0C[0x30 - 0xC];
};

class Apparatus : public PhysicalObject {
public:
    virtual ~Apparatus();
    StlList m_kStolenList;    // +0x30
    char m_pad44[0x84 - 0x44];
    char* m_pcScript;         // +0x84
};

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
    virtual ~Lockpick();
    StlList m_kStolenList;    // +0x30
    char m_pad44[0x64 - 0x44];
    char* m_pcScript;         // +0x64
};

Lockpick::~Lockpick() {
    if (!GetSharedStrings() && m_pcScript) free(m_pcScript);
}

class Probe : public PhysicalObject {
public:
    virtual ~Probe();
    StlList m_kStolenList;    // +0x30
    char m_pad44[0x64 - 0x44];
    char* m_pcScript;         // +0x64
};

Probe::~Probe() {
    if (!GetSharedStrings() && m_pcScript) free(m_pcScript);
}

class RepairTool : public PhysicalObject {
public:
    virtual ~RepairTool();
    StlList m_kStolenList;    // +0x30
    char m_pad44[0x64 - 0x44];
    char* m_pcScript;         // +0x64
};

RepairTool::~RepairTool() {
    if (!GetSharedStrings() && m_pcScript) free(m_pcScript);
}

void TES3_SetStringSlot(char** ppcSlot, const char* pcValue);

class Misc : public PhysicalObject {
public:
    virtual ~Misc();
    StlList m_kStolenList;    // +0x30
    char* m_pcName;           // +0x44
    char* m_pcScript;         // +0x48
    char* m_pcModel;          // +0x4C
    char* m_pcIcon;           // +0x50
};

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
    virtual ~SceneObject();
    bool GetSharedStrings() { return (m_uiFlags >> 3) & 1; }
    int m_iObjectType;        // +0x04
    unsigned int m_uiFlags;   // +0x08
    char m_pad0C[0x34 - 0xC];
};

class Door : public SceneObject {
public:
    virtual ~Door();
    char m_pad34[0x74 - 0x34];
    char* m_pcScript;         // +0x74
};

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
