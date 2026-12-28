#include "../game/ov002_ai.h"

extern int Ov002_SlotHasEffect(int player, int slot, int effectId);

int Ov002_AiLacksMatchingPlayerEffect(Ov002Effect *effect) {
    return Ov002_SlotHasEffect(effect->player, PLAYER_EFFECTS, effect->id) == 0;
}
