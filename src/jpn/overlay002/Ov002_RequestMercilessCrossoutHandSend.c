#include "game/types.h"
#include "../game/ov002_request.h"

void Ov002_RequestMercilessCrossoutHandSend(int player, int opposingEffect, int count) {
    Ov002_StartPlayerRequest(player, 4, (u16)opposingEffect, (u16)count);
}
