#include "../game/ov002_effects.h"
#include "../game/ov002_turn.h"
#include "../game/ov002_field_counts.h"
#include "../game/ov002_slot_stats.h"

/* Count the player's active monsters of this card that have slot flag 18 set and are not leaving. */
int Ov002_CountActiveMonstersWithFlag18Of(int player, int cardId) {
    int slot;
    int count;
    char *row = ROW_BYTES(player);
    int bit;

    count = 0;
    bit = player << 4;
    for (slot = 0; slot < MONSTER_SLOTS; slot++, row += sizeof(Ov002Slot), bit++) {
        int id = Ov002_GetSlotCardId(player, slot);
        if (id == cardId) {
            if (EFFECT_ACTIVE(CURSOR_SLOT(row).active, CURSOR_SLOT(row).flags)) {
                if ((CURSOR_SLOT(row).flags >> 18) & 1) {
                    if ((TURN.leavingSlots & (1 << bit)) == 0) {
                        count++;
                    }
                }
            }
        }
    }
    return count;
}
