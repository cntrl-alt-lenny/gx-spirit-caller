#include "../game/ov002_ai.h"

extern int Ov002_CountMonsters(int player);
extern int func_ov002_02294828(Ov002Effect *effect, int);

int Ov002_AiUsesReturnFromTheDifferentDimension(Ov002Effect *effect, Ov002Effect *previous) {
    int player = effect->player;
    int side = player & 1;
    int lifePoints = *(int *)((char *)&DUEL + side * (int)sizeof(Ov002Player));

    if (lifePoints >= 6000) {
        return 0;
    }
    if (Ov002_CountMonsters(1 - player) != 0) {
        return 0;
    }
    return func_ov002_02294828(effect, previous);
}
