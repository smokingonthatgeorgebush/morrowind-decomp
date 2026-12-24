// The ten weathers' constructors: each reads its section of Morrowind.ini, with
// the settings the game shipped with as defaults.
#include <windows.h>
#include <stdio.h>
#include <stdlib.h>
#include <game/string_buffer.h>
#include <game/weather_controller.h>

extern char g_szTextures[];   // 0x00775a58: "Textures"

// Into the buffer pcValue.
#define READ_SETTING(pcKey, pcDefault) \
    GetPrivateProfileStringA(SECTION, pcKey, pcDefault, pcValue, 0x200, ".\\Morrowind.ini")

#define READ_FLOAT(fSetting, pcKey, pcDefault) \
    READ_SETTING(pcKey, pcDefault);            \
    fSetting = atof(pcValue)

#define READ_STRING(acSetting, pcKey, pcDefault) \
    READ_SETTING(pcKey, pcDefault);              \
    sprintf(acSetting, "%s", pcValue)

// The file has colours as 0 to 255.
#define READ_COLOR(kColor, pcKey, pcDefault)                              \
    READ_SETTING(pcKey, pcDefault);                                       \
    sscanf(pcValue, "%f,%f,%f", &kColor.r, &kColor.g, &kColor.b);         \
    kColor *= 1.0f / 255.0f

#define READ_CLOUD_TEXTURE(pcDefault)            \
    READ_SETTING("Cloud Texture", pcDefault);    \
    sprintf(m_acCloudTexture, "%s\\%s", g_szTextures, pcValue)

#define READ_RADIUS(fRadius, pcKey, pcDefault) \
    READ_SETTING(pcKey, pcDefault);            \
    float fDiameter = atof(pcValue);           \
    fRadius = fDiameter * 0.5f

#define SECTION "Weather Clear"

WeatherClear::WeatherClear(WeatherController* pController) {   // 0x00446320
    char* pcValue = g_kThreadSafeStringBuffer.Get();
    m_iIndex = 0;
    m_pController = pController;
    m_bSoundPlaying = false;
    m_pSound = 0;

    READ_COLOR(m_kSkySunrise, "Sky Sunrise Color", "57,74,95");
    READ_COLOR(m_kSkyDay, "Sky Day Color", "115,147,189");
    READ_COLOR(m_kSkySunset, "Sky Sunset Color", "57,74,95");
    READ_COLOR(m_kSkyNight, "Sky Night Color", "000,000,000");
    READ_COLOR(m_kFogSunrise, "Fog Sunrise Color", "255,214,157");
    READ_COLOR(m_kFogDay, "Fog Day Color", "221,204,191");
    READ_COLOR(m_kFogSunset, "Fog Sunset Color", "215,122,083");
    READ_COLOR(m_kFogNight, "Fog Night Color", "018,019,020");
    READ_COLOR(m_kAmbientSunrise, "Ambient Sunrise Color", "104,111,125");
    READ_COLOR(m_kAmbientDay, "Ambient Day Color", "123,133,147");
    READ_COLOR(m_kAmbientSunset, "Ambient Sunset Color", "123,133,147");
    READ_COLOR(m_kAmbientNight, "Ambient Night Color", "085,090,102");
    READ_COLOR(m_kSunSunrise, "Sun Sunrise Color", "162,171,179");
    READ_COLOR(m_kSunDay, "Sun Day Color", "255,255,222");
    READ_COLOR(m_kSunSunset, "Sun Sunset Color", "162,171,179");
    READ_COLOR(m_kSunNight, "Sun Night Color", "069,087,135");
    READ_COLOR(m_kSunDiscSunset, "Sun Disc Sunset Color", "255,255,255");
    READ_FLOAT(m_fTransitionDelta, "Transition Delta", ".030");
    READ_FLOAT(m_fFogDepthDay, "Land Fog Day Depth", "0.75");
    READ_FLOAT(m_fFogDepthNight, "Land Fog Night Depth", "0.75");
    READ_FLOAT(m_fCloudsMaxPercent, "Clouds Maximum Percent", "1.0");
    READ_FLOAT(m_fWindSpeed, "Wind Speed", "5");
    READ_FLOAT(m_fCloudSpeed, "Cloud Speed", "0.3");
    READ_FLOAT(m_fGlareView, "Glare View", "1.00");
    m_iUnknown208 = 0;
    READ_CLOUD_TEXTURE("Tx_Sky_Clear.tga");
    READ_STRING(m_acAmbientSoundID, "Ambient Loop Sound ID", "None");
}

