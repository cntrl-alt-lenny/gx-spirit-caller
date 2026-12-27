#include "../game/ov002_ai.h"

extern int func_ov002_02281964(int player);
extern int Ov002_AiCountPriorityMonsterTargets(Ov002Effect *effect, int player, int);
extern int Ov002_AiCompareBoards(int player);

int Ov002_AiShouldDiscardForRemoval(Ov002Effect *effect) {
    if (func_ov002_02281964(effect->player) == 0) {
        return 0;
    }
    if (Ov002_AiCountPriorityMonsterTargets(effect, 1 - effect->player, 1) != 0) {
        return 1;
    }
    return Ov002_AiCompareBoards(effect->player) < 0;
}
