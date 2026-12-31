#include "../game/ov002_duel.h"
#include "../game/ov002_effect.h"
#include "../game/ov002_activation.h"
#include "../game/ov002_activation_summon.h"

typedef unsigned short u16;
int Ov002_CanActivateListSummonOnceWithHand(Ov002Effect *self, Ov002Effect *arg) {
    if (Ov002_CanActivateSpecialSummonFromList(self, arg) == 0) {
        return 0;
    }
    if (Ov002_CanActivateOncePerTurn(self, arg) == 0) {
        return 0;
    }
    return (int)gOv002_Duel.players[self->player & 1].handCount != 0;
}