#undef SECTION

#define SECTION "Weather Cloudy"

WeatherCloudy::WeatherCloudy(WeatherController* pController) {   // 0x004470e0
    char* pcValue = g_kThreadSafeStringBuffer.Get();
    m_iIndex = 1;
    m_pController = pController;
    m_bSoundPlaying = false;
    m_pSound = 0;

    READ_COLOR(m_kSkySunrise, "Sky Sunrise Color", "058,073,094");
    READ_COLOR(m_kSkyDay, "Sky Day Color", "117,146,187");
    READ_COLOR(m_kSkySunset, "Sky Sunset Color", "058,073,094");
    READ_COLOR(m_kSkyNight, "Sky Night Color", "000,000,000");
    READ_COLOR(m_kFogSunrise, "Fog Sunrise Color", "255,209,149");
    READ_COLOR(m_kFogDay, "Fog Day Color", "255,204,170");
    READ_COLOR(m_kFogSunset, "Fog Sunset Color", "244,125,053");
    READ_COLOR(m_kFogNight, "Fog Night Color", "020,020,020");
    READ_COLOR(m_kAmbientSunrise, "Ambient Sunrise Color", "098,103,118");
    READ_COLOR(m_kAmbientDay, "Ambient Day Color", "118,124,143");
    READ_COLOR(m_kAmbientSunset, "Ambient Sunset Color", "098,103,118");
    READ_COLOR(m_kAmbientNight, "Ambient Night Color", "077,082,094");
    READ_COLOR(m_kSunSunrise, "Sun Sunrise Color", "159,160,171");
    READ_COLOR(m_kSunDay, "Sun Day Color", "255,244,221");
    READ_COLOR(m_kSunSunset, "Sun Sunset Color", "159,160,171");
    READ_COLOR(m_kSunNight, "Sun Night Color", "063,077,122");
    READ_COLOR(m_kSunDiscSunset, "Sun Disc Sunset Color", "255,255,255");
    READ_FLOAT(m_fTransitionDelta, "Transition Delta", ".030");
    READ_FLOAT(m_fFogDepthDay, "Land Fog Day Depth", "0.9");
    READ_FLOAT(m_fFogDepthNight, "Land Fog Night Depth", "0.9");
    READ_FLOAT(m_fCloudsMaxPercent, "Clouds Maximum Percent", "1.0");
    READ_FLOAT(m_fWindSpeed, "Wind Speed", "10");
    READ_FLOAT(m_fCloudSpeed, "Cloud Speed", "1.0");
    READ_FLOAT(m_fGlareView, "Glare View", ".85");
    READ_CLOUD_TEXTURE("Tx_Sky_Cloudy.tga");
    m_iUnknown208 = 0;
    READ_STRING(m_acAmbientSoundID, "Ambient Loop Sound ID", "None");
}

#undef SECTION

#define SECTION "Weather Foggy"

