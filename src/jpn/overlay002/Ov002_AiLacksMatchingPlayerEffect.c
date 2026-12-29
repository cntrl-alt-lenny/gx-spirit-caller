#include "../game/ov002_ai.h"
#include "../game/ov002_slot_effects.h"

int Ov002_AiLacksMatchingPlayerEffect(Ov002Effect *effect) {
    return Ov002_SlotHasEffect(effect->player, PLAYER_EFFECTS, effect->id) == 0;
}
