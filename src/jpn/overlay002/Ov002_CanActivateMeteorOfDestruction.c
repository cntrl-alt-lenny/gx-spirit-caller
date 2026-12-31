#include "../game/ov002_duel.h"
#include "../game/ov002_effect.h"

int Ov002_CanActivateMeteorOfDestruction(Ov002Effect *self) {
    if (self->event == EVENT_USE_SPELL_TRAP_TABLE) {
        return 1;
    }
    return gOv002_Duel.players[(1 - self->player) & 1].lifePoints > 3000;
}
