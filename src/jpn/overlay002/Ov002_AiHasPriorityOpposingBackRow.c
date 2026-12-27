#include "../game/ov002_ai.h"

extern int Ov002_AiCountPrioritySpellsAndTraps(unsigned int player);

int Ov002_AiHasPriorityOpposingBackRow(Ov002Effect *effect) {
    return Ov002_AiCountPrioritySpellsAndTraps(1 - effect->player) > 0;
}
