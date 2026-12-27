#include "game/types.h"

extern void Ov002_StartPlayerRequest(int player, int kind, u16 first, u16 second);

/* Zero asks for a random index. A nonzero count removes that many cards if available. */
void Ov002_RequestRandomHandChoice(int player, int removeCount) {
    Ov002_StartPlayerRequest(player, 5, 0, (u16)removeCount);
}
