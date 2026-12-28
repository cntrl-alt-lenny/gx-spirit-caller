#include "../game/ov002_chain.h"

enum { STRIKE_NINJA_USED = 0x16b8 };    /* effect key, next to the id of the card itself */

extern void Ov002_AddPlayerEffect(int player, int effectKey, int kindAndParameter, int value);
extern int Ov002_StartMarkOncePerTurn(Ov002Effect *effect, Ov002Effect *previous);
extern int Ov002_StartRemoveChosenGraveCards(Ov002Effect *effect, Ov002Effect *previous);

/* The first call notes that this copy was used: Ov002_CanActivateStrikeNinja looks for it.
 * Returns 1 when the cards are chosen, else 0. */
int Ov002_StartStrikeNinja(Ov002Effect *effect, Ov002Effect *previous) {
    if (EFFECTS.startState == 0) {
        Ov002_AddPlayerEffect(effect->player, STRIKE_NINJA_USED, 1, effect->copy);
        Ov002_StartMarkOncePerTurn(effect, previous);
    }
    return Ov002_StartRemoveChosenGraveCards(effect, previous);
}
