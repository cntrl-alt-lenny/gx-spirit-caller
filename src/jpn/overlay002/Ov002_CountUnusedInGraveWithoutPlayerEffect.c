#include "../game/ov002_field.h"

extern int Ov002_SlotHasEffectValue(int side, int slot, int effectId, int value);

/* Graveyard copies of the card that are not marked used and have no player effect keyed to
 * them. */
int Ov002_CountUnusedInGraveWithoutPlayerEffect(int player, int cardId) {
    u32 i;
    int count = 0;

    i = 0;

    if (i < DUEL.players[player & 1].graveCount) {
        do {
            if (cardId == DUEL.players[player & 1].grave[i].id &&
                    DUEL.players[player & 1].grave[i].used == 0) {
                if (Ov002_SlotHasEffectValue(player, PLAYER_EFFECTS, cardId,
                        COPY(DUEL.players[player & 1].grave[i])) == 0) {
                    count++;
                }
            }
            i++;
        } while (i < DUEL.players[player & 1].graveCount);
    }
    return count;
}
