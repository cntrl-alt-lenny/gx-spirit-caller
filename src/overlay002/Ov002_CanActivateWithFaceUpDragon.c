#include "game/ov002_effect.h"

/* Ov002_CanActivateWithFaceUpDragon: C-39 — if b6_11 == 0x23 return 1; else
 * return Ov002_CountFaceUpMonstersOfType(bit0, 1) > 0. */
typedef unsigned short u16;
extern int Ov002_CountFaceUpMonstersOfType(int player, int attr);
int Ov002_CanActivateWithFaceUpDragon(Ov002Effect *self) {
    if (self->event == 0x23) return 1;
    return Ov002_CountFaceUpMonstersOfType(self->player, 1) > 0;
}
