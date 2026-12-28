/* Require a face-up 0x1a77 before calling Ov002_ResolveSummonNamedListChoice. */
#include "../game/ov002_effect.h"

extern int Ov002_CountFaceUpCards(int cardId);
extern int Ov002_ResolveSummonNamedListChoice(Ov002Effect *effect, Ov002Effect *previous);

int Ov002_ResolveChrysalisDolphin(Ov002Effect *effect, Ov002Effect *previous) {
    if (Ov002_CountFaceUpCards(0x1A77) == 0)
        return 0;
    return Ov002_ResolveSummonNamedListChoice(effect, previous);
}
