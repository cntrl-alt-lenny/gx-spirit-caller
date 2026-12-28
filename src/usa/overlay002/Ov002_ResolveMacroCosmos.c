#include "../game/ov002_chain.h"
#include "../game/ov002_turn.h"

extern int Ov002_ResolveSummonNamedListChoice(Ov002Effect *effect, Ov002Effect *previous);

/* Nothing while a battle is worked out, or when targets[2] is 0: the summon was declined or could
 * not be offered. */
int Ov002_ResolveMacroCosmos(Ov002Effect *effect, Ov002Effect *previous) {
    if (TURN.flags & 1) {
        return 0;
    }
    if (effect->targets[2] == 0) {
        return 0;
    }
    return Ov002_ResolveSummonNamedListChoice(effect, previous);
}
