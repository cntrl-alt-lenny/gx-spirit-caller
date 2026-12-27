#include "../game/ov002_effect_steps.h"

extern int Ov002_ResolveSummonNamedListChoice(Ov002Effect *effect, int previous);
/* This caller forwards its second argument. The callee reads only the first. */
extern int func_ov002_02223c58(Ov002Effect *effect, int);

int func_ov002_0222ece8(Ov002Effect *effect, int previous) {
    if (effect->event == 5) {
        return Ov002_ResolveSummonNamedListChoice(effect, previous);
    }
    return func_ov002_02223c58(effect, previous);
}
