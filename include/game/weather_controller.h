// TES3::WeatherController and Weather (MWSE layouts). Point3 fields are kept
// as floats so this header does not pull in NiPoint3 (see CONTRIBUTING).
#ifndef GAME_WEATHER_CONTROLLER_H
#define GAME_WEATHER_CONTROLLER_H

#include <math.h>
#include <game/iterated_list.h>
#include <ni/NiColor.h>
#include <ni/NiRefObject.h>

class DataHandler;
class NiAVObject;
class NiFogProperty;
class NiLight;
class NiNode;
class NiRenderer;
class Region;
class Sound;
class WeatherController;

// What the controller keeps per moon (working name).
struct Moon {
    void Update(float fGameHour);          // 0x00444e20
    // The TurnMoonRed and TurnMoonWhite script functions. Working names.
    void TurnRed();                        // 0x00445760
    void TurnWhite();                      // 0x00445770
    // From 0 at its rise to 1 at its set; 0 while it is down. Working name.
    float GetPathPosition(unsigned int uiDay, float fGameHour);   // 0x00446050
    float GetDiscOpacity(unsigned int uiDay, float fPathAngle, float fGameHour);     // 0x00445780
    float GetShadowOpacity(unsigned int uiDay, float fPathAngle, float fGameHour);   // 0x00445a70
    float GetShadowFade(unsigned int uiDay, float fPathAngle, float fGameHour);      // 0x00445d40
    // The settings are those of the [Moons] section; iMoon is 0 for Masser
    // and 1 for Secunda.
    Moon(const char* pcTexture, float fSize, int iFadeInStart, int iFadeInFinish, int iFadeOutStart,
         int iFadeOutFinish, float fAxisOffset, int iMoon, float fSpeed, float fDailyIncrement,
         float fFadeStartAngle, float fFadeEndAngle, float fShadowEarlyFadeAngle,
         WeatherController* pController);  // 0x004443b0
    ~Moon();                               // 0x00444d00

    NiPointer<NiNode> m_spRoot;            // +0x00: hangs from the sky root
    // The constructor hangs the first two below the root, and one of the
    // others below each.
    NiPointer<NiNode> m_spNode04;          // +0x04
    NiPointer<NiNode> m_spNode08;          // +0x08
    NiPointer<NiNode> m_spNode0C;          // +0x0C
    NiPointer<NiNode> m_spNode10;          // +0x10
    WeatherController* m_pController;      // +0x14
    char m_pad18[0x3C - 0x18];
    float m_fDailyIncrement;               // +0x3C: hours it rises later each day
    float m_fSpeed;                        // +0x40
    unsigned int m_uiDay;                  // +0x44: day in the 24-day phase cycle
    bool m_bDayChanged;                    // +0x48
    bool m_bReadyForNewPhase;               // +0x49: both days' moon shapes are hidden
    bool m_bRed;                           // +0x4A: Secunda is, during a blood moon; working name
    char m_pad4B;
    int m_iPhase;                          // +0x4C: 0-7, or 8 before the first update
    int m_iMoon;                           // +0x50: 0 for Masser, 1 for Secunda
    char m_acTextureBase[0x104];           // +0x54
    float m_fAxisOffset;                   // +0x158
};
MW_ASSERT_SIZE(Moon, 0x15C);
MW_ASSERT_OFFSET(Moon, m_uiDay, 0x44);
MW_ASSERT_OFFSET(Moon, m_iPhase, 0x4C);
MW_ASSERT_OFFSET(Moon, m_acTextureBase, 0x54);
MW_ASSERT_OFFSET(Moon, m_fAxisOffset, 0x158);

