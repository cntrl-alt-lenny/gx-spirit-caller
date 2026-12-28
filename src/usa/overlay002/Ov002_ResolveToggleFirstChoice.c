#include "../game/ov002_chain.h"

/* Unless this effect is negated, turns the first choice of the previous effect from 0 to 1, and any
 * other value to 0. */
int Ov002_ResolveToggleFirstChoice(Ov002Effect *effect, Ov002Effect *previous) {
    if (effect->effectNegated) {
        return 0;
    }
    previous->targets[0] = previous->targets[0] == 0;
    return 0;
}
