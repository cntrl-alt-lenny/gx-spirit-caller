#include "../game/ov002_battle.h"
#include "../game/ov002_effects.h"

extern int Ov002_GetSlotCardId(int player, int slot);
extern int Ov002_SlotMatchesCardId(int a, int b, int c);

/* Counts other face-up monsters of the same name on both sides, leaving out those with flag bit 1
 * or 2. A face-down or empty source gives 0. */
int Ov002_CountOtherFaceUpMonstersWithSameId(int player, int slot) {
    int i;
    int j;
    int count;
    int id;

    id = Ov002_GetSlotCardId(player, slot);
    if (ACTIVE(PLAYER_OFFSET(player), slot) == 0) {
        return 0;
    }
    if (id == 0) {
        return 0;
    }
    count = 0;
    for (i = 0; i < 2; i++) {
        char *row = ROW_BYTES(i);

        for (j = 0; j < MONSTER_SLOTS; j++, row += sizeof(Ov002Slot)) {
            u32 flags;

            if (i == player && j == slot) {
                continue;
            }
            if (CURSOR_SLOT(row).faceUp == 0) {
                continue;
            }
            flags = CURSOR_SLOT(row).flags;
            if ((((flags >> 1) | (flags >> 2)) & 1) != 0) {
                continue;
            }
            if (Ov002_SlotMatchesCardId(i, j, id) != 0) {
                count++;
            }
        }
    }
    return count;
}
