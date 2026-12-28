#include "../game/ov002_chain.h"

extern int Ov002_FindLastInGraveById(int player, int cardId);
extern int Ov002_CanRemoveFromGrave(int player, int gravePlayer);
extern int Ov002_CanActivateSpecialSummonWithFreeZone(Ov002Effect *effect, Ov002Effect *unusedContext);

/* Needs a removable copy of this card in the own grave, and a card in the deck. */
int Ov002_CanActivateSummonWithGraveCopyAndDeck(Ov002Effect *effect, Ov002Effect *unusedContext) {
    int player;

    if (Ov002_FindLastInGraveById(effect->player, effect->id) < 0) {
        return 0;
    }
    player = effect->player;
    if (Ov002_CanRemoveFromGrave(player, player) == 0) {
        return 0;
    }
    if (DUEL.players[effect->player & 1].deckCount == 0) {
        return 0;
    }
    return Ov002_CanActivateSpecialSummonWithFreeZone(effect, unusedContext) != 0;
}
