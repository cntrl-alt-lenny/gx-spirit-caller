#include "../game/ov002_effect_steps.h"

extern char gOv002_Duel_DeckCount[];
extern int Ov002_CanActivateSpecialSummonWithFreeZone(Ov002Effect *effect, Ov002Effect *unusedContext);

int Ov002_CanActivateSummonWithNonemptyDeck(Ov002Effect *effect, Ov002Effect *context) {
    unsigned int deckCount = *(unsigned int *)(gOv002_Duel_DeckCount + (effect->player & 1) *
            (int)sizeof(Ov002Player));

    if (deckCount == 0) {
        return 0;
    }
    return Ov002_CanActivateSpecialSummonWithFreeZone(effect, context);
}
