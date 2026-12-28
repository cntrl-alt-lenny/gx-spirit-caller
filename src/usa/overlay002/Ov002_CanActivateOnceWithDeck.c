#include "../game/ov002_effect_steps.h"

extern char gOv002_Duel_DeckCount[];
extern int Ov002_CanActivateOncePerTurn(Ov002Effect *effect, Ov002Effect *unusedContext);

int Ov002_CanActivateOnceWithDeck(Ov002Effect *effect, Ov002Effect *context) {
    unsigned int v = *(unsigned int *)(gOv002_Duel_DeckCount + (effect->player & 1) *
            (int)sizeof(Ov002Player));

    if (v == 0) {
        return 0;
    }
    return Ov002_CanActivateOncePerTurn(effect, context);
}
