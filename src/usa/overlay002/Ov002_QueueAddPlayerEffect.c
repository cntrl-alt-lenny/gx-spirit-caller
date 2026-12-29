#include "game/ov002_areas.h"
#include "../game/ov002_slot_effects.h"

/* The u16 parameters in the definition add narrowing instructions here. */
extern void Ov002_QueueAddSlotEffect(int player, int slot, int effectKey, int kindAndParameter,
        int value);

void Ov002_QueueAddPlayerEffect(int player, int effectKey, int kindAndParameter, int value) {
    Ov002_QueueAddSlotEffect(player, PLAYER_EFFECTS, effectKey, kindAndParameter, value);
}
