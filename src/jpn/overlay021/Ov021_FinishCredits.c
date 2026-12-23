#include "../game/ov021_core.h"

/* Fourth step. */
int Ov021_FinishCredits(void) {
    Ov021_EndStaffRoll(&gOv021_StaffRoll);
    Ov021_EndPairGame(&gOv021_PairGame);
    Ov021_CloseScreens();
    gOv021_Credits.step = STEP_FREE;
    return 1;
}
