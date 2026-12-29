#include "game/types.h"
#include "../game/ov002_request.h"

void Ov002_RequestCardPromptWithValue(int player, int effectId, int value) {
    Ov002_StartPlayerRequest(player, 18, (u16)effectId, (u16)value);
}
