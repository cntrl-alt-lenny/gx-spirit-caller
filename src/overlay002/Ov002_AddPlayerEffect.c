#include "game/ov002_areas.h"

/* Ov002_AddPlayerEffect: C-42 — sibling of Ov002_DestroyHandCard (different helper target). */

/* The u16 parameters in the definition add narrowing instructions here. */
extern void Ov002_QueueAddSlotEffect(int player, int slot, int effect, int kind, int value);

void Ov002_AddPlayerEffect(int player, int a, int b, int c) {
    Ov002_QueueAddSlotEffect(player, PLAYER_EFFECTS, a, b, c);
}
