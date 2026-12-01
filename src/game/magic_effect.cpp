// TES3::MagicEffect: construction, destruction and the effect's sounds.
#include <stdlib.h>
#include <game/magic_effect.h>

MagicEffect::MagicEffect() {
    m_pcDescription = 0;
    m_pcCastEffect = 0;
    m_pcBoltEffect = 0;
    m_pcHitEffect = 0;
    m_pcAreaEffect = 0;
    ClearData();
}

MagicEffect::~MagicEffect() {
    if (m_pcDescription) free(m_pcDescription);
    bool bShared = (m_uiObjectFlags >> 3) & 1;
    if (!bShared) {
        if (m_pcCastEffect) free(m_pcCastEffect);
        if (m_pcBoltEffect) free(m_pcBoltEffect);
        if (m_pcHitEffect) free(m_pcHitEffect);
        if (m_pcAreaEffect) free(m_pcAreaEffect);
    }
}

const char* MagicEffect::GetCastSoundID() {
    if (m_szCastSound[0]) return m_szCastSound;
    return g_apcMagicSchoolSounds[m_iSchool][0];
}

const char* MagicEffect::GetBoltSoundID() {
    if (m_szBoltSound[0]) return m_szBoltSound;
    return g_apcMagicSchoolSounds[m_iSchool][1];
}

const char* MagicEffect::GetHitSoundID() {
    if (m_szHitSound[0]) return m_szHitSound;
    return g_apcMagicSchoolSounds[m_iSchool][2];
}

const char* MagicEffect::GetAreaSoundID() {
    if (m_szAreaSound[0]) return m_szAreaSound;
    return g_apcMagicSchoolSounds[m_iSchool][3];
}
