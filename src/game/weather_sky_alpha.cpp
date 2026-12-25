// WeatherController: fading the night sky and the clouds by their vertices.
#include <math.h>
#include <game/sky_shape.h>
#include <game/util.h>
#include <game/weather_controller.h>

#define CLAMP_ALPHA(fAlpha)      \
    if (fAlpha < 0.0f) {         \
        fAlpha = 0.0f;           \
    } else if (fAlpha > 1.0f) {  \
        fAlpha = 1.0f;           \
    }

// The first four decimals, to compare a colour that went through bytes. No
// outer parentheses: with them the compiler orders the stores differently.
#define ROUND_COLOR(fColor) (float)floor(fColor * 10000.0f)

// Vertices of the grey 245, 245, 245 stay invisible.
#define HIDDEN_GREY (245.0f / 255.0f)

void WeatherController::SetNightSkyAlpha(SkyShape* pShape, float fAlpha) {   // 0x0043d5f0
    SkyVertexColor* pColor = pShape->m_pData->m_pColors;
    float fHidden = ROUND_COLOR(0.96078432f);   // HIDDEN_GREY, as a float
    CLAMP_ALPHA(fAlpha);
    int iCount = pShape->m_pData->m_usVertices;
    for (int i = 0; i < iCount; ++i) {
        float fRed = ROUND_COLOR(pColor->GetRed());
        float fGreen = ROUND_COLOR(pColor->GetGreen());
        float fBlue = ROUND_COLOR(pColor->GetBlue());
        if (fRed == fHidden && fGreen == fHidden && fBlue == fHidden) {
            pColor->SetRed(HIDDEN_GREY);
            pColor->SetGreen(HIDDEN_GREY);
            pColor->SetBlue(HIDDEN_GREY);
            pColor->SetAlpha(0.0f);
        } else {
            pColor->SetAlpha(fAlpha);
        }
        ++pColor;
    }
    pShape->Slot3C();
    pShape->m_pData->MarkAsChanged();
}

// White, with an alpha of 0 to 255.
#define WHITE(fAlpha) \
    ((((((FloatToInt(fAlpha) << 8) | FloatToInt(255.0f)) << 8) | FloatToInt(255.0f)) << 8) | FloatToInt(255.0f))

// The cloud dome has a vertex at the top and four rings of 16. The clouds
// thin out towards the horizon: the third ring has a quarter of the alpha and
// the last none.
void WeatherController::SetCloudLayerAlpha(SkyShape* pShape, float fAlpha) {   // 0x0043d400
    SkyVertexColor* pColors = pShape->m_pData->m_pColors;
    CLAMP_ALPHA(fAlpha);
    SkyVertexColor kHorizon(WHITE(0.0f));
    SkyVertexColor kLow(WHITE(63.75f));
    SkyVertexColor kHigh(WHITE(255.0f));
    kHorizon.SetAlpha(kHorizon.GetAlpha() * fAlpha);
    kLow.SetAlpha(kLow.GetAlpha() * fAlpha);
    kHigh.SetAlpha(kHigh.GetAlpha() * fAlpha);
    pColors[0] = kHigh;
    for (int i = 1; i < 17; ++i) {
        pColors[i] = kHigh;
        pColors[i + 16] = kHigh;
        pColors[i + 32] = kLow;
        pColors[i + 48] = kHorizon;
    }
    pShape->Slot3C();
    pShape->m_pData->MarkAsChanged();
}
