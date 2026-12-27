#include "../game/ov002_ai.h"

extern int Ov002_CanStillEnterBattlePhase(int player);
extern int Ov002_GetFittingSlotsInCurrentMode(void *effect);
extern int func_ov002_0228cf9c(int player, int mask, int limitTo1400);
extern unsigned short data_ov002_022cf0c2[];

int Ov002_AiUsesCard6197(Ov002Effect *effect) {
    int result;

    if (Ov002_CanStillEnterBattlePhase(effect->player) == 0) {
        return 0;
    }
    if (*(unsigned short *)((char *)data_ov002_022cf0c2 + (effect->player & 1) *
            (int)sizeof(Ov002Player) + effect->slot * 20) != 0) {
        return 0;
    }
    result = Ov002_GetFittingSlotsInCurrentMode(effect);
    return func_ov002_0228cf9c(effect->player, result, 1) >= 0;
}
