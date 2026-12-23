#include "game/ov021_core.h"

extern void func_0200ad90(void);        /* frees the 3D objects */

/* Hides all layers and closes the scripts. */
int Ov021_CloseScreens(void) {
    REG_DISPCNT &= ~PLANES_MASK;
    REG_DB_DISPCNT &= ~PLANES_MASK;
    func_020210b8();
    if (gOv021_Credits.use3d != 0) {
        func_0200ad90();
    }
    return 1;
}
