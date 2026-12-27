#include "../game/ov002_effect_steps.h"

extern int Ov002_CountFaceUpCardsOf(int player, int id);

int Ov002_CanActivateWithDarkMagician(Ov002Effect *effect) {
    if (effect->event == EVENT_USE_SPELL_TRAP_TABLE) {
        goto ret1;
    }
    if (Ov002_CountFaceUpCardsOf(effect->player, DARK_MAGICIAN) == 0) {
        return 0;
    }
ret1:
    return 1;
}
