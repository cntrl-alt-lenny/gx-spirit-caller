#include "game/card_ids.h"
#include "../game/ov002_effect.h"
#include "../game/ov002_field_counts.h"

typedef unsigned short u16;

int Ov002_CanActivateWithTwoDarkScorpions(Ov002Effect *self) {
    if (self->event != EVENT_USE_SPELL_TRAP_TABLE) {
        if (Ov002_CountFaceUpCardsOf(self->player, DON_ZALOOG) == 0) {
            return 0;
        }
        if (Ov002_CountFaceUpCardsOf(self->player, DARK_SCORPION_MEANAE_THE_THORN) == 0) {
            return 0;
        }
    }
    return 1;
}
