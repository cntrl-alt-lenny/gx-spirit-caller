/* Ov002_CanActivateAFeintPlan: returns 1 iff `gOv002_Duel.phase <= 3` (unsigned). */
#include "../game/ov002_duel.h"

int Ov002_CanActivateAFeintPlan(void) {
    return gOv002_Duel.phase <= 3;
}
