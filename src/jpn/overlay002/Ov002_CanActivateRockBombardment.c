#include "../game/ov002_effect.h"
#include "../game/ov002_duel.h"
#include "../game/ov002_leave_field.h"

int Ov002_CanActivateRockBombardment(Ov002Effect *self) {
    if (Ov002_GoesToGraveByOwnerAndKind(self->player, 1) != 0) {
        return gOv002_Duel.players[(self->player ^ self->swapPlayer) & 1].deckCount != 0;
    }
    return 0;
}
