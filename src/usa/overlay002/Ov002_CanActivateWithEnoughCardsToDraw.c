#include "../game/ov002_effect_steps.h"

extern int data_ov002_022cf09c[];

int Ov002_CanActivateWithEnoughCardsToDraw(Ov002Effect *effect) {
    int threshold;
    int player;
    int count;
    switch (effect->id) {
    case GRACEFUL_CHARITY:
        threshold = 3;
        break;
    case POT_OF_GREED:
        threshold = 2;
        break;
    default:
        threshold = 1;
        break;
    }
    player = (effect->player ^ effect->swapPlayer) & 1;
    count = *(int *)((char *)data_ov002_022cf09c + player * (int)sizeof(Ov002Player));
    return (unsigned)count >= (unsigned)threshold;
}
