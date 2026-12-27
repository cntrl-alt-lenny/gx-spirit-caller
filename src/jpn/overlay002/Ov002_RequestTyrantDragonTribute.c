#include "game/types.h"

extern void Ov002_StartPlayerRequest(int player, int kind, u16 first, u16 second);

void Ov002_RequestTyrantDragonTribute(int player, u16 excludedLocation, int type, int count) {
    Ov002_StartPlayerRequest(player, 9, excludedLocation, (u8)count | ((u8)type << 8));
}
