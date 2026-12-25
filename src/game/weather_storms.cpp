// The Update functions of the ash storm, the blight storm and the blizzard.
#include <math.h>
#include <game/mobile.h>
#include <game/node_cast.h>
#include <game/node_children.h>
#include <game/quaternion.h>
#include <game/render_properties.h>
#include <game/spell_list.h>
#include <game/weather_update.h>
#include <ni/NiClasses.h>
#include <ni/NiMaterialProperty.h>
#include <ni/NiNode.h>

// NetImmerse's NiPoint2 (only what the storms need).
struct NiPoint2 {
    NiPoint2() {}
    NiPoint2(const NiPoint2& kPoint);   // 0x006f19c0
    void Unitize() {
        float fLength = (float)sqrt(x * x + y * y);
        if (fLength > 1e-06f) {
            float fInverse = 1.0f / fLength;
            x *= fInverse;
            y *= fInverse;
        } else {
            x = 0.0f;
            y = 0.0f;
        }
    }
    float x;
    float y;
};
extern const NiPoint2 g_kUnitY2;        // 0x007ded94: (0, 1)

// NiObject's first virtual functions; NiObject itself is still a stub.
struct StormObject : public NiRefObject {
    virtual const NiRTTI* GetRTTI() const;
};

struct WindVelocity : public NiPoint3 {
    bool operator==(const NiPoint3& kOther) const;    // 0x00442270
};

static inline float GetWindLength(const NiPoint3& kWind) {
    if (*(const WindVelocity*)&kWind == NiPoint3::ZERO) return 0.0f;
    return kWind.Length();
}

// The alphas the storms' particles have now, to begin with -1.
extern float g_fAshAlpha;        // 0x00785fb0
extern float g_fBlightAlpha;     // 0x00785fb4
extern float g_fBlizzardAlpha;   // 0x00785fb8

// Turns a node about the up axis.
#define TURN_NODE(pTurned, fAngle)                                                  \
    {                                                                               \
        WeatherNodeTransform* pTransform = (WeatherNodeTransform*)pTurned;          \
        Quaternion kQuaternion;                                                  \
        NiMatrix3 kRotation;                                                        \
        Quaternion* pAngle = kQuaternion.FromAngleAxis(fAngle, g_kVfxUpAxis);    \
        pAngle->ToRotation(kRotation);                                              \
        pTransform->m_kLocalRotation.Assign(kRotation);                             \
    }

#define STORM_CHILDREN(spStorm) ((NodeChildren*)(NiNode*)m_pController->spStorm)

#define AS_KIND(Type, pObject, Kind) (Type*)(IsKindOf((StormObject*)pObject, &Kind::m_RTTI) ? pObject : 0)

// Gives the material of each particle system's first child the alpha. A
// function of this size would not be inlined.
#define SET_STORM_ALPHA(spStorm, fAlpha)                                                        \
    NiPointer<MaterialProperty> spMaterial = 0;                                                    \
    for (unsigned int i = 0; STORM_CHILDREN(spStorm)->GetSize() > i; i++) {                      \
        NiAVObject* pChild = STORM_CHILDREN(spStorm)->GetAt(i);                                 \
        if (pChild) {                                                                           \
            NodeChildren* pSystem = AS_KIND(NodeChildren, pChild, NiBSParticleNode);  \
            if (pSystem) {                                                                      \
                NiAVObject* pParticles = pSystem->GetAt(0);                                     \
                if (pParticles) {                                                               \
                    NiProperty* pProperty = pParticles->GetProperty(NiProperty::MATERIAL);      \
                    if (pProperty) {                                                            \
                        spMaterial = AS_KIND(MaterialProperty, pProperty, NiMaterialProperty);     \
                        if (spMaterial) {                                                       \
                            spMaterial->SetAlpha(fAlpha);                                       \
                            spMaterial = 0;                                                     \
                            pParticles->UpdateProperties();                                     \
                        }                                                                       \
                    }                                                                           \
                }                                                                               \
            }                                                                                   \
        }                                                                                       \
    }

// Shows the storm from its threshold on, except under water.
#define UPDATE_STORM(spStorm, g_fAlpha)                                                             \
    if (!(fStrength < m_fStormThreshold)) {                                                         \
        if (m_pController->m_bUnderwaterPitchbendState) m_pController->spStorm->SetAppCulled(true); \
        else m_pController->spStorm->SetAppCulled(false);                                           \
        float fAlpha = (fStrength - m_fStormThreshold) / (1.0f - m_fStormThreshold);                \
        if (g_fAlpha != fAlpha) {                                                                   \
            g_fAlpha = fAlpha;                                                                      \
            SET_STORM_ALPHA(spStorm, fAlpha)                                                        \
        }                                                                                           \
    } else {                                                                                        \
        m_pController->spStorm->SetAppCulled(true);                                                 \
    }

