#include "game/types.h"

enum { HAND_LIMIT = 0x80 };

extern void Ov002_StartPlayerRequest(int player, int kind, u16 first, u16 second);

void Ov002_RequestHandLimitDiscard(int player, u32 excess) {
    if (excess == 0) {
        return;
    }
    Ov002_StartPlayerRequest(player, 1, (u16)excess, HAND_LIMIT);
}
