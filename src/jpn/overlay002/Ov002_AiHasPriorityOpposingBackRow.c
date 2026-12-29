#include "../game/ov002_ai.h"
#include "../game/ov002_ai_targets.h"

int Ov002_AiHasPriorityOpposingBackRow(Ov002Effect *effect) {
    return Ov002_AiCountPrioritySpellsAndTraps(1 - effect->player) > 0;
}
