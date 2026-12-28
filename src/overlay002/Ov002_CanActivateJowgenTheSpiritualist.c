#include "game/ov002_effect.h"

/* Ov002_CanActivateJowgenTheSpiritualist: C-39f self-consumed — table[bit0]==0 ? 0 :
 * helper(bit0, 1) != 0. */
typedef unsigned short u16;
extern char gOv002_HandCounts[];
extern int Ov002_GoesToGraveByOwnerAndKind(int bit0, int k);
int Ov002_CanActivateJowgenTheSpiritualist(Ov002Effect *self) {
    int v = *(int *)(gOv002_HandCounts + (self->player & 1) * 0x868);
    if (v == 0) return 0;
    return Ov002_GoesToGraveByOwnerAndKind(self->player, 1) != 0;
}
