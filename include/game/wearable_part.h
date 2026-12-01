// One body part an armour or clothing item covers (MWSE WearablePart).
#ifndef GAME_WEARABLE_PART_H
#define GAME_WEARABLE_PART_H

#include <mw/common.h>

class BodyPart;

struct WearablePart {
    signed char m_cPart;       // +0x00: the body part slot, -1 unused
    char m_pad01[3];
    BodyPart* m_pMale;         // +0x04: the body part's id until resolved
    BodyPart* m_pFemale;       // +0x08
};
MW_ASSERT_SIZE(WearablePart, 0x0C);

#endif // GAME_WEARABLE_PART_H
