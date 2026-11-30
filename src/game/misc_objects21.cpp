// A mesh holder's destructor, closing the spellmaking menu, crime events
// and activators.
#include <string>
#include <stdlib.h>
#include <mw/common.h>
#include <ni/NiRefObject.h>
#include <game/ui_id.h>

class MeshHolder {
public:
    ~MeshHolder();
    void* m_pBuffer;                 // +0x00
    NiPointer<NiRefObject> m_spMesh; // +0x04
};

MeshHolder::~MeshHolder() {
    m_spMesh = 0;
    delete m_pBuffer;
}

class Element {
public:
    ~Element();
};
struct MenuState {
    char m_pad00[0x88];
    int m_i88;   // +0x88
};
class MenuController {
public:
    char m_pad00[0x10];
    MenuState* m_p10;   // +0x10
};
class WorldController {
public:
    char m_pad000[0x2E4];
    MenuController* m_pMenuController;   // +0x2E4
};
extern WorldController* g_pWorldController;
extern UI_ID g_idMenuSpellmaking;
extern UI_ID g_idMenuDialog;
Element* UI_FindMenu(UI_ID id);
void FUN_00596fa0(Element* pMenu, int iUnknown);   // save the menu's position
bool FUN_00727b50(Element* pOwner, int iEvent, int iData0, int iData1, Element* pSource);   // a "return true" event handler

bool UI_CloseSpellmakingMenu(int bClose) {
    if (bClose) {
        Element* pMenu = UI_FindMenu(g_idMenuSpellmaking);
        if (pMenu) {
            g_pWorldController->m_pMenuController->m_p10->m_i88 = 0;
            FUN_00596fa0(pMenu, 0);
            delete pMenu;
            Element* pDialog = UI_FindMenu(g_idMenuDialog);
            if (pDialog) FUN_00727b50(pDialog, 0, 0, 0, pDialog);
        }
    }
    return true;
}

class WitnessList {
public:
    virtual ~WitnessList();
    void FUN_0047e6f0();   // remove everything
};

class CrimeEvent {
public:
    ~CrimeEvent();
    char m_pad00[8];
    std::string m_strType;        // +0x08
    char m_pad18[0x34 - 0x18];
    WitnessList* m_pWitnesses;    // +0x34
};

CrimeEvent::~CrimeEvent() {
    if (m_pWitnesses) {
        m_pWitnesses->FUN_0047e6f0();
        delete m_pWitnesses;
        m_pWitnesses = 0;
    }
}

void TES3_SetStringSlot(char** ppcSlot, const char* pcValue);

// Working name. Its destructor (0x4f0140) is the base destructor of
// Activator, the leveled lists and four others; item classes and Static use
// a different one (0x4eef50). Both chain to 0x4f0ca0.
class SceneObject {
public:
    SceneObject();        // 0x004f0070
    virtual ~SceneObject();
    void FUN_004eed40(int iUnknown);
    int m_iObjectType;        // +0x04
    unsigned int m_uiFlags;   // +0x08: bit 3 = strings owned elsewhere
    bool GetSharedStrings() { return (m_uiFlags >> 3) & 1; }
    char m_pad0C[0x34 - 0xC];
};

extern const char* DAT_007c952c;   // the animation group list's name

class Activator : public SceneObject {
public:
    Activator();
    virtual ~Activator();
    char* m_pcModel;   // +0x34
    char* m_pcName;    // +0x38
    char* m_pcScript;  // +0x3C
};

Activator::Activator() {
    m_pcModel = 0;
    m_pcName = 0;
    m_pcScript = 0;
    TES3_SetStringSlot(&m_pcModel, 0);
    TES3_SetStringSlot(&m_pcName, 0);
    m_pcScript = 0;
    DAT_007c952c = "objACTI animGroup List";
    m_iObjectType = 0x49544341;   // ACTI
    FUN_004eed40(1);
}

Activator::~Activator() {
    TES3_SetStringSlot(&m_pcModel, 0);
    TES3_SetStringSlot(&m_pcName, 0);
    if (!GetSharedStrings() && m_pcScript) free(m_pcScript);
}

// The base of Container, NPC and Creature (working name; destructor 0x494be0).
class Actor : public SceneObject {
public:
    virtual ~Actor();
    char m_pad34[0x6C - 0x34];
};

class Container : public Actor {
public:
    virtual ~Container();
    char* m_pcName;    // +0x6C
    char* m_pcModel;   // +0x70
    char* m_pcScript;  // +0x74
};

Container::~Container() {
    TES3_SetStringSlot(&m_pcModel, 0);
    TES3_SetStringSlot(&m_pcName, 0);
    if (!GetSharedStrings() && m_pcScript) free(m_pcScript);
}