// The weathers' colours: an NiColor with the arithmetic the blends need. Not
// derived from it, which makes the compiler copy it differently.
struct WeatherColor {
    WeatherColor() {}
    WeatherColor(float fR, float fG, float fB) { r = fR; g = fG; b = fB; }   // 0x004057e0 out of line
    WeatherColor(const WeatherColor& kColor) { r = kColor.r; g = kColor.g; b = kColor.b; }
    operator const NiColor&() const { return *(const NiColor*)this; }
    WeatherColor(const NiColor& kColor) { r = kColor.r; g = kColor.g; b = kColor.b; }
    WeatherColor& operator=(const WeatherColor& kColor) {
        r = kColor.r;
        g = kColor.g;
        b = kColor.b;
        return *this;
    }
    WeatherColor& operator*=(float fScale) {
        r *= fScale;
        g *= fScale;
        b *= fScale;
        return *this;
    }
    WeatherColor operator*(float fScale) const {
        WeatherColor kResult(*this);
        kResult.r *= fScale;
        kResult.g *= fScale;
        kResult.b *= fScale;
        return kResult;
    }
    WeatherColor operator-(const WeatherColor& kOther) const {
        WeatherColor kResult(*this);
        kResult.r -= kOther.r;
        kResult.g -= kOther.g;
        kResult.b -= kOther.b;
        return kResult;
    }
    WeatherColor operator+(const WeatherColor& kOther) const {
        WeatherColor kResult(*this);
        kResult.r += kOther.r;
        kResult.g += kOther.g;
        kResult.b += kOther.b;
        return kResult;
    }

    float r;
    float g;
    float b;
};

// A direction in the weathers' data (see the note on Point3 above).
struct WeatherVector {
    WeatherVector() {}
    WeatherVector(float fX, float fY, float fZ) { x = fX; y = fY; z = fZ; }
    WeatherVector(const WeatherVector& kVector) { x = kVector.x; y = kVector.y; z = kVector.z; }
    WeatherVector& operator=(const WeatherVector& kVector) {
        x = kVector.x;
        y = kVector.y;
        z = kVector.z;
        return *this;
    }
    WeatherVector operator*(float fScale) const { return WeatherVector(x * fScale, y * fScale, z * fScale); }
    float x;
    float y;
    float z;
};

// The wind as GetWindVelocity blends it: the operations build their result in
// an object of the caller's. Working name.
struct WindVector {
    WindVector() {}
    WindVector(float fX, float fY, float fZ) { x = fX; y = fY; z = fZ; }
    WindVector& operator=(const WindVector& kVector) {
        x = kVector.x;
        y = kVector.y;
        z = kVector.z;
        return *this;
    }
    bool operator==(const WindVector& kVector) const;   // 0x00442270
    // The same, for the places that have it inlined.
    bool Equals(const WindVector& kVector) const {
        return x == kVector.x && y == kVector.y && z == kVector.z;
    }
    float Length() const { return (float)sqrt(x * x + y * y + z * z); }
    float x;
    float y;
    float z;
};

// A type of weather. Its settings come from its section of Morrowind.ini.
class Weather {
public:
    Weather()
        : m_kAmbientSunrise(0.0f, 0.0f, 0.0f), m_kAmbientDay(0.0f, 0.0f, 0.0f),
          m_kAmbientSunset(0.0f, 0.0f, 0.0f), m_kAmbientNight(0.0f, 0.0f, 0.0f),
          m_kFogSunrise(0.0f, 0.0f, 0.0f), m_kFogDay(0.0f, 0.0f, 0.0f),
          m_kFogSunset(0.0f, 0.0f, 0.0f), m_kFogNight(0.0f, 0.0f, 0.0f),
          m_kSkySunrise(0.0f, 0.0f, 0.0f), m_kSkyDay(0.0f, 0.0f, 0.0f),
          m_kSkySunset(0.0f, 0.0f, 0.0f), m_kSkyNight(0.0f, 0.0f, 0.0f),
          m_kSunSunrise(0.0f, 0.0f, 0.0f), m_kSunDay(0.0f, 0.0f, 0.0f),
          m_kSunSunset(0.0f, 0.0f, 0.0f), m_kSunNight(0.0f, 0.0f, 0.0f),
          m_kSunDiscSunset(0.0f, 0.0f, 0.0f) {
        m_iIndex = -1;
        m_bWasUnderwater = false;
        m_fTransitionDelta = 0.1f;
        m_fCloudsMaxPercent = 1.0f;
        m_fGlareView = 1.0f;
        m_fFogDepthNight = 1.0f;
        m_fFogDepthDay = 1.0f;
        m_fWindSpeed = 0.0f;
        m_fCloudSpeed = 0.0f;
    }
    virtual ~Weather() {}                  // the vtable is at +0x00
    // Moves what falls and blows, and starts and stops the sounds. fStrength
    // is how much of this weather there is, from 0 to 1. Working name.
    virtual void Update(float fStrength, float fDeltaTime) = 0;
    virtual void StopAmbientSound();       // 0x00451350
    virtual void UpdateSoundVolume();      // 0x00446170: working name

