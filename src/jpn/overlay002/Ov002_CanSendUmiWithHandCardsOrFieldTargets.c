#include "../game/ov002_duel.h"
#include "../game/ov002_effect.h"
#include "../game/ov002_activation.h"

typedef unsigned short u16;
int Ov002_CanSendUmiWithHandCardsOrFieldTargets(Ov002Effect *self) {
    if (Ov002_CanActivateSendFaceUpUmi(self) == 0) {
        return 0;
    }
    if (gOv002_Duel.players[self->player & 1].handCount != 0) {
        return 2;
    }
    return (gOv002_Duel.players[(1 - self->player) & 1].handCount != 0) ? 2 : 1;
}