WeatherFoggy::WeatherFoggy(WeatherController* pController) {   // 0x00447f30
    char* pcValue = g_kThreadSafeStringBuffer.Get();
    m_iIndex = 2;
    m_pController = pController;
    m_bSoundPlaying = false;
    m_pSound = 0;

    READ_COLOR(m_kSkySunrise, "Sky Sunrise Color", "067,075,80");
    READ_COLOR(m_kSkyDay, "Sky Day Color", "096,103,111");
    READ_COLOR(m_kSkySunset, "Sky Sunset Color", "067,075,80");
    READ_COLOR(m_kSkyNight, "Sky Night Color", "038,048,048");
    READ_COLOR(m_kFogSunrise, "Fog Sunrise Color", "075,086,097");
    READ_COLOR(m_kFogDay, "Fog Day Color", "096,103,111");
    READ_COLOR(m_kFogSunset, "Fog Sunset Color", "099,106,114");
    READ_COLOR(m_kFogNight, "Fog Night Color", "038,048,048");
    READ_COLOR(m_kAmbientSunrise, "Ambient Sunrise Color", "095,100,105");
    READ_COLOR(m_kAmbientDay, "Ambient Day Color", "099,099,099");
    READ_COLOR(m_kAmbientSunset, "Ambient Sunset Color", "095,100,105");
    READ_COLOR(m_kAmbientNight, "Ambient Night Color", "090,101,111");
    READ_COLOR(m_kSunSunrise, "Sun Sunrise Color", "106,112,117");
    READ_COLOR(m_kSunDay, "Sun Day Color", "110,110,110");
    READ_COLOR(m_kSunSunset, "Sun Sunset Color", "106,112,117");
    READ_COLOR(m_kSunNight, "Sun Night Color", "101,114,125");
    READ_COLOR(m_kSunDiscSunset, "Sun Disc Sunset Color", "255,255,255");
    READ_FLOAT(m_fTransitionDelta, "Transition Delta", ".030");
    READ_FLOAT(m_fFogDepthDay, "Land Fog Day Depth", "2.75");
    READ_FLOAT(m_fFogDepthNight, "Land Fog Night Depth", "2.75");
    READ_FLOAT(m_fCloudsMaxPercent, "Clouds Maximum Percent", "1.0");
    READ_FLOAT(m_fWindSpeed, "Wind Speed", "0");
    READ_FLOAT(m_fCloudSpeed, "Cloud Speed", "1.2");
    READ_FLOAT(m_fGlareView, "Glare View", ".30");
    READ_CLOUD_TEXTURE("Tx_Sky_Foggy.tga");
    m_iUnknown208 = 2;
    READ_STRING(m_acAmbientSoundID, "Ambient Loop Sound ID", "None");
}

#undef SECTION

#define SECTION "Weather Overcast"

WeatherOvercast::WeatherOvercast(WeatherController* pController) {   // 0x00448d40
    char* pcValue = g_kThreadSafeStringBuffer.Get();
    m_iIndex = 3;
    m_pController = pController;
    m_bSoundPlaying = false;
    m_pSound = 0;

    READ_COLOR(m_kSkySunrise, "Sky Sunrise Color", "062,059,058");
    READ_COLOR(m_kSkyDay, "Sky Day Color", "086,080,078");
    READ_COLOR(m_kSkySunset, "Sky Sunset Color", "062,059,058");
    READ_COLOR(m_kSkyNight, "Sky Night Color", "038,038,038");
    READ_COLOR(m_kFogSunrise, "Fog Sunrise Color", "070,070,070");
    READ_COLOR(m_kFogDay, "Fog Day Color", "086,080,078");
    READ_COLOR(m_kFogSunset, "Fog Sunset Color", "079,071,070");
    READ_COLOR(m_kFogNight, "Fog Night Color", "038,038,038");
    READ_COLOR(m_kAmbientSunrise, "Ambient Sunrise Color", "083,083,083");
    READ_COLOR(m_kAmbientDay, "Ambient Day Color", "099,099,099");
    READ_COLOR(m_kAmbientSunset, "Ambient Sunset Color", "083,083,083");
    READ_COLOR(m_kAmbientNight, "Ambient Night Color", "067,067,067");
    READ_COLOR(m_kSunSunrise, "Sun Sunrise Color", "085,085,085");
    READ_COLOR(m_kSunDay, "Sun Day Color", "110,110,110");
    READ_COLOR(m_kSunSunset, "Sun Sunset Color", "085,085,085");
    READ_COLOR(m_kSunNight, "Sun Night Color", "060,060,060");
    READ_COLOR(m_kSunDiscSunset, "Sun Disc Sunset Color", "255,255,255");
    READ_FLOAT(m_fTransitionDelta, "Transition Delta", ".030");
    READ_FLOAT(m_fFogDepthDay, "Land Fog Day Depth", "2.0");
    READ_FLOAT(m_fFogDepthNight, "Land Fog Night Depth", "2.0");
    READ_FLOAT(m_fCloudsMaxPercent, "Clouds Maximum Percent", "1.0");
    READ_FLOAT(m_fWindSpeed, "Wind Speed", "5");
    READ_FLOAT(m_fCloudSpeed, "Cloud Speed", "1.5");
    READ_FLOAT(m_fGlareView, "Glare View", "0");
    READ_CLOUD_TEXTURE("Tx_Sky_Overcast.tga");
    m_iUnknown208 = 0;
    READ_STRING(m_acAmbientSoundID, "Ambient Loop Sound ID", "None");
}

