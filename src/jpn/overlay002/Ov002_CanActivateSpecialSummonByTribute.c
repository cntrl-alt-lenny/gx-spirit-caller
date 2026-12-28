#include "../game/ov002_effect_steps.h"

extern int Ov002_CanSpecialSummon(int player);
extern int Ov002_CountActiveCards(int id);

int Ov002_CanActivateSpecialSummonByTribute(Ov002Effect *effect) {
    if (effect->event == EVENT_USE_SPELL_TRAP_TABLE) {
        return 0;
    }
    if (Ov002_CountActiveCards(MASK_OF_RESTRICT) > 0) {
        return 0;
    }
    return Ov002_CanSpecialSummon(effect->player) != 0;
}
