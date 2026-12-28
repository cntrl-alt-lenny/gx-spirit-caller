#include "../game/ov002_chain.h"

int Ov002_StartRequireSameFaceUpCard(Ov002Effect *effect) {
    int player = effect->player & 1;
    int slot = effect->slot;
    Ov002CardWord *card = &gOv002_Duel.players[player].slots[slot].card;

    if (effect->copy != COPY_AT(card)) {
        return -1;
    }
    if (gOv002_Duel.players[player].slots[slot].faceUp != 0) {
        return 1;
    }
    return -1;
}