    int m_iIndex;                      // +0x04: in the controller's m_apWeathers
    float m_fTransitionDelta;          // +0x08
    float m_fGlareView;                // +0x0C
    WeatherController* m_pController;  // +0x10
    WeatherColor m_kAmbientSunrise;    // +0x14
    WeatherColor m_kAmbientDay;        // +0x20
    WeatherColor m_kAmbientSunset;     // +0x2C
    WeatherColor m_kAmbientNight;      // +0x38
    WeatherColor m_kFogSunrise;        // +0x44
    WeatherColor m_kFogDay;            // +0x50
    WeatherColor m_kFogSunset;         // +0x5C
    WeatherColor m_kFogNight;          // +0x68
    WeatherColor m_kSkySunrise;        // +0x74
    WeatherColor m_kSkyDay;            // +0x80
    WeatherColor m_kSkySunset;         // +0x8C
    WeatherColor m_kSkyNight;          // +0x98
    WeatherColor m_kSunSunrise;        // +0xA4
    WeatherColor m_kSunDay;            // +0xB0
    WeatherColor m_kSunSunset;         // +0xBC
    WeatherColor m_kSunNight;          // +0xC8
    WeatherColor m_kSunDiscSunset;     // +0xD4
    float m_fPrecipitationTilt;        // +0xE0: the angle the wind turns falling rain and snow by
    WeatherVector m_kPrecipitationTiltAxis;   // +0xE4
    float m_fCloudsMaxPercent;         // +0xF0: how much of a transition the clouds take
    float m_fFogDepthDay;              // +0xF4
    float m_fFogDepthNight;            // +0xF8
    float m_fCloudSpeed;               // +0xFC
    float m_fWindSpeed;                // +0x100
    char m_acCloudTexture[260];        // +0x104: path
    int m_iUnknown208;                 // +0x208: 0 to 4 by weather; never read
    bool m_bSoundPlaying;              // +0x20C
    bool m_bWasUnderwater;             // +0x20D: when the sound was last updated
    char m_acAmbientSoundID[260];      // +0x20E
    Sound* m_pSound;                   // +0x314: the ambient loop
};
MW_ASSERT_SIZE(Weather, 0x318);

// The ten weathers (MWSE names). Each destructor stops the looping sounds the
// weather started.
class WeatherClear : public Weather {
public:
    WeatherClear(WeatherController* pController);   // 0x00446320
    virtual ~WeatherClear();                     // 0x00446d60
    virtual void Update(float fStrength, float fDeltaTime);   // 0x00446de0
};

class WeatherCloudy : public Weather {
public:
    WeatherCloudy(WeatherController* pController);   // 0x004470e0
    virtual ~WeatherCloudy();                    // 0x00447b00
    virtual void Update(float fStrength, float fDeltaTime);   // 0x00447b80
};

class WeatherFoggy : public Weather {
public:
    WeatherFoggy(WeatherController* pController);   // 0x00447f30
    virtual ~WeatherFoggy();                     // 0x00448910
    virtual void Update(float fStrength, float fDeltaTime);   // 0x00448990
};

class WeatherOvercast : public Weather {
public:
    WeatherOvercast(WeatherController* pController);   // 0x00448d40
    virtual ~WeatherOvercast();                  // 0x004497d0
    virtual void Update(float fStrength, float fDeltaTime);   // 0x00449850
};

class WeatherRain : public Weather {
public:
    WeatherRain(WeatherController* pController);   // 0x00449be0
    virtual ~WeatherRain();                      // 0x0044a740
    virtual void Update(float fStrength, float fDeltaTime);   // 0x0044ab50
    virtual void StopAmbientSound();       // 0x0044a7f0
    virtual void UpdateSoundVolume();      // 0x0044a840


