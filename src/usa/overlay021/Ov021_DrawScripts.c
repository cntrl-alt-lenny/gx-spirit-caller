#include "../game/ov021_core.h"

#define REG_SWAP_BUFFERS (*(u32 *)0x04000540)

extern void Object3d_Draw(void);        /* draws the 3D objects */
extern int gDepthBufferW, gManualSort;        /* see Ov021_InitScreens */

int Ov021_DrawScripts(void) {
    ScriptPlayer_Draw();
    if (gOv021_Credits.use3d != 0) {
        Object3d_Draw();
        REG_SWAP_BUFFERS = (gDepthBufferW << 1) | gManualSort;
    }
    return 1;
}
