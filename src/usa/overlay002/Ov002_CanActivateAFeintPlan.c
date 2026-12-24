/* Ov002_CanActivateAFeintPlan: returns 1 iff `data_ov002_022cf08c.phase <= 3` (unsigned). */
#include "../game/ov002_duel.h"

int Ov002_CanActivateAFeintPlan(void) {
    return data_ov002_022cf08c.phase <= 3;
}