    char m_acRainSoundID[260];         // +0x318
    float m_fPrecipitationRadius;      // +0x41C around the player
    float m_fPrecipitationHeightMin;   // +0x420
    float m_fPrecipitationHeightMax;   // +0x424
    float m_fPrecipitationThreshold;   // +0x428: of the transition, before any falls
    float m_fPrecipitationEntranceSpeed; // +0x42C
    float m_fMaxParticles;             // +0x430
    Sound* m_pRainSound;               // +0x434
    bool m_bRainSoundPlaying;          // +0x438
};
MW_ASSERT_OFFSET(WeatherRain, m_pRainSound, 0x434);

class WeatherThunderstorm : public Weather {
public:
    WeatherThunderstorm(WeatherController* pController);   // 0x0044b4c0
    virtual ~WeatherThunderstorm();              // 0x0044c1c0
    virtual void Update(float fStrength, float fDeltaTime);   // 0x0044c760
    virtual void StopAmbientSound();       // 0x0044c2c0
    virtual void UpdateSoundVolume();      // 0x0044c360

    char m_aacThunderSoundIDs[4][260]; // +0x318
    char m_acRainSoundID[260];         // +0x728
    Sound* m_apThunderSounds[4];       // +0x82C
    int m_iThunderSounds;              // +0x83C: how many are loaded
    Sound* m_pRainSound;               // +0x840
    float m_fThunderFrequency;         // +0x844
    float m_fThunderThreshold;         // +0x848
    float m_fPrecipitationRadius;      // +0x84C around the player
    float m_fPrecipitationHeightMin;   // +0x850
    float m_fPrecipitationHeightMax;   // +0x854
    float m_fPrecipitationThreshold;   // +0x858: of the transition, before any falls
    float m_fPrecipitationEntranceSpeed; // +0x85C
    float m_fMaxParticles;             // +0x860
    float m_fFlashDecrement;           // +0x864
    bool m_bRainSoundPlaying;          // +0x868
};
MW_ASSERT_OFFSET(WeatherThunderstorm, m_pRainSound, 0x840);

class WeatherAshstorm : public Weather {
public:
    WeatherAshstorm(WeatherController* pController);   // 0x0044d2b0
    virtual ~WeatherAshstorm();                  // 0x0044dd10
    virtual void Update(float fStrength, float fDeltaTime);   // 0x0044ddb0

    float m_fStormOriginX;             // +0x318: the storm blows away from here
    float m_fStormOriginY;             // +0x31C
    float m_fStormThreshold;           // +0x320
};

class WeatherBlight : public Weather {
public:
    WeatherBlight(WeatherController* pController);   // 0x0044e470
    virtual ~WeatherBlight();                    // 0x0044ef20
    virtual void Update(float fStrength, float fDeltaTime);   // 0x0044efb0

    float m_fStormOriginX;             // +0x318: as in WeatherAshstorm
    float m_fStormOriginY;             // +0x31C
    IteratedList m_kDiseases;          // +0x320: Spell*
    float m_fDiseaseChance;            // +0x334
    float m_fDiseaseMaxStrength;       // +0x338: 1; nobody falls ill above this strength
    float m_fStormThreshold;           // +0x33C
};

class WeatherSnow : public Weather {
public:
    WeatherSnow(WeatherController* pController);   // 0x0044f710
    virtual ~WeatherSnow();                      // 0x00450220
    virtual void Update(float fStrength, float fDeltaTime);   // 0x004502a0

    float m_fPrecipitationRadius;      // +0x318 around the player
    float m_fPrecipitationHeightMin;   // +0x31C
    float m_fPrecipitationHeightMax;   // +0x320
    float m_fPrecipitationThreshold;   // +0x324: of the transition, before any falls
    float m_fPrecipitationEntranceSpeed; // +0x328
    float m_fMaxParticles;             // +0x32C
};

class WeatherBlizzard : public Weather {
public:
    WeatherBlizzard(WeatherController* pController);   // 0x004508c0
    virtual ~WeatherBlizzard();                  // 0x004512d0
    virtual void Update(float fStrength, float fDeltaTime);   // 0x00451380

    float m_fStormThreshold;           // +0x318
};

