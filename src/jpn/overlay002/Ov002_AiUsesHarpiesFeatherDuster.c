#include "../game/ov002_ai.h"
#include "../game/ov002_field_counts.h"

int Ov002_AiUsesHarpiesFeatherDuster(Ov002Effect *effect) {
    return Ov002_CountSpellsAndTraps(1 - effect->player) > 1;
}
