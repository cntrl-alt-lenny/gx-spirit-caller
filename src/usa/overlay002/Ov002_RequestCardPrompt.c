#include "game/types.h"
#include "../game/ov002_request.h"

void Ov002_RequestCardPrompt(int player, int effectId) {
    Ov002_StartPlayerRequest(player, 18, (u16)effectId, 0);
}
