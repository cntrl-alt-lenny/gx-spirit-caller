#include "game/ov002_areas.h"
#include "../game/ov002_duel.h"

extern int Ov002_IsEquipCardAt(int player, int slot, unsigned int id);
int Ov002_CanActivateCollectedPower(void) {
    int side, slot;
    Ov002Slot *entry;
    for (side = 0; side < 2; side++) {
        slot = 5;
        entry = &data_ov002_022cf08c.players[side & 1].slots[5];
        do {
            if (Ov002_IsEquipCardAt(side, slot, entry->card.id)) return 1;
            slot++;
            entry++;
        } while (slot < FIELD_SLOT);
    }
    return 0;
}
