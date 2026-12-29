#include "game/types.h"
#include "../game/ov002_request.h"

void Ov002_RequestRandomDiscard(int player, int opposingEffect, int count) {
    Ov002_StartPlayerRequest(player, 3, (u16)opposingEffect, (u16)count);
}
