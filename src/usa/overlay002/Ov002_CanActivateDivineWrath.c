#include "../game/ov002_chain.h"

extern int IsValue12D3Or147E(int card);
extern int Card_IsMonster(int id);
extern int Card_IsEffectMonster(int id);
extern int Ov002_CanActivateWithDiscardCost(Ov002Effect *effect, Ov002Effect *unusedContext);

/* Answers an effect from a monster slot, or that of an Effect Monster anywhere but in the Deck, if
 * the discard can be paid. The cards 0x12d3 and 0x147e cannot be answered. */
int Ov002_CanActivateDivineWrath(Ov002Effect *effect, Ov002Effect *previous) {
    if (previous == 0) {
        return 0;
    }
    if (IsValue12D3Or147E(previous->id) != 0) {
        return 0;
    }
    if (previous->slot >= MONSTER_SLOTS) {
        if (Card_IsMonster(previous->id) == 0) {
            return 0;
        }
        if (Card_IsEffectMonster(previous->id) == 0) {
            return 0;
        }
    }
    if (previous->slot == DECK) {
        return 0;
    }
    return Ov002_CanActivateWithDiscardCost(effect, previous);
}
