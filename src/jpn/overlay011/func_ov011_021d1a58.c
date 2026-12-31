#include "../game/ov011_core.h"

/* Ends the walk when the player has arrived, and returns 0 then. */
int Ov011_FinishWalkIfArrived(void) {
    if (Ov011_HasArrived() == 0) {
        return 1;
    }
    Ov011_EndWalking();
    Ov011_SpendPathTime();
    Ov011_ClearPath();
    return 0;
}
