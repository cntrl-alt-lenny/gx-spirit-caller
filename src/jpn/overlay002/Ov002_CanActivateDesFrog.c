#include "../game/ov002_effect_steps.h"

extern int Ov002_CanActivateSpecialSummonWithFreeZone(Ov002Effect *effect, Ov002Effect *unusedContext);
extern int Ov002_CountInGrave(int side, u32 id);

/* Needs a free zone for the summon and a T.A.D.P.O.L.E. in the Graveyard. With an empty Deck the
 * card list must also offer something. */
int Ov002_CanActivateDesFrog(Ov002Effect *effect, Ov002Effect *context) {
    if (Ov002_CanActivateSpecialSummonWithFreeZone(effect, context) == 0) {
        return 0;
    }
    if (DUEL.players[effect->player & 1].deckCount == 0) {
        int filter = Ov002_GetCardListArgument(effect);

        if (Ov002_CountListableCards(effect->player, effect->id, filter) == 0) {
            return 0;
        }
    }
    if (Ov002_CountInGrave(effect->player, T_A_D_P_O_L_E) == 0) {
        return 0;
    }
    return 1;
}
