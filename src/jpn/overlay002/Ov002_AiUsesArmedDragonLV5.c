#include "../game/ov002_ai.h"

extern int Ov002_AiCountPriorityMonsterTargets(Ov002Effect *effect, int player, int unused2);

int Ov002_AiUsesArmedDragonLV5(Ov002Effect *effect) {
    return Ov002_AiCountPriorityMonsterTargets(effect, 1 - effect->player, 1) != 0;
}
