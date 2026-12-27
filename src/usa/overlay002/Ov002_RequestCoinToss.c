#include "game/types.h"

extern void Ov002_StartPlayerRequest(int player, int kind, u16 first, u16 second);

void Ov002_RequestCoinToss(int player, int slot, int count, int prediction) {
    Ov002_StartPlayerRequest(player, 21, slot, (u8)count | ((u8)prediction << 8));
}
