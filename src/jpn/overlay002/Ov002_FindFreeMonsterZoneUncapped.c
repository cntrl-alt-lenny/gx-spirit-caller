#include "../game/ov002_tables.h"
#include "../game/ov002_slot_stats.h"

int Ov002_FindFreeMonsterZoneUncapped(int player) {
    int i;
    for (i = 0; i < 5; i++) {
        int slot = gOv002_FreeMonsterZoneOrder[i];
        if (Ov002_IsZoneFreeIncludingBattle(player, slot) != 0) {
            return slot;
        }
    }
    return -1;
}
