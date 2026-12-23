#include "../game/ov021_core.h"

#define REG_SWAP_BUFFERS (*(u32 *)0x04000540)

extern void func_0200e9a8(void);        /* draws the 3D objects */
extern int data_020c3d68, data_02103cc0;        /* see Ov021_InitScreens */

int Ov021_DrawScripts(void) {
    func_02021104();
    if (gOv021_Credits.use3d != 0) {
        func_0200e9a8();
        REG_SWAP_BUFFERS = (data_020c3d68 << 1) | data_02103cc0;
    }
    return 1;
}
