#include "../game/ov002_effect_steps.h"

extern int Ov002_HasDiscardCostCards(int player, int count, int excludedCopy, int monstersOnly,
        int spellsOnly);
extern int Ov002_CanActivateOncePerTurn(Ov002Effect *effect, Ov002Effect *unusedContext);
extern int Ov002_CanActivateSpecialSummonFromList(Ov002Effect *effect, Ov002Effect *unusedContext);

/* Needs a Spell to discard, no earlier use this turn and a card to summon. */
int Ov002_CanActivateListSummonWithSpellDiscard(Ov002Effect *effect, Ov002Effect *context) {
    if (Ov002_HasDiscardCostCards(effect->player, 1, effect->copy, 0, 1) == 0) {
        return 0;
    }
    if (Ov002_CanActivateOncePerTurn(effect, context) == 0) {
        return 0;
    }
    return Ov002_CanActivateSpecialSummonFromList(effect, context);
}
