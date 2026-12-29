#include "game/types.h"
#include "../game/ov002_request.h"

void Ov002_RequestChooseOtherHandCard(int player, int effectId, int reveal) {
    Ov002_StartPlayerRequest(player, 6, (u16)effectId, (u16)reveal);
}
