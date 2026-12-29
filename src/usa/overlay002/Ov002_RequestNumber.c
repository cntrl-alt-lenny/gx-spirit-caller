#include "game/types.h"
#include "../game/ov002_request.h"

void Ov002_RequestNumber(int player, int effectId, int amount) {
    Ov002_StartPlayerRequest(player, 23, (u16)effectId, (u16)amount);
}
