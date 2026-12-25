// WeatherController: the sun's strength, position and glare.
#include <math.h>
#include <game/cell.h>
#include <game/data_handler.h>
#include <game/fader.h>
#include <game/global_variable.h>
#include <game/mobile.h>
#include <game/node_transform.h>
#include <game/vector3.h>
#include <game/weather_glare.h>
#include <game/world_controller.h>
#include <ni/NiNode.h>
#include <ni/NiPoint3.h>

// No parentheses: with them the compiler loads the value differently.
#define GAME_HOUR g_pWorldController->m_pGvarGameHour->m_fValue

// Rises from 0 to 1 over the sunrise and back over the sunset; the weather
// weakens it, but only down to the fMagicSunBlockedMult part.
float WeatherController::CalcSunDamageScalar() {   // 0x00440630
    float fResult = 0.0f;
    if ((!g_pDataHandler->m_pCurrentInteriorCell || g_pDataHandler->m_pCurrentInteriorCell->BehavesAsExterior()) &&
        !m_spSkyRoot->GetAppCulled()) {
        float fHour = GAME_HOUR;
        float fSun = 1.0f;
        if (fHour > m_fSunriseHour && fHour <= (m_fSunriseDuration + m_fSunriseHour)) {
            fSun = (fHour - m_fSunriseHour) / m_fSunriseDuration;
        }
        if (fHour > m_fSunsetHour && fHour <= (m_fSunsetDuration + m_fSunsetHour)) {
            fSun = 1.0f - (fHour - m_fSunsetHour) / m_fSunsetDuration;
        }
        if (fHour > m_fSunriseDuration + m_fSunriseHour && fHour <= m_fSunsetHour) fSun = 1.0f;
        if (fHour > m_fSunsetDuration + m_fSunsetHour || fHour <= m_fSunriseHour) fSun = 0.0f;
        fResult = fSun * GetGlareView(this);
        if (g_pWorldController->GetFloatGameSetting(GMST_fMagicSunBlockedMult) * fSun >= fResult) {
            fResult = g_pWorldController->GetFloatGameSetting(GMST_fMagicSunBlockedMult) * fSun;
        }
        if (fResult > 1.0f) return 1.0f;
        if (fResult < 0.0f) return 0.0f;
    }
    return fResult;
}

// NiPoint3 with an assignment the compiler inlines here. Working name.
struct SunPoint {
    SunPoint(float fX, float fY, float fZ) { x = fX; y = fY; z = fZ; }
    SunPoint& operator=(const SunPoint& kPoint) {
        x = kPoint.x;
        y = kPoint.y;
        z = kPoint.z;
        return *this;
    }
    float x;
    float y;
    float z;
};

struct GlareFader : public Fader {
    void SetColor(Vector3 kColor, int iUnknown);   // 0x0040a230: working name
};

static inline float AbsoluteValue(float f) { return (float)fabs(f); }
static inline void SetEntry(NiMatrix3& kMatrix, int iRow, int iColumn, float f) { kMatrix.m_pEntry[iRow][iColumn] = f; }

#define NIGHT_START (m_fSunsetDuration + m_fSunsetHour)
#define NIGHT_LENGTH (24.0f - (NIGHT_START - m_fSunriseHour))

// The light crosses the sky by day and goes back by night.
void WeatherController::UpdateSun(float fGameHour) {   // 0x0043ff80
    float fX = 0.0f;
    NiMatrix3 kRotation(g_kIdentityMatrix);
    if (fGameHour > m_fSunriseHour && fGameHour <= NIGHT_START) {
        fX = (1.0f - (fGameHour - m_fSunriseHour) / (NIGHT_START - m_fSunriseHour) * 2.0f) * m_afSunTransitConstants[0];
    }
    if (fGameHour <= m_fSunriseHour || fGameHour > NIGHT_START) {
        if (fGameHour > m_fSunsetHour) {
            fX = ((fGameHour - NIGHT_START) / NIGHT_LENGTH * 2.0f - 1.0f) * m_afSunTransitConstants[0];
        } else {
            fX = ((24.0f - NIGHT_START + fGameHour) / NIGHT_LENGTH * 2.0f - 1.0f) * m_afSunTransitConstants[0];
        }
    }
    SetEntry(kRotation, 0, 0, fX);
    SetEntry(kRotation, 1, 0, m_afSunTransitConstants[1]);
    SetEntry(kRotation, 2, 0, m_afSunTransitConstants[2]);
    ((NodeTransform*)m_pSkyLight)->SetLocalRotation(kRotation);
    ((NiAVObject*)m_pSkyLight)->Update(0.0f, false, true);
    // The sun stands against the light's direction, highest in the middle.
    *(SunPoint*)&NODE_TRANSFORM(m_pSunVis)->m_kLocalPosition =
        SunPoint(-fX, -m_afSunTransitConstants[1], -AbsoluteValue(fX) + AbsoluteValue(m_afSunTransitConstants[0]));
    m_pSunVis->Update(0.0f, false, true);

    if (!g_pWorldController->GetMobilePlayer() || !g_pWorldController->GetMobilePlayer()->GetAnimationController()) return;
    float fGlare = GetSunViewAngle();
    float fHour = GAME_HOUR;
    if (fGlare > m_fSunglareFaderAngleMax) fGlare = 0.0f;
    else fGlare = 1.0f - fGlare / m_fSunglareFaderAngleMax;
    fGlare *= GetSunGlareFade(fHour);
    fGlare *= GetGlareView(this);
    fGlare *= m_fSmoothedSunglareVis;
    if (fGlare > 0.0f) {
        if (!g_pWorldController->m_pSunglareFader->m_bActive) g_pWorldController->m_pSunglareFader->Activate();
        ((GlareFader*)g_pWorldController->GetSunglareFader())->SetColor(*(NiPoint3*)&m_kSunglareFaderColor, 1);
        g_pWorldController->m_pSunglareFader->UpdateMaterialProperty(fGlare);
    } else if (g_pWorldController->m_pSunglareFader->m_bActive) {
        g_pWorldController->m_pSunglareFader->Deactivate();
    }
}
