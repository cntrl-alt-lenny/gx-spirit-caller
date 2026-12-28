#include "../game/ov002_effect_steps.h"
#include "../game/ov002_turn.h"

extern int Ov002_CanActivateSummonTrapMonster(Ov002Effect *effect, Ov002Effect *unusedContext);

/* Only in a main phase, of either player. */
int Ov002_CanActivateEmbodimentOfApophis(Ov002Effect *effect, Ov002Effect *previous) {
    if (TURN.phase != MAIN_PHASE_1 && TURN.phase != MAIN_PHASE_2) {
        return 0;
    }
    return Ov002_CanActivateSummonTrapMonster(effect, previous);
}
