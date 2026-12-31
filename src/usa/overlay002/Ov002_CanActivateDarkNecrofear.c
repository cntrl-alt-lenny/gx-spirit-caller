#include "../game/ov002_effect.h"
#include "../game/ov002_card_search.h"
#include "../game/ov002_slot_stats.h"

typedef unsigned short u16;

int Ov002_CanActivateDarkNecrofear(Ov002Effect *self) {
    if (self->category != 2) {
        return 0;
    }
    if (Ov002_FindFreeSpellZone(self->player) < 0) {
        return 0;
    }
    return Ov002_FindInGrave(self->player, self->copy) >= 0;
}
