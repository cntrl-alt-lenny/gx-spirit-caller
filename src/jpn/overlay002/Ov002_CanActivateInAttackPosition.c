#include "../game/ov002_effect_steps.h"

extern char data_ov002_022cf0c2[];

int Ov002_CanActivateInAttackPosition(Ov002Effect *effect) {
    unsigned short v = *(unsigned short *)(data_ov002_022cf0c2 + (effect->player & 1) *
            (int)sizeof(Ov002Player) +
            effect->slot * (int)sizeof(Ov002Slot));
    return v == 0;
}
