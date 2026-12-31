#include "../game/ov002_effect.h"
#include "../game/ov002_slot_stats.h"

typedef unsigned short u16;
int Ov002_CanActivateOjamaKing(Ov002Effect *self) {
    int i;
    for (i = 0; i <= 4; i++) {
        if (Ov002_IsZoneFreeIncludingBattle(1 - self->player, i) != 0) {
            return 1;
        }
    }
    return 0;
}
