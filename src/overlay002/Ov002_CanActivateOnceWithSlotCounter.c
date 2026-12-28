#include "game/ov002_effect.h"

/* Ov002_CanActivateOnceWithSlotCounter: C-39f — if pre() and 2-D table[bit0][b1_5] != 0,
 * return 1; else 0. Inverted polarity (body inside the if) so pre()==0
 * branches to the shared return 0. */
typedef unsigned short u16;
extern char gOv002_Duel_SlotCounter[];
extern int Ov002_CanActivateOncePerTurn(Ov002Effect *effect, Ov002Effect *unusedContext);
int Ov002_CanActivateOnceWithSlotCounter(Ov002Effect *self, Ov002Effect *arg1) {
    if (Ov002_CanActivateOncePerTurn(self, arg1) != 0) {
        return *(int *)(gOv002_Duel_SlotCounter + (self->player & 1) * 0x868 + self->slot * 0x14) != 0;
    }
    return 0;
}
