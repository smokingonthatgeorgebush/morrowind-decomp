// Collision-box display, the sky and UI scene-graph updates.
#include <mw/common.h>
#include <ni/NiRefObject.h>

#define MW_VSLOT(n) virtual void V##n();
class NiAVObject {
public:
    MW_VSLOT(00) MW_VSLOT(01) MW_VSLOT(02) MW_VSLOT(03) MW_VSLOT(04) MW_VSLOT(05) MW_VSLOT(06) MW_VSLOT(07)
    MW_VSLOT(08) MW_VSLOT(09) MW_VSLOT(10) MW_VSLOT(11) MW_VSLOT(12) MW_VSLOT(13) MW_VSLOT(14) MW_VSLOT(15)
    MW_VSLOT(16) MW_VSLOT(17) MW_VSLOT(18) MW_VSLOT(19)
    virtual void SetAppCulled(bool bCulled);   // vtable +0x50
};
class NiNodeFlags {
public:
    void SetAppCulled(bool bCulled) {
        if (bCulled) m_usFlags |= 1;
        else m_usFlags &= ~1;
    }
    char m_pad00[0x14];
    unsigned short m_usFlags;   // +0x14
};

class NonDynamicData {
public:
    char m_pad0000[0xAE5C];
    NiNodeFlags* m_pCollisionBoxRoot;   // +0xAE5C
};

class Unknown51dab0 {
public:
    void FUN_0051dab0(int iUnknown);
};

class DataHandler {
public:
    void SetActorCollisionBoxesDisplay(bool bShow, bool bCull);
    void FUN_0048dd10(void* pNode);
    NonDynamicData* m_pNonDynamicData;   // +0x0000
    char m_pad0004[0x8C - 4];
    void* m_p8C;                         // +0x008C
    void* m_p90;                         // +0x0090
    char m_pad0094[0xB4DC - 0x94];
    bool m_bShowCollisionBoxes;          // +0xB4DC
    char m_padB4DD[0xB4EC - 0xB4DD];
    Unknown51dab0* m_pB4EC;              // +0xB4EC
};
extern DataHandler* g_pDataHandler;

void DataHandler::SetActorCollisionBoxesDisplay(bool bShow, bool bCull) {
    m_bShowCollisionBoxes = bShow;
    g_pDataHandler->m_pNonDynamicData->m_pCollisionBoxRoot->SetAppCulled(bCull);
    FUN_0048dd10(m_p8C);
    FUN_0048dd10(m_p90);
}

class MenuController {
public:
    char m_pad00[0x24];
    unsigned int m_uiFlags;   // +0x24
};
class WorldController {
public:
    char m_pad000[0x2E4];
    MenuController* m_pMenuController;   // +0x2E4
};
extern WorldController* g_pWorldController;

struct NiColor {
    float r, g, b;
};
class NiRenderer : public NiRefObject {
public:
    MW_VSLOT(01) MW_VSLOT(02) MW_VSLOT(03) MW_VSLOT(04) MW_VSLOT(05) MW_VSLOT(06) MW_VSLOT(07)
    MW_VSLOT(08) MW_VSLOT(09) MW_VSLOT(10) MW_VSLOT(11) MW_VSLOT(12) MW_VSLOT(13) MW_VSLOT(14) MW_VSLOT(15)
    MW_VSLOT(16) MW_VSLOT(17) MW_VSLOT(18) MW_VSLOT(19) MW_VSLOT(20) MW_VSLOT(21) MW_VSLOT(22) MW_VSLOT(23)
    MW_VSLOT(24) MW_VSLOT(25)
    virtual void SetBackgroundColor(const NiColor& kColor);   // vtable +0x68
};

