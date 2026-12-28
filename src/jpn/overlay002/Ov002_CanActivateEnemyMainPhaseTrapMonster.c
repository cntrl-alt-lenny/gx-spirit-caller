#include "../game/ov002_effect_steps.h"
#include "../game/ov002_turn.h"

extern int Ov002_CanActivateSummonTrapMonster(Ov002Effect *effect, Ov002Effect *unusedContext);
extern int Ov002_IsTrapMonster(int player, int slot);

/* Category 0: only in the opponent's Main Phase, if the trap monster can be summoned. Other
 * categories: the source slot must hold a trap monster. */
int Ov002_CanActivateEnemyMainPhaseTrapMonster(Ov002Effect *effect, Ov002Effect *context) {
    if (effect->category == 0) {
        if (TURN.turnPlayer != 1 - effect->player) return 0;
        if (TURN.phase != MAIN_PHASE_1 && TURN.phase != MAIN_PHASE_2) return 0;
        return Ov002_CanActivateSummonTrapMonster(effect, context);
    }
    return Ov002_IsTrapMonster(effect->player, effect->slot) != 0;
}