#undef SECTION

#define SECTION "Weather Rain"

WeatherRain::WeatherRain(WeatherController* pController) {   // 0x00449be0
    char* pcValue = g_kThreadSafeStringBuffer.Get();
    m_iIndex = 4;
    m_pController = pController;
    m_pRainSound = 0;
    m_bRainSoundPlaying = false;
    m_bSoundPlaying = false;
    m_pSound = 0;

    READ_COLOR(m_kSkySunrise, "Sky Sunrise Color", "053,055,057");
    READ_COLOR(m_kSkyDay, "Sky Day Color", "072,076,080");
    READ_COLOR(m_kSkySunset, "Sky Sunset Color", "053,055,057");
    READ_COLOR(m_kSkyNight, "Sky Night Color", "035,035,035");
    READ_COLOR(m_kFogSunrise, "Fog Sunrise Color", "064,068,070");
    READ_COLOR(m_kFogDay, "Fog Day Color", "072,076,080");
    READ_COLOR(m_kFogSunset, "Fog Sunset Color", "060,067,069");
    READ_COLOR(m_kFogNight, "Fog Night Color", "035,035,035");
    READ_COLOR(m_kAmbientSunrise, "Ambient Sunrise Color", "062,062,062");
    READ_COLOR(m_kAmbientDay, "Ambient Day Color", "060,060,060");
    READ_COLOR(m_kAmbientSunset, "Ambient Sunset Color", "062,062,062");
    READ_COLOR(m_kAmbientNight, "Ambient Night Color", "064,064,064");
    READ_COLOR(m_kSunSunrise, "Sun Sunrise Color", "058,058,058");
    READ_COLOR(m_kSunDay, "Sun Day Color", "065,065,065");
    READ_COLOR(m_kSunSunset, "Sun Sunset Color", "058,058,058");
    READ_COLOR(m_kSunNight, "Sun Night Color", "052,052,052");
    READ_COLOR(m_kSunDiscSunset, "Sun Disc Sunset Color", "255,255,255");
    READ_FLOAT(m_fTransitionDelta, "Transition Delta", ".030");
    READ_FLOAT(m_fFogDepthDay, "Land Fog Day Depth", "1.5");
    READ_FLOAT(m_fFogDepthNight, "Land Fog Night Depth", "1.5");
    READ_FLOAT(m_fCloudsMaxPercent, "Clouds Maximum Percent", "1.0");
    READ_FLOAT(m_fWindSpeed, "Wind Speed", "15");
    READ_FLOAT(m_fCloudSpeed, "Cloud Speed", "2.5");
    READ_FLOAT(m_fGlareView, "Glare View", "0");
    READ_CLOUD_TEXTURE("Tx_Sky_Rainy.tga");
    m_iUnknown208 = 1;
    READ_RADIUS(m_fPrecipitationRadius, "Rain Diameter", "300");
    READ_FLOAT(m_fPrecipitationHeightMin, "Rain Height Min", "150");
    READ_FLOAT(m_fPrecipitationHeightMax, "Rain Height Max", "200");
    READ_FLOAT(m_fPrecipitationThreshold, "Rain Threshold", ".6");
    READ_FLOAT(m_fPrecipitationEntranceSpeed, "Rain Entrance Speed", "5");
    READ_STRING(m_acRainSoundID, "Rain Loop Sound ID", "Rain");
    READ_FLOAT(m_fMaxParticles, "Max Raindrops", "200");
    READ_STRING(m_acAmbientSoundID, "Ambient Loop Sound ID", "None");
}

#undef SECTION

#define SECTION "Weather Thunderstorm"

