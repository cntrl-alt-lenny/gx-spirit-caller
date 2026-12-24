#include "../game/ov021_core.h"

extern void Object3d_Finish(void);        /* frees the 3D objects */

/* Hides all layers and closes the scripts. */
int Ov021_CloseScreens(void) {
    REG_DISPCNT &= ~PLANES_MASK;
    REG_DB_DISPCNT &= ~PLANES_MASK;
    ScriptPlayer_Finish();
    if (gOv021_Credits.use3d != 0) {
        Object3d_Finish();
    }
    return 1;
}
