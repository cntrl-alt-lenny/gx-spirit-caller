#include "../game/ov002_slot_flags.h"
#include "../game/ov002_battle.h"
#include "../game/ov002_slot_stats.h"
#include "../game/ov002_duel.h"

/* Bit 10 of the slot's flags. */
int Ov002_IsTrapMonster(int player, int slot) {
    unsigned int flags =
            gOv002_Duel.players[player & 1].slots[slot].flags;

    return (flags >> 10) & 1;
}
