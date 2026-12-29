#include "game/types.h"
#include "../game/ov002_request.h"

/* Zero asks for a random index. A nonzero count removes that many cards if available. */
void Ov002_RequestRandomHandIndexOrRemoval(int player, int removeCount) {
    Ov002_StartPlayerRequest(player, 5, 0, (u16)removeCount);
}
