#include "../game/ov021_core.h"

extern void func_0200ad74(void);        /* frees the 3D objects */

/* Hides all layers and closes the scripts. */
int Ov021_CloseScreens(void) {
    REG_DISPCNT &= ~PLANES_MASK;
    REG_DB_DISPCNT &= ~PLANES_MASK;
    func_02021064();
    if (gOv021_Credits.use3d != 0) {
        func_0200ad74();
    }
    return 1;
}
