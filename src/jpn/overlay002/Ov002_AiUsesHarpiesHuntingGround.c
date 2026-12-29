#include "../game/ov002_ai.h"
#include "../game/ov002_field_counts.h"

int Ov002_AiUsesHarpiesHuntingGround(Ov002Effect *effect, Ov002Effect *previous) {
    if (Ov002_CountSpellsAndTraps(1 - effect->player) == 0) {
        return 0;
    }
    return Ov002_AiCanReplaceDifferentFieldSpell(effect, previous);
}
