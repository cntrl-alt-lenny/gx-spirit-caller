#include "game/ov002_areas.h"


/* The u16 parameters in the definition add narrowing instructions here. */
extern void Ov002_QueueAddSlotEffect(int player, int slot, int effect, int kind, int value);

void Ov002_AddPlayerEffect(int player, int a, int b, int c) {
    Ov002_QueueAddSlotEffect(player, PLAYER_EFFECTS, a, b, c);
}
