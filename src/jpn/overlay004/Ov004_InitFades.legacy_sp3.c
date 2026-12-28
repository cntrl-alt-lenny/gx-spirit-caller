#include "ov004_wifi.h"

/* Both displays start white. */
void Ov004_InitFades(void) {
    gOv004_Fades = Ov004_AllocCleared(sizeof(UiFades), 4);
    G2x_SetPlaneBrightness(&REG_BLDCNT, UI_ALL_PLANES, UI_BRIGHTNESS_MAX);
    G2x_SetPlaneBrightness(&REG_DB_BLDCNT, UI_ALL_PLANES, UI_BRIGHTNESS_MAX);
}