class WeatherController {
public:
    WeatherController(int iWeather);       // 0x00439f60: with the weather it starts with
    ~WeatherController();                  // 0x0043b1c0
    float GetWindSpeed();                  // 0x004420e0: working name
    // How strongly the sun burns now: 0 indoors or under cloud (MWSE).
    float CalcSunDamageScalar();           // 0x00440630
    Moon* GetMoonSecunda();                // 0x006b6e00 (folded): m_pMoonSecunda
    void SwitchWeather(int iWeather, float fTransition);   // 0x00441c40 (MWSE switchWeather)
    void UpdateClouds(float fDeltaTime);   // 0x0043ec20
    // The colours at a time of day: blended between the current and the next
    // weather, brightened by lightning (sun and fog) and tinted under water.
    // Working names.
    WeatherColor GetAmbientSunriseColor();         // 0x00442610
    WeatherColor GetAmbientDayColor();             // 0x00442750
    WeatherColor GetAmbientSunsetColor();          // 0x00442890
    WeatherColor GetAmbientNightColor();           // 0x004429d0
    WeatherColor GetSunSunriseColor();         // 0x00442b40
    WeatherColor GetSunDayColor();             // 0x00442d10
    WeatherColor GetSunSunsetColor();          // 0x00442ee0
    WeatherColor GetSunNightColor();           // 0x004430c0
    WeatherColor GetSunDiscSunsetColor();      // 0x00443290
    WeatherColor GetSkySunriseColor();     // 0x00443350
    WeatherColor GetSkyDayColor();         // 0x00443490
    WeatherColor GetSkySunsetColor();      // 0x004435f0
    WeatherColor GetSkyNightColor();       // 0x00443750
    WeatherColor GetFogSunriseColor();         // 0x004438b0
    WeatherColor GetFogDayColor();             // 0x00443a70
    WeatherColor GetFogSunsetColor();          // 0x00443c30
    WeatherColor GetFogNightColor();           // 0x00443df0
    // How far one sees over land at an hour. Working name.
    float GetFogDepth(float fGameHour);        // 0x00443fb0
    void UpdateCloudLayer(float fDeltaTime, void* pShape, float fCloudSpeed, float fAlpha);   // 0x0043ed00: working name
    int GetCurrentWeatherIndex();          // 0x004424e0: -1 without a weather
    void SetBackgroundToFog(NiPointer<NiRenderer> spRenderer);   // 0x0043eb20
    void SetFogColour(NiPointer<NiFogProperty> spFog);           // 0x0043eb80
    void EnableSky();                      // 0x00440820
    void DisableSky();                     // 0x00440870
    // Whether an ash storm, blight storm or blizzard blows. Working name.
    bool IsStormBlowing();                 // 0x00452dc0
    // Starts the next scheduled change once the hour has passed; false while it is not due. Working name.
    bool UpdateWeatherSchedule(float fHour);   // 0x00441990
    // The tilt of falling rain and snow, blended between the current and next weather. Working names.
    float GetPrecipitationTilt();                                    // 0x00442460
    WeatherVector* GetPrecipitationTiltAxis(WeatherVector* pkResult);   // 0x00442350
    float GetBlendedWindSpeed();           // 0x004422b0: working name
    // The wind's velocity, blended between the current and next weather. Working name.
    WindVector& GetWindVelocity(WindVector& kResult);   // 0x00441fe0
    // Working names for the next six. How strong the sun's glare is at an
    // hour: most at noon, none at night.
    float GetSunGlareFade(float fGameHour);             // 0x00442570
    // The sky dome's gradient, between two colours.
    void SetSkyColors(WeatherColor kColor0, WeatherColor kColor1);   // 0x0043ba40
    // The colours of the sky and the fog at an hour.
    void UpdateSkyAndFogColors(float fGameHour);             // 0x0043e000
    void SetCloudLayerAlpha(class SkyShape* pShape, float fAlpha);   // 0x0043d400
    void CreateSkyLight();                 // 0x0043bb50
    void LoadMoons();                      // 0x0043ce50
    // The parts of the sky that the constructor makes. Working names.
    void LoadAtmosphere();                 // 0x0043bc90
    void LoadClouds();                     // 0x0043bde0
    void LoadPrecipitation();              // 0x0043c030: the raindrop and the snowflake
    void LoadStormClouds();                // 0x0043c9d0
    void LoadNightSky();                   // 0x0043d780
    void CreateSun();                      // 0x0043d890
    // Whether the camera is under water: starts or stops the underwater sound.
    void UpdateUnderwater(float fCameraHeight, float fWaterLevel);   // 0x00440af0
    // Working names for the next five. Moves the sky along with the camera,
    // and the storm clouds with the player.
    void SetSkyDomePosition(class NiPoint3 kCamera);   // 0x0043b8e0
    void SetNightSkyAlpha(class SkyShape* pShape, float fAlpha);   // 0x0043d5f0
    // Puts the sun where it (or, at night, the moonlight) is at an hour, and
    // sets the screen's sun glare.
    void UpdateSun(float fGameHour);                   // 0x0043ff80
    // The angle between the view and the sun.
    float GetSunViewAngle();                           // 0x00452f30
    // Whether rain (1) or snow (5) falls.
    bool IsPrecipitating(int iKind);                   // 0x00452ae0
    // Gives every vertex of a sky mesh the one colour. Working name.
    void SetSkyShapeColor(class SkyShape* pShape, NiColor kColor);   // 0x0043ef10
    // 0 to 4 for the phase step of a moon (0 and 1 both read Secunda's), -1 otherwise. Working name.
    int GetMoonPhaseStep(int iMoon);       // 0x00442500
    int GetNextWeatherIndex();             // 0x004424f0: -1 without a next weather
    void UpdateMoons(float fGameHour);     // 0x00440920: working name
    NiColor GetCurrentSkyColor() const;    // 0x00453260: working name
    // Working names.
    float GetUnderwaterFogDensity(float fGameHour);        // 0x00444250
    WeatherColor ApplyUnderwaterColor(WeatherColor kColor);   // 0x004532a0

