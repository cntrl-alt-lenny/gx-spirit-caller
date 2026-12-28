#include "../game/ov002_effect_steps.h"
#include "../game/ov002_turn.h"

extern int Ov002_CanActivateWithListableOtherHandCard(Ov002Effect *effect, Ov002Effect *unusedContext);

/* Only in the first main phase, with another card in hand that the effect can use. */
int Ov002_CanActivateDoubleAttack(Ov002Effect *effect, Ov002Effect *previous) {
    if (effect->event == EVENT_USE_SPELL_TRAP_TABLE) {
        return 0;
    }
    if (TURN.phase != MAIN_PHASE_1) {
        return 0;
    }
    return Ov002_CanActivateWithListableOtherHandCard(effect, previous) ? 2 : 0;
}
