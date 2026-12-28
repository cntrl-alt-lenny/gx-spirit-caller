#include "../game/ov002_chain.h"

extern int Ov002_ResolveSummonNamedListChoice(Ov002Effect *effect, Ov002Effect *previous);
extern int Ov002_ResolveDrawCards(Ov002Effect *effect, Ov002Effect *unusedPrevious);

int Ov002_ResolveSummonFromListOrDraw(Ov002Effect *effect, Ov002Effect *previous) {
    if (effect->event == 2) {
        return Ov002_ResolveSummonNamedListChoice(effect, previous);
    }
    return Ov002_ResolveDrawCards(effect, previous);
}
