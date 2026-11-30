// TES3::MagicEffect: construction and destruction.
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
