#include "game/types.h"
#include "../game/ov002_request.h"

void Ov002_RequestTyrantDragonTribute(int player, u16 excludedLocation, int type, int count) {
    Ov002_StartPlayerRequest(player, 9, excludedLocation, (u8)count | ((u8)type << 8));
}
