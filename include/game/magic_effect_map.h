// Walking the instances of a magic source's effect (MagicSourceInstance's
// m_aEffects).
#ifndef GAME_MAGIC_EFFECT_MAP_H
#define GAME_MAGIC_EFFECT_MAP_H

#include <game/magic_instance.h>
#include <game/spell_effects.h>

// NiTMapBase's GetFirstPos: the first item in the table.
static inline MagicEffectMap::Item* GetFirstItem(MagicEffectMap* pMap) {
    for (unsigned int i = 0; i < pMap->m_uiHashSize; i++) {
        if (pMap->m_ppkHashTable[i]) return pMap->m_ppkHashTable[i];
    }
    return 0;
}

// NiTMapBase's GetNext: copies the item's key and value and steps to the
// next item.
static inline void GetNextItem(MagicEffectMap* pMap, MagicEffectMap::Item*& pItem, const char*& pcKey, MagicEffectInstance& kValue) {
    pcKey = pItem->m_key;
    kValue = pItem->m_val;
    if (pItem->m_pkNext) {
        pItem = pItem->m_pkNext;
        return;
    }
    for (unsigned int i = pMap->KeyToHashIndex(pItem->m_key) + 1; i < pMap->m_uiHashSize; i++) {
        MagicEffectMap::Item* pNext = pMap->m_ppkHashTable[i];
        if (pNext) {
            pItem = pNext;
            return;
        }
    }
    pItem = 0;
}

#endif // GAME_MAGIC_EFFECT_MAP_H
