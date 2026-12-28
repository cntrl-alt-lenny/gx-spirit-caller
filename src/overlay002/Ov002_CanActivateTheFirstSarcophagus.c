#include "game/ov002_effect.h"

/* Ov002_CanActivateTheFirstSarcophagus: C-39 — if b6_11 == 5 return Ov002_CountFreeSpellZones(bit0)
 * > 0; else return 1. */
typedef unsigned short u16;
extern int Ov002_CountFreeSpellZones(int player);
int Ov002_CanActivateTheFirstSarcophagus(Ov002Effect *self) {
    if (self->event == 5) return Ov002_CountFreeSpellZones(self->player) > 0;
    return 1;
}
