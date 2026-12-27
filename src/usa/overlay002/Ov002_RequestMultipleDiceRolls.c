#include "game/types.h"

extern void Ov002_StartPlayerRequest(int player, int kind, u16 first, u16 second);

/* The request stores the number of rolls after the first. */
void Ov002_RequestMultipleDiceRolls(int player, int slot, int count) {
    Ov002_StartPlayerRequest(player, 22, (u16)slot, (u16)(count - 1));
}
