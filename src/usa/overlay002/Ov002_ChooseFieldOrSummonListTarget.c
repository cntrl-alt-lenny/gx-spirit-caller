#include "../game/ov002_chain.h"

extern unsigned int Card_GetType(int id);
extern int Ov002_ChooseFieldTarget(Ov002Effect *effect, Ov002Effect *previous);
extern int Ov002_CanActivateSpecialSummonFromList(Ov002Effect *effect, Ov002Effect *unusedContext);
extern int Ov002_ChooseListTarget(Ov002Effect *effect, Ov002Effect *unusedPrevious);

int Ov002_ChooseFieldOrSummonListTarget(Ov002Effect *a, Ov002Effect *b) {
    if (Card_GetType(a->value) == CARD_TYPE_SPELL) {
        return 1;
    }
    if (Card_GetType(a->value) == CARD_TYPE_TRAP) {
        return Ov002_ChooseFieldTarget(a, b);
    }
    if (Ov002_CanActivateSpecialSummonFromList(a, b) == 0) {
        return 1;
    }
    return Ov002_ChooseListTarget(a, b);
}
