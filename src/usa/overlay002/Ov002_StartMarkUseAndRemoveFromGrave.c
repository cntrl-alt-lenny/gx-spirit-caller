#include "../game/ov002_chain.h"
#include "../game/ov002_start_effect.h"

/* The first call also marks the effect as used this turn. */
int Ov002_StartMarkUseAndRemoveFromGrave(Ov002Effect *effect, Ov002Effect *previous) {
    if (EFFECTS.startState == 0) {
        Ov002_StartMarkOncePerTurn(effect, previous);
    }
    return Ov002_StartRemoveChosenGraveCards(effect, previous);
}
