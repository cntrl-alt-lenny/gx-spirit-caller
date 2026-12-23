#include "../game/ov021_core.h"

extern void func_0200dda8(void);        /* moves the animations of the 3D objects on */

int Ov021_UpdateScripts(void) {
    func_020210c8();
    if (gOv021_Credits.use3d != 0) {
        func_0200dda8();
    }
    return 1;
}
