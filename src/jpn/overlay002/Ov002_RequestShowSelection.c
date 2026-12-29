#include "game/types.h"
#include "../game/ov002_request.h"

void Ov002_RequestShowSelection(int player, int effectId, int selection) {
    Ov002_StartPlayerRequest(player, 19, (u16)effectId, (u16)selection);
}
