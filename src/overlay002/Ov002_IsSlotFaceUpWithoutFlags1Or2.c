#include "game/ov002_battle.h"
#include "game/ov002_slot_stats.h"

/* Like EFFECT_ACTIVE, but without its test of flag 6. */
int Ov002_IsSlotFaceUpWithoutFlags1Or2(int player, int slot) {
    u32 row = (player & 1) * sizeof(Ov002Player);
    int result = 0;

    if (ACTIVE(row, slot)) {
        u32 flags = FLAGS(PLAYER_OFFSET(player), slot);

        if (!SLOT_PENDING(flags)) {
            result = 1;
        }
    }
    return result;
}
