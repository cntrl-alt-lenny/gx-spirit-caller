#include "../game/ov002_ai.h"

extern int func_ov002_02281964(int player);
extern int Ov002_AiCountPriorityMonsterTargets(void *effect, int player, int);
extern int Ov002_CountMonsters(int notB0);

int Ov002_AiRepliesWithNonAggressionArea(Ov002Effect *effect) {
    if (func_ov002_02281964(effect->player) == 0) {
        return 0;
    }
    if (Ov002_AiCountPriorityMonsterTargets(effect, 1 - effect->player, 0) != 0) {
        return 0;
    }
    return Ov002_CountMonsters(1 - effect->player) < 2;
}
