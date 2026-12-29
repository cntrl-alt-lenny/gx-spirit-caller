#include "../game/object_model.h"
#include "../game/ov006_core.h"
#include "../game/ov021_core.h"

/*
 * Object3d_Draw  draws the 3D objects
 * gDepthBufferW, gManualSort  see Ov021_InitScreens
 */

#define REG_SWAP_BUFFERS (*(u32 *)0x04000540)

int Ov021_DrawScripts(void) {
    ScriptPlayer_Draw();
    if (gOv021_Credits.use3d != 0) {
        Object3d_Draw();
        REG_SWAP_BUFFERS = (gDepthBufferW << 1) | gManualSort;
    }
    return 1;
}
