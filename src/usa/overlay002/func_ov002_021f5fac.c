#include "../game/ov002_effect_steps.h"

extern void Ov002_AddPlayerEffect( unsigned int player, unsigned int, unsigned int constant1,
        unsigned int field9);

int func_ov002_021f5fac(Ov002Effect *effect) {
    if (effect->event != EVENT_USE_SPELL_TRAP_TABLE) {
        Ov002_AddPlayerEffect(effect->player, effect->id, 1, effect->copy);
    }
    return 1;
}
