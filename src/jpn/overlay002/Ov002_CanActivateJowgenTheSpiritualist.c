#include "../game/ov002_duel.h"
#include "../game/ov002_effect.h"
#include "../game/ov002_leave_field.h"

typedef unsigned short u16;
int Ov002_CanActivateJowgenTheSpiritualist(Ov002Effect *self) {
    int v = (int)gOv002_Duel.players[self->player & 1].handCount;
    if (v == 0) {
        return 0;
    }
    return Ov002_GoesToGraveByOwnerAndKind(self->player, 1) != 0;
}
