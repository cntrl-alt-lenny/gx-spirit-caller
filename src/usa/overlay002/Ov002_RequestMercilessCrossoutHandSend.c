#include "game/types.h"

extern void Ov002_StartPlayerRequest(int player, int kind, u16 first, u16 second);

void Ov002_RequestMercilessCrossoutHandSend(int player, int opposingEffect, int count) {
    Ov002_StartPlayerRequest(player, 4, (u16)opposingEffect, (u16)count);
}
