#include "../game/ov002_effect_steps.h"

extern char gOv002_HandCounts[];

int Ov002_CanActivateWithEmptyHand(Ov002Effect *effect) {
    int v = *(int *)(gOv002_HandCounts + (effect->player & 1) * (int)sizeof(Ov002Player));

    return v == 0;
}
