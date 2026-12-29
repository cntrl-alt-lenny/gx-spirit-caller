#include "../game/ov002_chain.h"
#include "../game/ov002_slot_effects.h"
#include "../game/ov002_start_effect.h"

enum { STRIKE_NINJA_USED = 0x16b8 };    /* effect key, next to the id of the card itself */

/* The first call notes that this copy was used: Ov002_CanActivateStrikeNinja looks for it.
 * Returns 1 when the cards are chosen, else 0. */
int Ov002_StartStrikeNinja(Ov002Effect *effect, Ov002Effect *previous) {
    if (EFFECTS.startState == 0) {
        Ov002_QueueAddPlayerEffect(effect->player, STRIKE_NINJA_USED, 1, effect->copy);
        Ov002_StartMarkOncePerTurn(effect, previous);
    }
    return Ov002_StartRemoveChosenGraveCards(effect, previous);
}
