#include "../game/ov002_effect_steps.h"

extern int Ov002_CountFaceUpCardsOf(int player, int id);

int Ov002_CanActivateDesCroaking(Ov002Effect *effect) {
    if (effect->event == EVENT_USE_SPELL_TRAP_TABLE) {
        return 1;
    }
    return Ov002_CountFaceUpCardsOf(effect->player, DES_FROG) == 3;
}
