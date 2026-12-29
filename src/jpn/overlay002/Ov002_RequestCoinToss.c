#include "game/types.h"
#include "../game/ov002_request.h"

void Ov002_RequestCoinToss(int player, int slot, int count, int prediction) {
    Ov002_StartPlayerRequest(player, 21, slot, (u8)count | ((u8)prediction << 8));
}
