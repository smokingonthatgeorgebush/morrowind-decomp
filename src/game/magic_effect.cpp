// TES3::MagicEffect: construction, destruction and the effect's sounds.
#include <stdlib.h>
#include <string.h>
#include <game/data_handler.h>
#include <game/magic_effect.h>

void MagicEffect::ClearData() {
    memset(m_szIcon, 0, sizeof(m_szIcon));
    memset(m_szParticleTexture, 0, sizeof(m_szParticleTexture));
    memset(m_szBoltSound, 0, sizeof(m_szBoltSound));
    memset(m_szHitSound, 0, sizeof(m_szHitSound));
    memset(m_szAreaSound, 0, sizeof(m_szAreaSound));
    memset(m_szCastSound, 0, sizeof(m_szCastSound));
    bool bSharedStrings = (m_uiObjectFlags >> 3) & 1;
    if (!bSharedStrings) {
        if (m_pcCastEffect) free(m_pcCastEffect);
        if (m_pcBoltEffect) free(m_pcBoltEffect);
        if (m_pcHitEffect) free(m_pcHitEffect);
        if (m_pcAreaEffect) free(m_pcAreaEffect);
    }
    m_pcCastEffect = 0;
    m_pcBoltEffect = 0;
    m_pcHitEffect = 0;
    m_pcAreaEffect = 0;
    memset(&m_iSchool, 0, 0x24);
    m_fSpeed = 1.0f;
    m_fSize = 1.0f;
    m_iID = -1;
    if (m_pcDescription) free(m_pcDescription);
    m_pcDescription = 0;
    m_iDescriptionFileOffset = 0;
    m_kObjectType.m_iType = 0x4645474D;   // 'MGEF'
    SetObjectModified(false);
    SetFlag01(false);
    SetSourceMod(0);
    SetDeleted(true);
    SetSharedStrings(true);
}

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

// The school's failure sound, else the general one.
// NOT MATCHING YET (0x004a9f00): ours is 8 bytes short: VC6 cross-jumps the
// Destruction case into the Restoration case's identical "load the data
// handler into eax" prefix; the original keeps every case separate.
Sound* MagicEffect::GetSpellFailureSound() {
    Sound* pDefault = g_pDataHandler->m_pNonDynamicData->FindSound("Spell Failure");
    Sound* pSound = 0;
    switch (m_iSchool) {
    case 0: pSound = g_pDataHandler->m_pNonDynamicData->FindSound("Spell Failure Alteration"); break;
    case 1: pSound = g_pDataHandler->m_pNonDynamicData->FindSound("Spell Failure Conjuration"); break;
    case 2: pSound = g_pDataHandler->m_pNonDynamicData->FindSound("Spell Failure Destruction"); break;
    case 3: pSound = g_pDataHandler->m_pNonDynamicData->FindSound("Spell Failure Illusion"); break;
    case 4: pSound = g_pDataHandler->m_pNonDynamicData->FindSound("Spell Failure Mysticism"); break;
    case 5: pSound = g_pDataHandler->m_pNonDynamicData->FindSound("Spell Failure Restoration"); break;
    }
    if (!pSound) pSound = pDefault;
    return pSound;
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
