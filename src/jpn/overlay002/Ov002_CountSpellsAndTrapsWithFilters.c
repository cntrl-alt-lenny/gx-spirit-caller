#include "../game/ov002_effects.h"
#include "../game/ov002_field_counts.h"
#include "../game/ov002_slot_stats.h"

/* Counts Spell and Trap cards, trap monsters included. With both filters 0 every card counts. */
int Ov002_CountSpellsAndTrapsWithFilters(int player, int countFaceUp, int countFaceDown,
        int includeFieldZone) {
    int limit;
    int i;
    int count;
    Ov002CardWord *card;
    char *row;
    count = 0;
    limit = includeFieldZone ? FIELD_SLOT + 1 : FIELD_SLOT;
    i = 0;
    if (i < limit) {
        row = ROW_BYTES(player);
        card = &CURSOR_SLOT(row).card;
        do {
            int accept;
            if (card->id != 0) {
                if (i >= FIRST_BACK_ROW || Ov002_IsTrapMonster(player, i) != 0) {
                    accept = 0;
                    if (countFaceUp == 0 && countFaceDown == 0) {
                        accept = 1;
                    }
                    if (countFaceUp != 0 && CURSOR_SLOT(row).faceUp != 0) {
                        accept = 1;
                    }
                    if (countFaceDown != 0 && CURSOR_SLOT(row).faceUp == 0) {
                        accept = 1;
                    }
                    if (accept != 0) {
                        count++;
                    }
                }
            }
            i++;
            card = (Ov002CardWord *)((char *)card + sizeof(Ov002Slot));
            row += sizeof(Ov002Slot);
        } while (i < limit);
    }
    return count;
}
