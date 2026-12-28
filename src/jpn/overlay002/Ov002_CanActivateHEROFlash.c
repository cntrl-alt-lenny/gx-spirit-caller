#include "../game/ov002_effect_steps.h"

extern int Ov002_CanRemoveFromGrave(int arg0, int arg1);
extern int Ov002_CountInGrave(int side, u32 id);
extern int Ov002_CanActivateSpecialSummonWithFreeZone(Ov002Effect *effect, Ov002Effect *unusedContext);

/* The four letter cards are the cost, taken from the graveyard. Event 35 skips that check. */
int Ov002_CanActivateHEROFlash(Ov002Effect *effect, Ov002Effect *context) {
    if (effect->event != EVENT_USE_SPELL_TRAP_TABLE) {
        if (Ov002_CanRemoveFromGrave(effect->player, effect->player) == 0) {
            return 0;
        }
        if (Ov002_CountInGrave(effect->player, H_HEATED_HEART) == 0) {
            return 0;
        }
        if (Ov002_CountInGrave(effect->player, E_EMERGENCY_CALL) == 0) {
            return 0;
        }
        if (Ov002_CountInGrave(effect->player, R_RIGHTEOUS_JUSTICE) == 0) {
            return 0;
        }
        if (Ov002_CountInGrave(effect->player, O_OVERSOUL) == 0) {
            return 0;
        }
    }
    if (DUEL.players[effect->player & 1].deckCount == 0) {
        return 0;
    }
    return Ov002_CanActivateSpecialSummonWithFreeZone(effect, context);
}
