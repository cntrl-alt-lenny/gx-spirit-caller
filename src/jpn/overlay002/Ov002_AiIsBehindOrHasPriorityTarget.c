#include "../game/ov002_ai.h"

extern int Ov002_AiCompareBoards(int player);
extern int Ov002_AiCountPriorityMonsterTargets(Ov002Effect *effect, int player, int unused2);

int Ov002_AiIsBehindOrHasPriorityTarget(Ov002Effect *effect) {
    if (Ov002_AiCompareBoards(effect->player) < 0) {
        return 1;
    }
    return Ov002_AiCountPriorityMonsterTargets(effect, 1 - effect->player, 0) != 0;
}
