#include "../game/ov002_ai.h"

int Ov002_AiUsesTremendousFire(Ov002Effect *effect) {
    int player = effect->player;
    int other = 1 - player;
    int ownLife, otherLife;

    player &= 1;
    other &= 1;
    ownLife = *(int *)((char *)&DUEL + player * (int)sizeof(Ov002Player));
    otherLife = *(int *)((char *)&DUEL + other * (int)sizeof(Ov002Player));
    return otherLife < ownLife + 500;
}
