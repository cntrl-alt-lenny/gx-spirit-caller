#include "../game/ov002_ai.h"

extern int Ov002_CountSpellsAndTraps(int a);

int Ov002_AiUsesHarpiesFeatherDuster(Ov002Effect *effect) {
    return Ov002_CountSpellsAndTraps(1 - effect->player) > 1;
}
