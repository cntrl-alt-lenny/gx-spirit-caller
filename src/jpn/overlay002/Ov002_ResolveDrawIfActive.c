#include "../game/ov002_chain.h"

extern int Ov002_ResolveDrawCards(Ov002Effect *effect, Ov002Effect *unusedPrevious);

int Ov002_ResolveDrawIfActive(Ov002Effect *effect, Ov002Effect *previous) {
    Ov002CardWord *card = &DUEL.players[effect->player & 1].slots[effect->slot].card;

    if (effect->copy != card->index * 2 + card->player) {
        return 0;
    }
    if (DUEL.players[effect->player & 1].slots[effect->slot].active == 0) {
        return 0;
    }
    return Ov002_ResolveDrawCards(effect, previous);
}