    float GetTransitionScalar() const { return m_fTransitionScalar; }
    float GetSunriseHour() const { return m_fSunriseHour; }
    float GetSunsetHour() const { return m_fSunsetHour; }
    float GetFogDepthChangeSpeed() const { return m_fFogDepthChangeSpeed; }

    NiPointer<NiNode> m_spSunVis;          // +0x000
    NiPointer<NiNode> m_spSunBase;         // +0x004
    NiPointer<NiNode> m_spSunGlare;        // +0x008
    int m_iDaysRemaining;                  // +0x00C
    bool m_bUnknown010;                    // +0x010
    char m_pad011[3];
    Weather* m_apWeathers[10];             // +0x014
    Weather* m_pCurrentWeather;            // +0x03C
    Weather* m_pNextWeather;               // +0x040
    Moon* m_pMoonSecunda;                  // +0x044
    Moon* m_pMoonMasser;                   // +0x048
    NiPointer<NiNode> m_spSkyRoot;         // +0x04C
    NiPointer<NiNode> m_spSkyNight;        // +0x050
    NiPointer<NiNode> m_spSkyAtmosphere;   // +0x054
    NiPointer<NiNode> m_spSkyClouds;       // +0x058
    NiPointer<NiNode> m_spRainRoot;        // +0x05C
    NiPointer<NiNode> m_spSnowRoot;        // +0x060
    NiPointer<NiAVObject> m_spRaindrop;    // +0x064: NiTriShape
    NiPointer<NiNode> m_spSnowflake;       // +0x068
    NiPointer<NiNode> m_spStormRoot;       // +0x06C
    NiPointer<NiNode> m_spAshCloud;        // +0x070
    NiPointer<NiNode> m_spBlightCloud;     // +0x074
    NiPointer<NiNode> m_spBlizzard;        // +0x078
    // The sky's meshes, each an NiTriShape.
    NiPointer<NiAVObject> m_spAtmosphereShape;   // +0x07C
    NiPointer<NiAVObject> m_spCloudShape;        // +0x080: of the current weather
    NiPointer<NiAVObject> m_spNextCloudShape;    // +0x084: of the next weather
    NiPointer<NiAVObject> m_spSunBaseShape;      // +0x088
    NiPointer<NiAVObject> m_spSunGlareShape;     // +0x08C
    WeatherColor m_kCurrentSkyColor;            // +0x090
    WeatherColor m_kCurrentFogColor;            // +0x09C
    struct NiPick* m_pPickSunglare;        // +0x0A8
    NiPointer<NiLight> m_spSkyLight;       // +0x0AC: NiDirectionalLight
    NiPointer<NiLight> m_spUnknown0B0;     // +0x0B0: never set
    NiPointer<NiLight> m_spUnknown0B4;     // +0x0B4: never set
    float m_afWindVelocityCurrWeather[3];  // +0x0B8
    float m_afWindVelocityNextWeather[3];  // +0x0C4
    float m_fSmoothedSunglareVis;          // +0x0D0
    float m_fSunglareFaderMax;             // +0x0D4
    float m_fSunglareFaderAngleMax;        // +0x0D8
    float m_fSunriseHour;                  // +0x0DC
    float m_fSunsetHour;                   // +0x0E0
    float m_fSunriseDuration;              // +0x0E4
    float m_fSunsetDuration;               // +0x0E8
    float m_fFogDepthChangeSpeed;          // +0x0EC
    float m_afTransitionTimes[16];         // +0x0F0: ambient, fog, sky, sun: pre/post sunrise, pre/post sunset
    float m_fStarsPostSunsetStart;         // +0x130
    float m_fStarsPreSunriseFinish;        // +0x134
    float m_fStarsFadingDuration;          // +0x138
    int m_iActiveRainParticles;            // +0x13C
    int m_iActiveSnowParticles;            // +0x140
    IteratedList m_kActiveParticles;       // +0x144
    IteratedList m_kInactiveParticles;     // +0x158
    float m_fHoursBetweenWeatherChanges;   // +0x16C
    float m_fTransitionScalar;             // +0x170
    float m_fHoursRemaining;               // +0x174
    float m_fActiveThunderFlashIntensity;  // +0x178
    float m_fPrecipitationFallSpeed;       // +0x17C
    float m_fSnowFallSpeedScale;           // +0x180
    float m_fSnowHighKill;                 // +0x184
    float m_fSnowLowKill;                  // +0x188
    float m_afSunTransitConstants[3];      // +0x18C
    bool m_bInactivateWeather;             // +0x198
    bool m_bUnderwaterPitchbendState;      // +0x199
    bool m_bRainRipples;                   // +0x19A
    bool m_bSnowRipples;                   // +0x19B
    bool m_bTimescaleClouds;               // +0x19C
    char m_pad19D[3];
    float m_afUnderwaterFog[5];            // +0x1A0: sunrise, day, sunset, night, indoor
    WeatherColor m_kUnderwaterColor;       // +0x1B4
    float m_fUnderwaterColorWeight;        // +0x1C0
    WeatherColor m_kSunglareFaderColor;         // +0x1C4
    Region* m_pLastActiveRegion;           // +0x1D0
    DataHandler* m_pDataHandler;           // +0x1D4
    Sound* m_pSoundUnderwater;             // +0x1D8
    float m_afSkyDomePosition[3];          // +0x1DC
    int m_iSunGlareRayTestLoadBalancer;    // +0x1E8
    bool m_bUnknown1EC;                    // +0x1EC
};
MW_ASSERT_OFFSET(Weather, m_kSunDiscSunset, 0xD4);
MW_ASSERT_OFFSET(Weather, m_fWindSpeed, 0x100);
MW_ASSERT_OFFSET(WeatherController, m_pCurrentWeather, 0x3C);
MW_ASSERT_OFFSET(WeatherController, m_spSkyRoot, 0x4C);
MW_ASSERT_OFFSET(WeatherController, m_kCurrentFogColor, 0x9C);
MW_ASSERT_OFFSET(WeatherController, m_fSmoothedSunglareVis, 0xD0);
MW_ASSERT_OFFSET(WeatherController, m_kActiveParticles, 0x144);
MW_ASSERT_OFFSET(WeatherController, m_pLastActiveRegion, 0x1D0);
MW_ASSERT_SIZE(WeatherController, 0x1F0);

#endif // GAME_WEATHER_CONTROLLER_H
