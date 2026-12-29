#include "game/types.h"
#include "../game/ov002_request.h"

void Ov002_RequestGraveCardChoice(int player, int effectId, int filter) {
    Ov002_StartPlayerRequest(player, 17, (u16)effectId, (u16)filter);
}
