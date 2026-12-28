#include "../game/ov002_effect.h"

typedef unsigned short u16;
extern int Ov002_CountFreeSpellZones(int player);
int Ov002_CanActivateTheFirstSarcophagus(Ov002Effect *self) {
    if (self->event == 5) return Ov002_CountFreeSpellZones(self->player) > 0;
    return 1;
}
