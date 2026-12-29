#include "../game/ov002_ai.h"
#include "../game/ov002_field_counts.h"
#include "../game/ov002_slot_effects.h"

int Ov002_AiUsesCard5189(Ov002Effect *effect, Ov002Effect *previous) {
    if (Ov002_CountCopyEffects(effect->copy, effect->id) < 3) {
        return Ov002_AiHasListableCards(effect, previous);
    }
    return Ov002_CountMonsters(1 - effect->player) > 1;
}
