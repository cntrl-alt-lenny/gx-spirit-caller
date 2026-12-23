#include "../game/ov021_core.h"

/* Second step. */
int Ov021_StartCredits(void) {
    Ov021_InitScreens(1);
    Ov021_InitStaffRoll(&gOv021_StaffRoll);
    Ov021_InitPairGame(&gOv021_PairGame);
    gOv021_Credits.step = STEP_RUN;
    return 1;
}