WeatherThunderstorm::WeatherThunderstorm(WeatherController* pController) {   // 0x0044b4c0
    char* pcValue = g_kThreadSafeStringBuffer.Get();
    char* pcKey = g_kThreadSafeStringBuffer.GetSecondary();
    m_iIndex = 5;
    m_pController = pController;
    m_pRainSound = 0;
    m_iThunderSounds = 0;
    m_bRainSoundPlaying = false;
    m_bSoundPlaying = false;
    m_pSound = 0;

    READ_COLOR(m_kSkySunrise, "Sky Sunrise Color", "046,046,048");
    READ_COLOR(m_kSkyDay, "Sky Day Color", "055,055,059");
    READ_COLOR(m_kSkySunset, "Sky Sunset Color", "046,046,048");
    READ_COLOR(m_kSkyNight, "Sky Night Color", "037,037,037");
    READ_COLOR(m_kFogSunrise, "Fog Sunrise Color", "049,049,049");
    READ_COLOR(m_kFogDay, "Fog Day Color", "055,055,059");
    READ_COLOR(m_kFogSunset, "Fog Sunset Color", "049,049,049");
    READ_COLOR(m_kFogNight, "Fog Night Color", "037,037,037");
    READ_COLOR(m_kAmbientSunrise, "Ambient Sunrise Color", "052,052,053");
    READ_COLOR(m_kAmbientDay, "Ambient Day Color", "050,050,050");
    READ_COLOR(m_kAmbientSunset, "Ambient Sunset Color", "052,052,053");
    READ_COLOR(m_kAmbientNight, "Ambient Night Color", "055,055,055");
    READ_COLOR(m_kSunSunrise, "Sun Sunrise Color", "057,057,057");
    READ_COLOR(m_kSunDay, "Sun Day Color", "065,065,065");
    READ_COLOR(m_kSunSunset, "Sun Sunset Color", "057,057,057");
    READ_COLOR(m_kSunNight, "Sun Night Color", "048,048,048");
    READ_COLOR(m_kSunDiscSunset, "Sun Disc Sunset Color", "255,255,255");
    READ_FLOAT(m_fTransitionDelta, "Transition Delta", ".040");
    READ_FLOAT(m_fThunderFrequency, "Thunder Frequency", ".10");
    READ_FLOAT(m_fThunderThreshold, "Thunder Threshold", ".70");
    for (int i = 0; i < 4; i++) {
        sprintf(pcKey, "Thunder Sound ID %d", i);
        READ_STRING(m_aacThunderSoundIDs[i], pcKey, "Thunder");
        m_apThunderSounds[i] = 0;
    }
    READ_FLOAT(m_fFogDepthDay, "Land Fog Day Depth", "1.75");
    READ_FLOAT(m_fFogDepthNight, "Land Fog Night Depth", "1.75");
    READ_FLOAT(m_fCloudsMaxPercent, "Clouds Maximum Percent", "1.0");
    READ_FLOAT(m_fWindSpeed, "Wind Speed", "40");
    READ_FLOAT(m_fCloudSpeed, "Cloud Speed", "10.0");
    READ_FLOAT(m_fGlareView, "Glare View", "0");
    READ_CLOUD_TEXTURE("Tx_Sky_Thunder.tga");
    m_iUnknown208 = 1;
    READ_RADIUS(m_fPrecipitationRadius, "Rain Diameter", "300");
    READ_STRING(m_acRainSoundID, "Rain Loop Sound ID", "Rain Loop");
    READ_STRING(m_acAmbientSoundID, "Ambient Loop Sound ID", "None");
    READ_FLOAT(m_fPrecipitationHeightMin, "Rain Height Min", "150");
    READ_FLOAT(m_fPrecipitationHeightMax, "Rain Height Max", "200");
    READ_FLOAT(m_fPrecipitationThreshold, "Rain Threshold", "0.6");
    READ_FLOAT(m_fPrecipitationEntranceSpeed, "Rain Entrance Speed", "10.0");
    READ_FLOAT(m_fMaxParticles, "Max Raindrops", "200");
    READ_FLOAT(m_fFlashDecrement, "Flash Decrement", "4.00");
}

#undef SECTION

#define SECTION "Weather Ashstorm"

