#include "../game/ov002_effect.h"

typedef unsigned short u16;
extern int Ov002_CountFaceUpMonstersOfType(int player, int attr);
int Ov002_CanActivateWithFaceUpDragon(Ov002Effect *self) {
    if (self->event == 0x23) return 1;
    return Ov002_CountFaceUpMonstersOfType(self->player, 1) > 0;
}
