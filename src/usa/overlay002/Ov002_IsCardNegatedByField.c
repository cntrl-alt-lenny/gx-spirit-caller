#include "../game/ov002_chain.h"
#include "game/ov002_decision_cards.h"

/* As in Ov002_CollectEffectNegationFlags; the arrays are by the player whose cards are negated. */
struct State {
    int trapsNegated[2];            /* 1: all Traps; 2: all but Royal Decree */
    int spellsNegated[2];
    int monsterEffectsNegated[2];
    int flipEffectsNegated;
    int continuousTrapsNegated;
    int continuousSpellsNegated;
    int fieldSpellsNegated;
    int equipsNegated;
    int defenceMonstersNegated;
};
extern unsigned int Card_GetType(int id);
extern unsigned int Card_GetIcon(int id);
extern int Card_IsMonster(int id);
extern int IsValue12D3Or147E(int card);
extern void Ov002_CollectEffectNegationFlags(struct State *state);

/* Whether an effect on the field negates this card of the player. */
int Ov002_IsCardNegatedByField(int player, int id)
{
    struct State state;
    Ov002_CollectEffectNegationFlags(&state);
    if (IsValue12D3Or147E(id)) return 0;
    if (Card_GetType(id) == CARD_TYPE_TRAP) {
        if (state.trapsNegated[player] == 2 && id != ROYAL_DECREE) return 1;
        if (state.trapsNegated[player] == 1) return 1;
        if (state.continuousTrapsNegated && Card_GetIcon(id) == 4) return 1;
    } else {
        if (state.spellsNegated[player]) return 1;
        if (state.continuousSpellsNegated && Card_GetIcon(id) == 4) return 1;
        if (state.equipsNegated && (Card_GetIcon(id) == 3 || Card_IsMonster(id))) return 1;
        if (state.fieldSpellsNegated && Card_GetIcon(id) == 2) return 1;
    }
    return 0;
}
