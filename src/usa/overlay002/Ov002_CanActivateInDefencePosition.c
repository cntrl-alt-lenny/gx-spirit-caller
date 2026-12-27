#include "../game/ov002_effect_steps.h"

extern char data_ov002_022cf0c2[];

int Ov002_CanActivateInDefencePosition(Ov002Effect *effect) {
    unsigned short battlePosition = *(unsigned short *)(data_ov002_022cf0c2 + (effect->player & 1) *
            (int)sizeof(Ov002Player) +
            effect->slot * (int)sizeof(Ov002Slot));
    return battlePosition != 0;
}
