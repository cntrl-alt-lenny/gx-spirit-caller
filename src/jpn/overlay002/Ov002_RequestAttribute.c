#include "game/types.h"

extern void Ov002_StartPlayerRequest(int player, int kind, u16 first, u16 second);

void Ov002_RequestAttribute(int player, int effectId, int count, int allowedAttributes) {
    Ov002_StartPlayerRequest(player, 14, effectId, (u8)count | ((u8)allowedAttributes << 8));
}
