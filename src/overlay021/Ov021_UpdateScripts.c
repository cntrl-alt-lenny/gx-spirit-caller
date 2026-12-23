#include "game/ov021_core.h"

extern void func_0200ddc4(void);        /* moves the animations of the 3D objects on */

int Ov021_UpdateScripts(void) {
    func_0202111c();
    if (gOv021_Credits.use3d != 0) {
        func_0200ddc4();
    }
    return 1;
}
