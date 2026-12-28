#include "../game/ov002_effect.h"

typedef unsigned short u16;
extern int Ov002_HasSendableHandCost(int player, int remaining, int excluded, int check, int kind);
int Ov002_CanActivateReturnOfTheDoomed(Ov002Effect *self) {
    if (self->event != 0x23) {
        if (Ov002_HasSendableHandCost(self->player, 1, self->copy, 1, 0) == 0) return 0;
    }
    return 1;
}
