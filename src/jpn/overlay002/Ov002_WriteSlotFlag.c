#include "../game/ov002_battle.h"

void Ov002_WriteSlotFlag(int player, int slot, int bit, int enabled) {
    if (enabled != 0) {
        FLAGS(PLAYER_OFFSET(player), slot) |= 1 << bit;
    } else {
        FLAGS(PLAYER_OFFSET(player), slot) &= ~(1 << bit);
    }
}