static inline NiPoint3 GetWindVelocity(const NiPoint2& kDirection, float fSpeed) {
    NiPoint3 kVelocity;
    kVelocity.x = kDirection.x * fSpeed;
    kVelocity.y = kDirection.y * fSpeed;
    kVelocity.z = 0.0f;
    return kVelocity;
}

// Declares kDirection: from the storm's origin to the player's sky. It is
// built in place, NetImmerse's explicit constructor call (see NiPoint3.h).
#define GET_STORM_DIRECTION                                                 \
    NiPoint2 kDirection;                                                    \
    {                                                                       \
        NiPoint3 kPosition;                                                 \
        kPosition = *(NiPoint3*)m_pController->m_afSkyDomePosition;         \
        NiPoint2 kOffset;                                                   \
        kOffset.x = kPosition.x - m_fStormOriginX;                          \
        kOffset.y = kPosition.y - m_fStormOriginY;                          \
        kDirection.NiPoint2::NiPoint2(kOffset);                             \
    }                                                                       \
    kDirection.Unitize();

// Turns the storm and the clouds away from the origin, and the wind with them.
#define BLOW_FROM_ORIGIN(iWeather, spStorm)                                                     \
    NiPoint3 kVelocity = GetWindVelocity(kDirection, fWind);                                    \
    float fAngle = (float)acos(g_kUnitY2.x * kDirection.x + g_kUnitY2.y * kDirection.y);        \
    if (!(kDirection.x < 0.0f)) fAngle *= -1.0f;                                                \
    TURN_NODE((NiNode*)m_pController->spStorm, fAngle)                                          \
    if (m_pController->m_pCurrentWeather->m_iIndex == iWeather) {                               \
        TURN_NODE(m_pController->m_apTriShapes[1], fAngle)                                      \
        CURRENT_WIND = kVelocity;                                                               \
    } else {                                                                                    \
        TURN_NODE(m_pController->m_apTriShapes[2], fAngle)                                      \
        NEXT_WIND = kVelocity;                                                                  \
    }

void WeatherAshstorm::Update(float fStrength, float fDeltaTime) {   // 0x0044ddb0
    GET_STORM_DIRECTION
    PICK_WIND_SPEED(6, GetWindLength)
    BLOW_FROM_ORIGIN(6, m_spAshCloud)
    UPDATE_STORM(m_spAshCloud, g_fAshAlpha)
    UpdateAmbientSound(this, fStrength, true);
}

void WeatherBlight::Update(float fStrength, float fDeltaTime) {   // 0x0044efb0
    float fRoll = TES3_Rand(0) * (1.0f / 32767.0f);
    float fChance = fStrength * m_fDiseaseChance * fDeltaTime;
    GET_STORM_DIRECTION
    PICK_WIND_SPEED(7, GetWindLength)
    BLOW_FROM_ORIGIN(7, m_spBlightCloud)
    // The player catches one of the blight diseases.
    if (fRoll <= fChance && fStrength <= m_fDiseaseMaxStrength) {
        unsigned int uiDiseases = m_kDiseases.m_uiCount;
        int iPick = (int)floor((double)uiDiseases * (TES3_Rand(0) * (1.0f / 32767.0f)));
        IteratedList::Node* pNode = m_kDiseases.GetFirst();
        for (int i = 0; i < iPick; i++) pNode = m_kDiseases.GetNext();
        if (pNode) g_pWorldController->GetMobilePlayer()->GetSpellList()->AddByObject((Spell*)pNode->m_pData);
    }
    UPDATE_STORM(m_spBlightCloud, g_fBlightAlpha)
    UpdateAmbientSound(this, fStrength, true);
}

void WeatherBlizzard::Update(float fStrength, float fDeltaTime) {   // 0x00451380
    PICK_WIND_SPEED(9, GetWindLength)
    BLOW_ALONG_Y(9)
    TURN_NODE((NiNode*)m_pController->m_spBlizzard, 4.712389f)   // three quarters of a turn
    UPDATE_STORM(m_spBlizzard, g_fBlizzardAlpha)
    UpdateAmbientSound(this, fStrength, true);
}
