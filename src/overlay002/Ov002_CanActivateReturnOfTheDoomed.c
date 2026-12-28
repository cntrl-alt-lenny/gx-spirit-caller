#include "game/ov002_effect.h"

/* Ov002_CanActivateReturnOfTheDoomed: C-39 — unless b6_11==0x23, require 5-arg helper
 * != 0; return 1 (inverted polarity, shared return 1). */
typedef unsigned short u16;
extern int Ov002_HasSendableHandCost(int player, int remaining, int excluded, int check, int kind);
int Ov002_CanActivateReturnOfTheDoomed(Ov002Effect *self) {
    if (self->event != 0x23) {
        if (Ov002_HasSendableHandCost(self->player, 1, self->copy, 1, 0) == 0) return 0;
    }
    return 1;
}
