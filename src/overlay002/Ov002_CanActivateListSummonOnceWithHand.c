#include "game/ov002_effect.h"

/* Ov002_CanActivateListSummonOnceWithHand: C-39f — two pre() guards, then table[bit0] != 0. */
typedef unsigned short u16;
extern char gOv002_HandCounts[];
extern int Ov002_CanActivateSpecialSummonFromList(Ov002Effect *effect, Ov002Effect *unusedContext);
extern int Ov002_CanActivateOncePerTurn(Ov002Effect *effect, Ov002Effect *unusedContext);
int Ov002_CanActivateListSummonOnceWithHand(Ov002Effect *self, Ov002Effect *arg) {
    if (Ov002_CanActivateSpecialSummonFromList(self, arg) == 0) return 0;
    if (Ov002_CanActivateOncePerTurn(self, arg) == 0) return 0;
    return *(int *)(gOv002_HandCounts + (self->player & 1) * 0x868) != 0;
}
