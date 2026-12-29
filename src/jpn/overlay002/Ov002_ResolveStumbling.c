#include "../game/ov002_battle.h"
#include "../game/ov002_chain.h"
#include "../game/ov002_summon.h"

/* Turns the card named by the event to Defence Position, if it is face up in Attack Position. */
int Ov002_ResolveStumbling(Ov002Effect *effect) {
    int player = effect->eventPlayer;
    int slot = effect->eventSlot;
    Ov002CardWord *card = &DUEL.players[player & 1].slots[slot].card;

    if (card->index * 2 + card->player == effect->eventCopy &&
            DUEL.players[player & 1].slots[slot].faceUp != 0 &&
            DUEL.players[player & 1].slots[slot].battlePosition == 0) {
        Ov002_TryChangePosition(effect, player, slot, 0, 0);
    }
    return 0;
}
