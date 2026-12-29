#include "../game/ov002_field.h"
#include "../game/ov002_field_counts.h"
#include "../game/ov002_slot_stats.h"

/* Leaves out monsters whose slot flags 1 or 2 are set. */
int Ov002_CountFaceUpMonstersWhere(int player, int (*test)(int cardId)) {
    int slot;
    int count = 0;

    for (slot = 0; slot < MONSTER_SLOTS; slot++) {
        u32 flags;

        if (SLOT(player, slot).faceUp == 0) {
            continue;
        }
        flags = SLOT(player, slot).flags;
        if (((flags >> 1) | (flags >> 2)) & 1) {
            continue;
        }
        if (test(Ov002_GetSlotCardId(player, slot)) != 0) {
            count++;
        }
    }
    return count;
}
