#include "game/types.h"
#include "../game/ov002_request.h"

void Ov002_RequestAttribute(int player, int effectId, int count, int allowedAttributes) {
    Ov002_StartPlayerRequest(player, 14, effectId, (u8)count | ((u8)allowedAttributes << 8));
}
