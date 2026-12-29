#include "game/card_ids.h"
#include "../game/ov002_effect_steps.h"
#include "../game/ov002_field_counts.h"

int Ov002_CanActivateOjamaDeltaHurricane(Ov002Effect *effect) {
    if (effect->event != EVENT_USE_SPELL_TRAP_TABLE) {
        if (Ov002_CountFaceUpCardsOf(effect->player, OJAMA_GREEN) == 0) {
            return 0;
        }
        if (Ov002_CountFaceUpCardsOf(effect->player, OJAMA_YELLOW) == 0) {
            return 0;
        }
        if (Ov002_CountFaceUpCardsOf(effect->player, OJAMA_BLACK) == 0) {
            return 0;
        }
    }
    return 1;
}
