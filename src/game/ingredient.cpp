// TES3::Ingredient: construction and destruction.
#include <stdlib.h>
#include <string.h>
#include <game/ingredient.h>

Ingredient::Ingredient() {
    memset(m_szModel, 0, sizeof(m_szModel));
    memset(m_szName, 0, sizeof(m_szName));
    memset(m_szIcon, 0, sizeof(m_szIcon));
    m_pcScript = 0;
    memset(&m_fWeight, 0, 0x38);   // weight, value and the effects
    int i;
    for (i = 0; i < 4; i++) m_aiEffects[i] = -1;
    for (i = 0; i < 4; i++) m_aiEffectSkillIDs[i] = -1;
    for (i = 0; i < 4; i++) m_aiEffectAttributeIDs[i] = -1;
    m_kObjectType.m_iType = 0x52474E49;   // INGR
    SetSharedStrings(true);
}

Ingredient::~Ingredient() {
    if (!GetSharedStrings() && m_pcScript) free(m_pcScript);
}
