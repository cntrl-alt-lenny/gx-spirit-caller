#include "../game/ov002_tables.h"
extern int Ov002_IsZoneFreeIncludingBattle(int player, int slot);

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
