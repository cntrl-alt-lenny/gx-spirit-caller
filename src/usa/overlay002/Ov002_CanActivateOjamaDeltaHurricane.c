#include "../game/ov002_effect_steps.h"

extern int Ov002_CountFaceUpCardsOf(int player, int id);

int Ov002_CanActivateOjamaDeltaHurricane(Ov002Effect *effect) {
    if (effect->event != EVENT_USE_SPELL_TRAP_TABLE) {
        if (Ov002_CountFaceUpCardsOf(effect->player, 0x1681) == 0) {
            return 0;
        }
        if (Ov002_CountFaceUpCardsOf(effect->player, 0x16b3) == 0) {
            return 0;
        }
        if (Ov002_CountFaceUpCardsOf(effect->player, 0x16b4) == 0) {
            return 0;
        }
    }
    return 1;
}
