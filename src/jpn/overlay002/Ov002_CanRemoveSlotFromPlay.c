#include "../game/ov002_field.h"
#include "game/card_ids.h"
#include "../game/ov002_battle.h"
#include "../game/ov002_leave_field.h"
#include "../game/ov002_slot_stats.h"

/* No only for a face-up Miracle Jurassic Egg in a monster zone, unless bit 6 of its flags is
 * set. */
int Ov002_CanRemoveSlotFromPlay(int player, int slot, int unusedCardId) {
    u16 faceUp = gOv002_Duel.players[player & 1].slots[slot].faceUp;
    if (faceUp != 0 && Ov002_GetSlotCardId(player, slot) == MIRACLE_JURASSIC_EGG &&
            !((gOv002_Duel.players[player & 1].slots[slot].flags >> 6) & 1) &&
            slot <= LAST_MONSTER_SLOT) {
        return 0;
    }
    return 1;
}