WeatherAshstorm::WeatherAshstorm(WeatherController* pController) {   // 0x0044d2b0
    char* pcValue = g_kThreadSafeStringBuffer.Get();
    m_iIndex = 6;
    m_pController = pController;
    m_fStormOriginX = 25000.0f;
    m_fStormOriginY = 70000.0f;
    m_bSoundPlaying = false;
    m_pSound = 0;

    READ_COLOR(m_kSkySunrise, "Sky Sunrise Color", "076,048,036");
    READ_COLOR(m_kSkyDay, "Sky Day Color", "094,060,045");
    READ_COLOR(m_kSkySunset, "Sky Sunset Color", "076,048,036");
    READ_COLOR(m_kSkyNight, "Sky Night Color", "058,036,027");
    READ_COLOR(m_kFogSunrise, "Fog Sunrise Color", "101,060,041");
    READ_COLOR(m_kFogDay, "Fog Day Color", "094,060,045");
    READ_COLOR(m_kFogSunset, "Fog Sunset Color", "107,056,035");
    READ_COLOR(m_kFogNight, "Fog Night Color", "058,036,027");
    READ_COLOR(m_kAmbientSunrise, "Ambient Sunrise Color", "072,050,040");
    READ_COLOR(m_kAmbientDay, "Ambient Day Color", "070,044,036");
    READ_COLOR(m_kAmbientSunset, "Ambient Sunset Color", "072,050,040");
    READ_COLOR(m_kAmbientNight, "Ambient Night Color", "085,055,043");
    READ_COLOR(m_kSunSunrise, "Sun Sunrise Color", "140,080,055");
    READ_COLOR(m_kSunDay, "Sun Day Color", "194,105,067");
    READ_COLOR(m_kSunSunset, "Sun Sunset Color", "140,080,055");
    READ_COLOR(m_kSunNight, "Sun Night Color", "085,055,043");
    READ_COLOR(m_kSunDiscSunset, "Sun Disc Sunset Color", "255,255,255");
    READ_FLOAT(m_fTransitionDelta, "Transition Delta", ".035");
    READ_FLOAT(m_fFogDepthDay, "Land Fog Day Depth", "3.0");
    READ_FLOAT(m_fFogDepthNight, "Land Fog Night Depth", "3.0");
    READ_FLOAT(m_fCloudsMaxPercent, "Clouds Maximum Percent", "1.0");
    READ_FLOAT(m_fWindSpeed, "Wind Speed", "60");
    READ_FLOAT(m_fCloudSpeed, "Cloud Speed", "12.5");
    READ_FLOAT(m_fGlareView, "Glare View", "0");
    READ_CLOUD_TEXTURE("Tx_Sky_Ash.tga");
    m_iUnknown208 = 3;
    READ_STRING(m_acAmbientSoundID, "Ambient Loop Sound ID", "None");
    READ_FLOAT(m_fStormThreshold, "Storm Threshold", ".7");
}

#undef SECTION

#define SECTION "Weather Blight"

