#include "game/types.h"
#include "../game/ov002_request.h"

void Ov002_RequestMonsterType(int player, int effectId) {
    Ov002_StartPlayerRequest(player, 13, (u16)effectId, 0);
}
