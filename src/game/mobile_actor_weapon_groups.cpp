// MobileActor: what the readied weapon's animation group selects.
#include <game/mobile.h>

int MobileActor::GetWeaponTypeOffset() {
    int iResult = 0;
    if (!GetActorBit(13)) return 0;
    switch (GetReadiedWeaponAnimationGroup()) {
    case 0x89:
        iResult = 15;
        break;
    case 0x8A:
    case 0x8B:
    case 0x8C:
    case 0x8D:
    case 0x91:
        iResult = 30;
        break;
    case 0x8E:
        iResult = 45;
        break;
    case 0x8F:
        iResult = 60;
        break;
    }
    return iResult;
}

int MobileActor::GetWeaponTypeGroup() {
    int iResult = 0;
    if (!GetActorBit(13)) return 0;
    switch (GetReadiedWeaponAnimationGroup()) {
    case 0x89:
        iResult = 9;
        break;
    case 0x8A:
    case 0x8B:
    case 0x8C:
    case 0x8D:
    case 0x91:
        iResult = 10;
        break;
    case 0x8E:
        iResult = 11;
        break;
    case 0x8F:
        iResult = 12;
        break;
    }
    return iResult;
}
