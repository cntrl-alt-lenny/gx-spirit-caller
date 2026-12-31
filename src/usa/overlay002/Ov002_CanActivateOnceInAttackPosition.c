#include "../game/ov002_player_fields.h"
#include "../game/ov002_duel.h"
#include "../game/ov002_effect.h"
#include "../game/ov002_activation.h"

typedef unsigned short u16;
int Ov002_CanActivateOnceInAttackPosition(Ov002Effect *self, Ov002Effect *arg) {
    if (gOv002_Duel.players[self->player & 1].slots[self->slot].battlePosition != 0) {
        return 0;
    }
    return Ov002_CanActivateOncePerTurn(self, arg);
}
