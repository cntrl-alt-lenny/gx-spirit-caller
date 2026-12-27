#include "../game/ov002_battle.h"

extern void Ov002_ComputeCardStats(int player, int slot, int *ctx);

void Ov002_ComputeFaceUpCardStats(int player, int slot, int *stats) {
    if (ACTIVE(PLAYER_OFFSET(player), slot) == 0) {
        ACTIVE(PLAYER_OFFSET(player), slot) = 1;
        Ov002_ComputeCardStats(player, slot, stats);
        ACTIVE(PLAYER_OFFSET(player), slot) = 0;
    } else {
        Ov002_ComputeCardStats(player, slot, stats);
    }
}
