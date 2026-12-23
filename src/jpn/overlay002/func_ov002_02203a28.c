#include "../game/ov002_duel.h"

extern int func_ov002_021c2544(int side, int slot, unsigned int card);
int func_ov002_02203a28(void) {
    int side, slot;
    Ov002Slot *entry;
    for (side = 0; side < 2; side++) {
        slot = 5;
        entry = &data_ov002_022cf08c.players[side & 1].slots[5];
        do {
            if (func_ov002_021c2544(side, slot, entry->card.id)) return 1;
            slot++;
            entry++;
        } while (slot < 10);
    }
    return 0;
}
