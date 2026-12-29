#include "game/types.h"
#include "../game/ov002_request.h"

void Ov002_RequestChooseHandCard(int player, int effectId) {
    Ov002_StartPlayerRequest(player, 7, (u16)effectId, 0);
}