WeatherBlight::WeatherBlight(WeatherController* pController) {   // 0x0044e470
    char* pcValue = g_kThreadSafeStringBuffer.Get();
    m_iIndex = 7;
    m_pController = pController;
    m_fStormOriginX = 25000.0f;
    m_fStormOriginY = 70000.0f;
    m_bSoundPlaying = false;
    m_pSound = 0;

    READ_COLOR(m_kSkySunrise, "Sky Sunrise Color", "099,39,026");
    READ_COLOR(m_kSkyDay, "Sky Day Color", "133,049,031");
    READ_COLOR(m_kSkySunset, "Sky Sunset Color", "099,39,026");
    READ_COLOR(m_kSkyNight, "Sky Night Color", "065,029,020");
    READ_COLOR(m_kFogSunrise, "Fog Sunrise Color", "094,039,023");
    READ_COLOR(m_kFogDay, "Fog Day Color", "133,049,031");
    READ_COLOR(m_kFogSunset, "Fog Sunset Color", "088,014,007");
    READ_COLOR(m_kFogNight, "Fog Night Color", "065,029,020");
    READ_COLOR(m_kAmbientSunrise, "Ambient Sunrise Color", "086,038,036");
    READ_COLOR(m_kAmbientDay, "Ambient Day Color", "098,040,040");
    READ_COLOR(m_kAmbientSunset, "Ambient Sunset Color", "086,038,036");
    READ_COLOR(m_kAmbientNight, "Ambient Night Color", "074,037,032");
    READ_COLOR(m_kSunSunrise, "Sun Sunrise Color", "101,049,046");
    READ_COLOR(m_kSunDay, "Sun Day Color", "128,060,060");
    READ_COLOR(m_kSunSunset, "Sun Sunset Color", "101,049,046");
    READ_COLOR(m_kSunNight, "Sun Night Color", "074,037,032");
    READ_COLOR(m_kSunDiscSunset, "Sun Disc Sunset Color", "255,255,255");
    READ_FLOAT(m_fTransitionDelta, "Transition Delta", ".040");
    READ_FLOAT(m_fFogDepthDay, "Land Fog Day Depth", "2.0");
    READ_FLOAT(m_fFogDepthNight, "Land Fog Night Depth", "2.0");
    READ_FLOAT(m_fCloudsMaxPercent, "Clouds Maximum Percent", "1.0");
    READ_FLOAT(m_fWindSpeed, "Wind Speed", "60");
    READ_FLOAT(m_fCloudSpeed, "Cloud Speed", "12.5");
    READ_FLOAT(m_fGlareView, "Glare View", "0");
    READ_CLOUD_TEXTURE("Tx_Sky_Blight.tga");
    m_iUnknown208 = 4;
    READ_FLOAT(m_fDiseaseChance, "Disease Chance", ".050");
    READ_STRING(m_acAmbientSoundID, "Ambient Loop Sound ID", "None");
    READ_FLOAT(m_fStormThreshold, "Storm Threshold", ".7");
    m_fDiseaseMaxStrength = 1.0f;
}

#undef SECTION

#define SECTION "Weather Snow"

// The same as READ_RADIUS; written as a function here, which leaves the compiler
// less room to inline the colours' constructors.
static inline float ParseDiameterAsRadius(const char* pcDiameter) {
    float fDiameter = atof(pcDiameter);
    return fDiameter * 0.5f;
}

WeatherSnow::WeatherSnow(WeatherController* pController) {   // 0x0044f710
    char* pcValue = g_kThreadSafeStringBuffer.Get();
    m_iIndex = 8;
    m_pController = pController;
    m_bSoundPlaying = false;
    m_pSound = 0;

    READ_COLOR(m_kSkySunrise, "Sky Sunrise Color", "062,059,058");
    READ_COLOR(m_kSkyDay, "Sky Day Color", "086,080,078");
    READ_COLOR(m_kSkySunset, "Sky Sunset Color", "062,059,058");
    READ_COLOR(m_kSkyNight, "Sky Night Color", "038,038,038");
    READ_COLOR(m_kFogSunrise, "Fog Sunrise Color", "070,070,070");
    READ_COLOR(m_kFogDay, "Fog Day Color", "086,080,078");
    READ_COLOR(m_kFogSunset, "Fog Sunset Color", "079,071,070");
    READ_COLOR(m_kFogNight, "Fog Night Color", "038,038,038");
    READ_COLOR(m_kAmbientSunrise, "Ambient Sunrise Color", "083,083,083");
    READ_COLOR(m_kAmbientDay, "Ambient Day Color", "099,099,099");
    READ_COLOR(m_kAmbientSunset, "Ambient Sunset Color", "083,083,083");
    READ_COLOR(m_kAmbientNight, "Ambient Night Color", "067,067,067");
    READ_COLOR(m_kSunSunrise, "Sun Sunrise Color", "085,085,085");
    READ_COLOR(m_kSunDay, "Sun Day Color", "110,110,110");
    READ_COLOR(m_kSunSunset, "Sun Sunset Color", "085,085,085");
    READ_COLOR(m_kSunNight, "Sun Night Color", "060,060,060");
    READ_COLOR(m_kSunDiscSunset, "Sun Disc Sunset Color", "255,255,255");
    READ_FLOAT(m_fTransitionDelta, "Transition Delta", ".030");
    READ_FLOAT(m_fFogDepthDay, "Land Fog Day Depth", "2.0");
    READ_FLOAT(m_fFogDepthNight, "Land Fog Night Depth", "2.0");
    READ_FLOAT(m_fCloudsMaxPercent, "Clouds Maximum Percent", "1.0");
    READ_FLOAT(m_fWindSpeed, "Wind Speed", "5");
    READ_FLOAT(m_fCloudSpeed, "Cloud Speed", "1.5");
    READ_FLOAT(m_fGlareView, "Glare View", "0");
    READ_CLOUD_TEXTURE("Tx_Sky_Snow.tga");
    m_iUnknown208 = 0;
    READ_STRING(m_acAmbientSoundID, "Ambient Loop Sound ID", "None");
    READ_SETTING("Snow Diameter", "300");
    m_fPrecipitationRadius = ParseDiameterAsRadius(pcValue);
    READ_FLOAT(m_fPrecipitationHeightMin, "Snow Height Min", "150");
    READ_FLOAT(m_fPrecipitationHeightMax, "Snow Height Max", "200");
    READ_FLOAT(m_fPrecipitationThreshold, "Snow Threshold", ".6");
    READ_FLOAT(m_fPrecipitationEntranceSpeed, "Snow Entrance Speed", "5");
    READ_FLOAT(m_fMaxParticles, "Max Snowflakes", "200");
}

