#include "../game/ov002_effect.h"

extern int Ov002_FitsSlotTributeByStats(Ov002Effect *effect, int player, int slot);

/* Elemental Burst stores a mask of chosen tributes for each player in targets[2..3]. */
int Ov002_IsUnselectedStatTribute(Ov002Effect *effect, int player, int slot) {
    int available;

    if (!Ov002_FitsSlotTributeByStats(effect, player, slot)) {
        return 0;
    }
    available = 1;
    if (effect->targets[player + 2] & (1 << slot)) {
        available = 0;
    }
    return available;
}
