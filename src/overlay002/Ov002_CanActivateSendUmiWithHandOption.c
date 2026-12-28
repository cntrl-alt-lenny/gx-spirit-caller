#include "game/ov002_effect.h"

/* Ov002_CanActivateSendUmiWithHandOption: C-39f — pre() guard, then table[bit0]!=0 ? 2 :
 * (table[1-bit0]!=0 ? 2 : 1). */
typedef unsigned short u16;
extern char gOv002_HandCounts[];
extern int Ov002_CanActivateSendFaceUpUmi(Ov002Effect *effect);
int Ov002_CanActivateSendUmiWithHandOption(Ov002Effect *self) {
    if (Ov002_CanActivateSendFaceUpUmi(self) == 0) return 0;
    if (*(unsigned int *)(gOv002_HandCounts + (self->player & 1) * 0x868) != 0) return 2;
    return (*(unsigned int *)(gOv002_HandCounts + ((1 - self->player) & 1) * 0x868) != 0) ? 2 : 1;
}
