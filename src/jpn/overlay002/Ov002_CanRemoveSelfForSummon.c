#include "../game/ov002_effect_steps.h"

extern int Ov002_CanRemoveFromGrave(int player, int gravePlayer);
extern int Ov002_FindInGrave(int player, int copy);
extern int Ov002_CanSpecialSummon(int player);

/* An empty Deck requires a separate list check. */
int Ov002_CanRemoveSelfForSummon(Ov002Effect *effect) {
    if (Ov002_CanRemoveFromGrave(effect->player, effect->player) == 0) {
        return 0;
    }
    if (Ov002_FindInGrave(effect->player, effect->copy) < 0) {
        return 0;
    }
    if (Ov002_CanSpecialSummon(effect->player) == 0) {
        return 0;
    }
    if (DUEL.players[effect->player & 1].deckCount == 0) {
        int filter = Ov002_GetCardListArgument(effect);

        if (Ov002_CountListableCards(effect->player, effect->id, filter) == 0) {
            return 0;
        }
    }
    return 1;
}
