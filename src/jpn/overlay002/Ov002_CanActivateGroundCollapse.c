#include "../game/ov002_slot_stats.h"

/* Ov002_CanActivateGroundCollapse: count mismatches of Ov002_IsZoneFreeIncludingBattle(i,j) over the
 * 2x5 grid i=0..1, j=0..4; return whether more than one mismatched. */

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
