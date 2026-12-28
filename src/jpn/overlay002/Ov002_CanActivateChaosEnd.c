#include "../game/ov002_effect_steps.h"

int Ov002_CanActivateChaosEnd(Ov002Effect *effect) {
    if (effect->event == EVENT_USE_SPELL_TRAP_TABLE) {
        return 1;
    }
    return DUEL.players[effect->player & 1].removedCount >= 7;
}
