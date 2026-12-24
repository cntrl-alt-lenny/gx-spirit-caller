/* Ov002_CanActivateThunderOfRuler: 0 unless the active player (d008c+3308) owns arg0's flag;
 * then 1 iff the phase (d008c+3320) is 1. */
#include "ov002_core.h"
int Ov002_CanActivateThunderOfRuler(struct Ov002Self *arg0) {
    if (*(int *)(data_ov002_022d008c + 3308) == arg0->b0) return 0;
    return *(int *)(data_ov002_022d008c + 3320) == 1;
}
