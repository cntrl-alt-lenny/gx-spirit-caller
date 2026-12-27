#include "../game/ov002_ai.h"

extern int func_ov002_02280ce4(Ov002Effect *effect, unsigned int player, int exclude,
        unsigned int allowFallback);

int Ov002_AiHasOwnEquipTarget(Ov002Effect *effect, Ov002Effect *unusedPrevious) {
    return func_ov002_02280ce4(effect, effect->player, ~0, 0) >= 0;
}
