#include "game/types.h"

extern void Ov002_StartPlayerRequest(int player, int kind, u16 first, u16 second);

void Ov002_RequestDieRoll(int player, int slot) {
    Ov002_StartPlayerRequest(player, 22, (u16)slot, 0);
}
