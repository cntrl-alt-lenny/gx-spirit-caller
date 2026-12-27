#include "../game/ov002_effect_steps.h"

extern char data_ov002_022cf098[];

int Ov002_CanActivateWithEmptyHand(Ov002Effect *effect) {
    int v = *(int *)(data_ov002_022cf098 + (effect->player & 1) * (int)sizeof(Ov002Player));

    return v == 0;
}
