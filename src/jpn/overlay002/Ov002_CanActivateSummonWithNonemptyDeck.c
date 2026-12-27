#include "../game/ov002_effect_steps.h"

extern char data_ov002_022cf09c[];
extern int Ov002_CanActivateSpecialSummonWithFreeZone(Ov002Effect *effect, int);

int Ov002_CanActivateSummonWithNonemptyDeck(Ov002Effect *effect, int context) {
    unsigned int deckCount = *(unsigned int *)(data_ov002_022cf09c + (effect->player & 1) *
            (int)sizeof(Ov002Player));

    if (deckCount == 0) {
        return 0;
    }
    return Ov002_CanActivateSpecialSummonWithFreeZone(effect, context);
}
