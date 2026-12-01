// The sky.
#include <mw/common.h>
#include <ni/NiRefObject.h>
#include <game/data_handler.h>
#include <game/water_controller.h>

#define MW_VSLOT(n) virtual void V##n();
class NiAVObject {
public:
    MW_VSLOT(00) MW_VSLOT(01) MW_VSLOT(02) MW_VSLOT(03) MW_VSLOT(04) MW_VSLOT(05) MW_VSLOT(06) MW_VSLOT(07)
    MW_VSLOT(08) MW_VSLOT(09) MW_VSLOT(10) MW_VSLOT(11) MW_VSLOT(12) MW_VSLOT(13) MW_VSLOT(14) MW_VSLOT(15)
    MW_VSLOT(16) MW_VSLOT(17) MW_VSLOT(18) MW_VSLOT(19)
    virtual void SetAppCulled(bool bCulled);   // vtable +0x50
};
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
    if (g_pDataHandler && g_pDataHandler->m_pWaterController) g_pDataHandler->m_pWaterController->FUN_0051dab0(0);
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

