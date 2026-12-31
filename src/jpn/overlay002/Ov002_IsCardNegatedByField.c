#include "../game/ov002_chain.h"
#include "game/ov002_decision_cards.h"
#include "../game/card_text.h"
#include "../game/ov002_recheck.h"

#include "../game/ov002_negation.h"

extern unsigned int Card_GetType(int id);
extern unsigned int Card_GetIcon(int id);
extern int Card_IsNegationException12D3Or147E(int card);

/* Whether an effect on the field negates this card of the player. */
int Ov002_IsCardNegatedByField(int player, int id)
{
    struct NegationFlags state;
    Ov002_CollectEffectNegationFlags(&state);
    if (Card_IsNegationException12D3Or147E(id)) {
        return 0;
    }
    if (Card_GetType(id) == CARD_TYPE_TRAP) {
        if (state.trapsNegated[player] == 2 && id != ROYAL_DECREE) {
            return 1;
        }
        if (state.trapsNegated[player] == 1) {
            return 1;
        }
        if (state.continuousTrapsNegated && Card_GetIcon(id) == 4) {
            return 1;
        }
    } else {
        if (state.spellsNegated[player]) {
            return 1;
        }
        if (state.continuousSpellsNegated && Card_GetIcon(id) == 4) {
            return 1;
        }
        if (state.equipsNegated && (Card_GetIcon(id) == 3 || Card_IsMonster(id))) {
            return 1;
        }
        if (state.fieldSpellsNegated && Card_GetIcon(id) == 2) {
            return 1;
        }
    }
    return 0;
}
