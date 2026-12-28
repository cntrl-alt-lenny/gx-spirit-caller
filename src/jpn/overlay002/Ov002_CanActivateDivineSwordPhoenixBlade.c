#include "../game/ov002_effect_steps.h"

extern int Ov002_FindLastInGraveById(int player, int cardId);
extern int Ov002_CanRemoveFromGrave(int arg0, int arg1);

/* In the player's own Main Phase, not as a reply: a card with this name is in the player's Grave,
 * cards may be removed from there, and two or more can be listed for it. */
int Ov002_CanActivateDivineSwordPhoenixBlade(Ov002Effect *effect, Ov002Effect *previous) {
    if (previous != 0) {
        return 0;
    }
    if (DUEL.turnPlayer != effect->player) {
        return 0;
    }
    if (DUEL.phase != MAIN_PHASE_1 && DUEL.phase != MAIN_PHASE_2) {
        return 0;
    }
    if (Ov002_FindLastInGraveById(effect->player, effect->id) < 0) {
        return 0;
    }
    if (Ov002_CanRemoveFromGrave(effect->player, effect->player) == 0) {
        return 0;
    }
    return Ov002_CountListableCards(effect->player, effect->id, 0) >= 2;
}
