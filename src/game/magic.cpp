// MagicSourceCombo: the effects of whatever the source is.
#include <game/alchemy.h>
#include <game/magic.h>

Effect* MagicSourceCombo::GetSourceEffects() {
    switch (m_ucSourceType) {
    case MAGIC_SOURCE_SPELL:
        return m_pSpell->m_akEffects;
    case MAGIC_SOURCE_ENCHANTMENT:
        return m_pEnchantment->m_akEffects;
    case MAGIC_SOURCE_ALCHEMY:
        return m_pAlchemy->m_akEffects;
    default:
        return 0;
    }
}
