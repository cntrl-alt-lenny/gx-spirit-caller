#include "game/ov002_effect_steps.h"

extern char data_ov002_022cf178[];

int Ov002_CanActivateWithEmptyHand(Ov002Effect *effect) {
    int v = *(int *)(data_ov002_022cf178 + (effect->player & 1) * (int)sizeof(Ov002Player));

    return v == 0;
}
