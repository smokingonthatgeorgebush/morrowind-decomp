// MobileActor: what the readied weapon's animation group selects.
#include <game/anim_group.h>
#include <game/mobile.h>

int MobileActor::GetWeaponTypeOffset() {
    int iResult = 0;
    if (!GetActorBit(13)) return 0;
    switch (GetReadiedWeaponAnimationGroup()) {
    case ANIM_GROUP_HAND_TO_HAND:
        iResult = 15;
        break;
    case ANIM_GROUP_CROSSBOW:
    case ANIM_GROUP_BOW_AND_ARROW:
    case ANIM_GROUP_THROW_WEAPON:
    case ANIM_GROUP_WEAPON_ONE_HAND:
    case ANIM_GROUP_PICK_PROBE:
        iResult = 30;
        break;
    case ANIM_GROUP_WEAPON_TWO_HAND:
        iResult = 45;
        break;
    case ANIM_GROUP_WEAPON_TWO_WIDE:
        iResult = 60;
        break;
    }
    return iResult;
}

int MobileActor::GetWeaponTypeGroup() {
    int iResult = 0;
    if (!GetActorBit(13)) return 0;
    switch (GetReadiedWeaponAnimationGroup()) {
    case ANIM_GROUP_HAND_TO_HAND:
        iResult = 9;
        break;
    case ANIM_GROUP_CROSSBOW:
    case ANIM_GROUP_BOW_AND_ARROW:
    case ANIM_GROUP_THROW_WEAPON:
    case ANIM_GROUP_WEAPON_ONE_HAND:
    case ANIM_GROUP_PICK_PROBE:
        iResult = 10;
        break;
    case ANIM_GROUP_WEAPON_TWO_HAND:
        iResult = 11;
        break;
    case ANIM_GROUP_WEAPON_TWO_WIDE:
        iResult = 12;
        break;
    }
    return iResult;
}
