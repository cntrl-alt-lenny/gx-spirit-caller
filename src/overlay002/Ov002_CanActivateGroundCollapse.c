#include "game/ov002_slot_stats.h"

/* Needs at least two free monster zones, counted over both sides. */
int Ov002_CanActivateGroundCollapse(void) {
    int i, j, count = 0;
    for (i = 0; i < 2; i++) {
        for (j = 0; j <= 4; j++) {
            if (Ov002_IsZoneFreeIncludingBattle(i, j)) {
                count++;
            }
        }
    }
    return count > 1;
}
