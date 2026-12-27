#include "../game/ov002_ai.h"

extern int Ov002_CountSpellsAndTraps(unsigned int);

int Ov002_AiRepliesWithOrderToSmash(Ov002Effect *effect) {
    return Ov002_CountSpellsAndTraps(1 - effect->player) >= 2;
}
