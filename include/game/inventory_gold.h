// The piles of gold that stand for more than one coin.
#ifndef GAME_INVENTORY_GOLD_H
#define GAME_INVENTORY_GOLD_H

class BaseObject;

struct GoldPile {
    const char* m_pcID;
    int m_iValue;
    BaseObject* m_pObject;
};

// The first is the single coin (g_pGoldItem is its object).
extern GoldPile g_akGoldPiles[5];   // 0x00791c58: working name

#endif // GAME_INVENTORY_GOLD_H
