#include "../game/ov002_effect.h"

/* Reject the activation if the opponent has a face-up monster linked to 0x1318. */
#include "ov002_core.h"

extern char data_ov002_022d008c[];
extern int Ov002_CountFaceUpMonstersLinkedToId(int player, int sourceId);

int Ov002_CanActivateOverpoweringEye(Ov002Effect *self) {
    if (*(int *)(data_ov002_022d008c + 0xCF8) != 2)
        return 0;
    return Ov002_CountFaceUpMonstersLinkedToId(1 - self->player, 0x1318) == 0;
}
