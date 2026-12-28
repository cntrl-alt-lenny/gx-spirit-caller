#include "../game/ov002_field.h"

extern void Ov002_CopyCardWord(Ov002CardWord *dst, const Ov002CardWord *src);

/* Takes one card out of the removed cards and closes the gap, also in removedValues.
 * Returns 0 if there is no card at that index. */
int Ov002_DeleteRemovedCardAt(u32 player, u32 index) {
    if (index < DUEL.players[player & 1].removedCount) {
        DUEL.players[player & 1].removedCount--;
        for (; index < DUEL.players[player & 1].removedCount; index++) {
            Ov002_CopyCardWord(&DUEL.players[player & 1].removed[index],
                    &DUEL.players[player & 1].removed[index + 1]);
            DUEL.players[player & 1].removedValues[index] =
                    DUEL.players[player & 1].removedValues[index + 1];
        }
        return 1;
    }
    return 0;
}
