#include "../game/ov002_effect_steps.h"
#include "../game/ov002_turn.h"

/* x not 0: face-up monsters only; y not 0: attack position only */
extern int Ov002_CountMonstersWithFilters(int side, int x, int y);

/* In Main Phase 1 (any time through the Spell/Trap table), if the other player has a face-up
 * monster. */
int Ov002_CanActivateMakiu(Ov002Effect *effect) {
    if (effect->event != EVENT_USE_SPELL_TRAP_TABLE && TURN.phase != MAIN_PHASE_1) {
        return 0;
    }
    return Ov002_CountMonstersWithFilters(1 - effect->player, 1, 0) > 0;
}
