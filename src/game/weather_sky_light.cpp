// WeatherController::CreateSkyLight: the directional light of sun and moons.
#include <game/data_handler.h>
#include <game/weather_controller.h>
#include <game/world_controller.h>
#include <ni/NiNode.h>

// The parts of NiDirectionalLight used here (working declaration; NetImmerse's
// own headers do not cover it yet).
class SkyLight : public NiRefObject {
public:
    SkyLight();                                     // 0x006d73f0
    void SetName(const char* pcName);               // 0x006ea1a0: NiObjectNET's
    void AttachAffectedNode(NiNode* pNode);         // 0x006f3790: NiDynamicEffect's
    void SetAmbientColor(const WeatherColor& kColor) {
        m_kAmbient = kColor;
        ++m_uiRevision;
    }
    void SetDiffuseColor(const WeatherColor& kColor) {
        m_kDiffuse = kColor;
        ++m_uiRevision;
    }

    char m_pad08[0x9C - 0x8];
    unsigned int m_uiRevision;                      // +0x9C
    char m_padA0[0xAC - 0xA0];
    WeatherColor m_kAmbient;                        // +0xAC
    WeatherColor m_kDiffuse;                        // +0xB8
    char m_padC4[0xDC - 0xC4];
};
MW_ASSERT_SIZE(SkyLight, 0xDC);

void WeatherController::CreateSkyLight() {   // 0x0043bb50
    NiPointer<SkyLight>& spSkyLight = *(NiPointer<SkyLight>*)&m_pSkyLight;
    spSkyLight = new SkyLight;
    spSkyLight->SetName("sky directionalLight");
    spSkyLight->SetDiffuseColor(GetSunDayColor());
    spSkyLight->SetAmbientColor(GetAmbientDayColor());
    spSkyLight->AttachAffectedNode((NiNode*)g_pWorldController->m_kWorldCamera.m_spRoot->GetObjectByName("worldRoot"));
    spSkyLight->AttachAffectedNode(g_pWorldController->m_kArmCamera.m_spRoot);
}
