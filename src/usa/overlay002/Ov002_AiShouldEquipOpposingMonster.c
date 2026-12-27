#include "../game/ov002_ai.h"

extern int Ov002_AiCompareBoards(unsigned int player);
extern int func_ov002_02280ce4(Ov002Effect *effect, unsigned int player, int exclude,
        int allowFallback);
extern int Ov002_GetSlotAttack(unsigned int, int);

int Ov002_AiShouldEquipOpposingMonster(Ov002Effect *effect) {
    int target;

    if (Ov002_AiCompareBoards(effect->player) >= 0) {
        return 0;
    }
    target = func_ov002_02280ce4(effect, 1 - effect->player, -1, 0);
    if (target >= 0 && Ov002_GetSlotAttack(1 - effect->player, target) >= 1300) {
        return 1;
    }
    return 0;
}
