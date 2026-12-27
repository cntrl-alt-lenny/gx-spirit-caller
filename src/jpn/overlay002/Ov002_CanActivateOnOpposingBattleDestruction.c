#include "../game/ov002_effect_steps.h"

int Ov002_CanActivateOnOpposingBattleDestruction(Ov002Effect *effect) {
    unsigned short locationFlags;
    unsigned int eventValue;

    locationFlags = effect->locationFlags;
    if (((unsigned)(locationFlags << 0x14) >> 0x1a) != 0x16) {
        goto ret0;
    }
    eventValue = effect->value;
    if (((eventValue << 0x16) >> 0x1f) == ((unsigned)(locationFlags << 0x1f) >> 0x1f)) {
        return 0;
    }
    return 2;
ret0:
    return 0;
}