class WeatherController {
public:
    void EnableSky();
    void DisableSky();
    void SetBackgroundToFog(NiPointer<NiRenderer> spRenderer);
    char m_pad00[8];
    NiAVObject* m_pSkyRoot;          // +0x08
    char m_pad0C[0x4C - 0xC];
    NiAVObject* m_pSkyNode4C;        // +0x4C
    char m_pad50[0x5C - 0x50];
    NiAVObject* m_pSkyNode5C;        // +0x5C
    NiAVObject* m_pSkyNode60;        // +0x60
    char m_pad64[0x6C - 0x64];
    NiAVObject* m_pSkyNode6C;        // +0x6C
    char m_pad70[0x9C - 0x70];
    NiColor m_kFogColor;             // +0x9C
    char m_padA8[0xD0 - 0xA8];
    float m_fSkyAlpha;               // +0xD0
};

void WeatherController::DisableSky() {
    g_pWorldController->m_pMenuController->m_uiFlags |= 0x20;
    m_pSkyNode4C->SetAppCulled(true);
    m_pSkyNode5C->SetAppCulled(true);
    m_pSkyNode60->SetAppCulled(true);
    if (g_pDataHandler && g_pDataHandler->m_pB4EC) g_pDataHandler->m_pB4EC->FUN_0051dab0(0);
    m_pSkyNode6C->SetAppCulled(true);
    m_pSkyRoot->SetAppCulled(true);
    m_fSkyAlpha = 0.0f;
}

void WeatherController::SetBackgroundToFog(NiPointer<NiRenderer> spRenderer) {
    spRenderer->SetBackgroundColor(m_kFogColor);
}

void WeatherController::EnableSky() {
    g_pWorldController->m_pMenuController->m_uiFlags &= ~0x20;
    m_pSkyNode4C->SetAppCulled(false);
    m_pSkyNode5C->SetAppCulled(false);
    m_pSkyNode60->SetAppCulled(false);
    m_pSkyNode6C->SetAppCulled(false);
    m_pSkyRoot->SetAppCulled(false);
    m_fSkyAlpha = 1.0f;
}

class Element {
public:
    void UpdateSceneGraph();
    void UpdateLayoutContent();
    void FUN_0057b880();
    void FUN_0057c3e0(int iUnknown);
    void FUN_0057d170();
    void FUN_0057dca0();
    void FUN_005837e0(Element* pElement);
    void FUN_00587050();   // update the layout
    void FUN_005871b0();
    char m_pad00[0x1C];
    Element** m_ppChildrenBegin;   // +0x1C
    Element** m_ppChildrenEnd;     // +0x20
    char m_pad24[0x75 - 0x24];
    bool m_bVisible;               // +0x75
    char m_pad76[2];
    bool m_bLayoutDirty;           // +0x78
    bool m_bFlag79;                // +0x79
    bool m_bSizeDirty;             // +0x7A
    char m_pad7B[0x7C - 0x7B];
    bool m_bContentDirty;          // +0x7C
    char m_pad7D[0x88 - 0x7D];
    void* m_p88;                   // +0x88
    char m_pad8C[0x160 - 0x8C];
    int m_iLayoutType;             // +0x160
};

void Element::UpdateSceneGraph() {
    if (m_bVisible) {
        if (m_bLayoutDirty) FUN_00587050();
        if (m_p88) FUN_005871b0();
        for (Element** pp = m_ppChildrenBegin; pp != m_ppChildrenEnd; ) (*pp++)->UpdateSceneGraph();
        m_bLayoutDirty = false;
        m_bFlag79 = false;
        m_bSizeDirty = false;
    }
}

void Element::UpdateLayoutContent() {
    int iType = m_iLayoutType;
    if (iType == (short)0x80B5) {
        FUN_0057b880();
        FUN_005837e0(this);
    } else if (iType == (short)0x80B6) {
        FUN_0057c3e0(0);
        FUN_005837e0(this);
    } else if (iType == (short)0x80B8) {
        FUN_0057dca0();
        FUN_005837e0(this);
    } else if (iType == (short)0x80B7) {
        FUN_0057d170();
        FUN_005837e0(this);
    }
    m_bContentDirty = false;
}
