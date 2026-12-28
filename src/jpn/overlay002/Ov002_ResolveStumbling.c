#include "../game/ov002_battle.h"
#include "../game/ov002_chain.h"

extern int Ov002_TryChangePosition(Ov002Effect *effect, int player, int slot,
        int toggleFace, int minFlipKind);

/* Turns the card named by the event to Defence Position, if it is face up in Attack Position. */
int Ov002_ResolveStumbling(Ov002Effect *effect) {
    FlipEvent *event = (FlipEvent *)&effect->value;
    int player = event->bits.player;
    int slot = event->bits.slot;
    Ov002CardWord *card = &DUEL.players[player & 1].slots[slot].card;

    if (card->index * 2 + card->player == event->bits.copy &&
            DUEL.players[player & 1].slots[slot].faceUp != 0 &&
            DUEL.players[player & 1].slots[slot].battlePosition == 0) {
        Ov002_TryChangePosition(effect, player, slot, 0, 0);
    }
    return 0;
}
