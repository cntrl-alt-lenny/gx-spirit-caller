#include "../game/ov002_duel.h"
#include "../game/ov002_effect.h"
#include "../game/ov002_field_counts.h"

int Ov002_CanActivateMonsterGate(Ov002Effect *self) {
    if (self->event != EVENT_USE_SPELL_TRAP_TABLE) {
        if (Ov002_CountTributableMonstersExcept(self->player, ~0) == 0) {
            return 0;
        }
    }
    if ((int)gOv002_Duel.players[self->player & 1].deckCount == 0) {
        return 0;
    }
    return 1;
}
