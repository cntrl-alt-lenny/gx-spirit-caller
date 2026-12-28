#include "../game/ov002_ai.h"

extern int Card_GetFlipKind(int id);

/* The player has a face-up monster with either flip kind. */
int Ov002_AiRepliesWithAssaultOnGHQ(Ov002Effect *effect) {
    int slot;

    for (slot = 0; slot < MONSTER_SLOTS; slot++) {
        int id = DUEL.players[effect->player & 1].slots[slot].card.id;

        if (DUEL.players[effect->player & 1].slots[slot].faceUp != 0) {
            if (Card_GetFlipKind(id) != 0) {
                return 1;
            }
        }
    }
    return 0;
}
