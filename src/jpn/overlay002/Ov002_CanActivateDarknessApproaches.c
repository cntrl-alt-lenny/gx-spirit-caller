#include "../game/ov002_effect_steps.h"

extern int Ov002_CountActiveCards(int id);
extern int Ov002_HasDiscardCostCards(int player, int count, int excludedCopy, int monstersOnly,
        int spellsOnly);

int Ov002_CanActivateDarknessApproaches(Ov002Effect *effect) {
    if (Ov002_CountActiveCards(LIGHT_OF_INTERVENTION) != 0) {
        return 0;
    }
    if (effect->event != EVENT_USE_SPELL_TRAP_TABLE) {
        if (Ov002_HasDiscardCostCards(effect->player, 2, effect->copy, 0, 0) == 0) {
            return 0;
        }
    }
    return 1;
}
