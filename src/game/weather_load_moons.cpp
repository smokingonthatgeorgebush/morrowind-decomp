// WeatherController::LoadMoons: both moons, from the [Moons] section of
// Morrowind.ini with the settings the game shipped with as defaults.
#include <windows.h>
#include <stdio.h>
#include <stdlib.h>
#include <game/debug.h>
#include <game/string_buffer.h>
#include <game/weather_controller.h>
#include <ni/NiNode.h>

int ResolveAssetPath(const char* pcPath, char* pcResolved);   // 0x0047a960
extern WeatherColor g_kMoonScriptColor;   // 0x007c7b30: what TurnMoonRed colours the moon; working name

// Into the buffer pcValue.
#define READ_SETTING(pcKey, pcDefault) \
    GetPrivateProfileStringA("Moons", pcKey, pcDefault, pcValue, 0x200, ".\\Morrowind.ini")

void WeatherController::LoadMoons() {   // 0x0043ce50
    char* pcValue = g_kThreadSafeStringBuffer.Get();
    READ_SETTING("Script Color", "255,20,20");
    sscanf(pcValue, "%f,%f,%f", &g_kMoonScriptColor.r, &g_kMoonScriptColor.g, &g_kMoonScriptColor.b);
    g_kMoonScriptColor *= 1.0f / 255.0f;

    float fSize, fAxisOffset, fSpeed, fDailyIncrement, fFadeStartAngle, fFadeEndAngle, fShadowEarlyFadeAngle;
    int iFadeInStart, iFadeInFinish, iFadeOutStart, iFadeOutFinish;
    READ_SETTING("Masser Size", "150");
    fSize = atof(pcValue);
    READ_SETTING("Masser Fade In Start", "17");
    iFadeInStart = atoi(pcValue);
    READ_SETTING("Masser Fade In Finish", "18");
    iFadeInFinish = atoi(pcValue);
    READ_SETTING("Masser Fade Out Start", "6");
    iFadeOutStart = atoi(pcValue);
    READ_SETTING("Masser Fade Out Finish", "8");
    iFadeOutFinish = atoi(pcValue);
    READ_SETTING("Masser Axis Offset", "35");
    fAxisOffset = (float)atof(pcValue) * -1.0f;
    READ_SETTING("Masser Speed", "1.02");
    fSpeed = atof(pcValue);
    READ_SETTING("Masser Daily Increment", "1");
    fDailyIncrement = atof(pcValue);
    READ_SETTING("Masser Fade Start Angle", "10");
    fFadeStartAngle = atof(pcValue);
    READ_SETTING("Masser Fade End Angle", "5");
    fFadeEndAngle = atof(pcValue);
    READ_SETTING("Masser Moon Shadow Early Fade Angle", "0.5");
    fShadowEarlyFadeAngle = atof(pcValue);
    if (fShadowEarlyFadeAngle < 0.0f) fShadowEarlyFadeAngle = 0.0f;
    if (!ResolveAssetPath("Textures\\tx_masser_full.tga", pcValue)) {
        ReportError("Masser texture (tx_masser_full.tga) not found.");
    }
    m_pMoonMasser = new Moon("Textures\\tx_masser", fSize, iFadeInStart, iFadeInFinish, iFadeOutStart, iFadeOutFinish, fAxisOffset, 0,
                            fSpeed, fDailyIncrement, fFadeStartAngle, fFadeEndAngle, fShadowEarlyFadeAngle, this);
    m_spSkyRoot->AttachChild(m_pMoonMasser->m_spRoot, true);

    READ_SETTING("Secunda Size", "50");
    fSize = atof(pcValue);
    READ_SETTING("Secunda Fade In Start", "14");
    iFadeInStart = atoi(pcValue);
    READ_SETTING("Secunda Fade In Finish", "16");
    iFadeInFinish = atoi(pcValue);
    READ_SETTING("Secunda Fade Out Start", "6");
    iFadeOutStart = atoi(pcValue);
    READ_SETTING("Secunda Fade Out Finish", "9");
    iFadeOutFinish = atoi(pcValue);
    READ_SETTING("Secunda Axis Offset", "50");
    fAxisOffset = (float)atof(pcValue) * -1.0f;
    READ_SETTING("Secunda Speed", "1.3");
    fSpeed = atof(pcValue);
    READ_SETTING("Secunda Daily Increment", "1.2");
    fDailyIncrement = atof(pcValue);
    READ_SETTING("Secunda Fade Start Angle", "10");
    fFadeStartAngle = atof(pcValue);
    READ_SETTING("Secunda Fade End Angle", "5");
    fFadeEndAngle = atof(pcValue);
    READ_SETTING("Secunda Moon Shadow Early Fade Angle", "0.5");
    fShadowEarlyFadeAngle = atof(pcValue);
    if (fShadowEarlyFadeAngle < 0.0f) fShadowEarlyFadeAngle = 0.0f;
    if (!ResolveAssetPath("Textures\\tx_secunda_full.tga", pcValue)) {
        ReportError("Secunda texture (tx_secunda_full.tga) not found.");
    }
    m_pMoonSecunda = new Moon("Textures\\tx_secunda", fSize, iFadeInStart, iFadeInFinish, iFadeOutStart, iFadeOutFinish, fAxisOffset, 1,
                            fSpeed, fDailyIncrement, fFadeStartAngle, fFadeEndAngle, fShadowEarlyFadeAngle, this);
    m_spSkyRoot->AttachChild(m_pMoonSecunda->m_spRoot, true);
}
