#include "../game/ov002_slot_stats.h"

/* Compare card names so different IDs with the same name can match. */

extern int Card_HasSameName(int first, int second);

int Ov002_SlotMatchesCardName(int player, int slot, int cardId) {
    return Card_HasSameName(Ov002_GetSlotCardId(player, slot), cardId);
}
