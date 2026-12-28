#include "../game/ov002_chain.h"

extern int Ov002_TryChangePosition(Ov002Effect *effect, int player, int slot, int toggleFace,
        int minFlipKind);

/* The card changes its own battle position, if it is still in its slot and face up. */
int Ov002_ResolveLittleWinguard(Ov002Effect *effect) {
    int player = effect->player;
    int slot = effect->slot;

    if (effect->copy != COPY(DUEL.players[player & 1].slots[slot].card)) {
        return 0;
    }
    if (DUEL.players[player & 1].slots[slot].faceUp == 0) {
        return 0;
    }
    Ov002_TryChangePosition(effect, player, slot, 0, 1);
    return 0;
}