#undef SECTION

#define SECTION "Weather Blizzard"

WeatherBlizzard::WeatherBlizzard(WeatherController* pController) {   // 0x004508c0
    char* pcValue = g_kThreadSafeStringBuffer.Get();
    m_iIndex = 9;
    m_pController = pController;
    m_bSoundPlaying = false;
    m_pSound = 0;

    READ_COLOR(m_kSkySunrise, "Sky Sunrise Color", "062,059,058");
    READ_COLOR(m_kSkyDay, "Sky Day Color", "086,080,078");
    READ_COLOR(m_kSkySunset, "Sky Sunset Color", "062,059,058");
    READ_COLOR(m_kSkyNight, "Sky Night Color", "038,038,038");
    READ_COLOR(m_kFogSunrise, "Fog Sunrise Color", "070,070,070");
    READ_COLOR(m_kFogDay, "Fog Day Color", "086,080,078");
    READ_COLOR(m_kFogSunset, "Fog Sunset Color", "079,071,070");
    READ_COLOR(m_kFogNight, "Fog Night Color", "038,038,038");
    READ_COLOR(m_kAmbientSunrise, "Ambient Sunrise Color", "083,083,083");
    READ_COLOR(m_kAmbientDay, "Ambient Day Color", "099,099,099");
    READ_COLOR(m_kAmbientSunset, "Ambient Sunset Color", "083,083,083");
    READ_COLOR(m_kAmbientNight, "Ambient Night Color", "067,067,067");
    READ_COLOR(m_kSunSunrise, "Sun Sunrise Color", "085,085,085");
    READ_COLOR(m_kSunDay, "Sun Day Color", "110,110,110");
    READ_COLOR(m_kSunSunset, "Sun Sunset Color", "085,085,085");
    READ_COLOR(m_kSunNight, "Sun Night Color", "060,060,060");
    READ_COLOR(m_kSunDiscSunset, "Sun Disc Sunset Color", "255,255,255");
    READ_FLOAT(m_fTransitionDelta, "Transition Delta", ".030");
    READ_FLOAT(m_fFogDepthDay, "Land Fog Day Depth", "2.0");
    READ_FLOAT(m_fFogDepthNight, "Land Fog Night Depth", "2.0");
    READ_FLOAT(m_fCloudsMaxPercent, "Clouds Maximum Percent", "1.0");
    READ_FLOAT(m_fWindSpeed, "Wind Speed", "5");
    READ_FLOAT(m_fCloudSpeed, "Cloud Speed", "1.5");
    READ_FLOAT(m_fGlareView, "Glare View", "0");
    READ_CLOUD_TEXTURE("Tx_Sky_Blizzard.tga");
    m_iUnknown208 = 0;
    READ_STRING(m_acAmbientSoundID, "Ambient Loop Sound ID", "None");
    READ_FLOAT(m_fStormThreshold, "Storm Threshold", ".5");
}

#undef SECTION
