#include "../game/ov002_effect_steps.h"

int Ov002_CanActivateExceptSpellTrapTableEvent(Ov002Effect *effect) {
    return effect->event != EVENT_USE_SPELL_TRAP_TABLE;
}
