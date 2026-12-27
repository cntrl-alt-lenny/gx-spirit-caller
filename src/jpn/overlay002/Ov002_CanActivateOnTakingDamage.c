#include "../game/ov002_effect_steps.h"

int Ov002_CanActivateOnTakingDamage(Ov002Effect *effect) {
    switch (effect->event) {
    case 0xf:
        if (((effect->value << 10) >> 31) == effect->player) {
            return 1;
        }
        goto ret0;
    case 0x10:
        if (((effect->value << 15) >> 31) == effect->player) {
            return 1;
        }
        goto ret0;
    default:
ret0:
        return 0;
    }
}
