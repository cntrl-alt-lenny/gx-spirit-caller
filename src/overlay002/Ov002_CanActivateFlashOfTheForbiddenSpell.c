#include "game/ov002_effect.h"

/* Ov002_CanActivateFlashOfTheForbiddenSpell: C-39 — if b6_11 == 0x23 return 1; else
 * return Ov002_CountMonsters(1 - bit0) == 5. */
typedef unsigned short u16;
extern int Ov002_CountMonsters(int player);
int Ov002_CanActivateFlashOfTheForbiddenSpell(Ov002Effect *self) {
    if (self->event == 0x23) return 1;
    return Ov002_CountMonsters(1 - self->player) == 5;
}
