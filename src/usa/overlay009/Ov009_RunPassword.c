#include "../game/object_model.h"
#include "../game/ov009_core.h"

/*
 * Object3d_Update  updates the 3D objects
 * Object3d_Draw  draws them
 */

#define REG_SWAP_BUFFERS (*(int *)0x04000540)

extern int gDepthBufferW, gManualSort;        /* see Ov009_InitPassword */

/* Second step: one frame of the scene. */
int Ov009_RunPassword(void) {
    int isKeypadOver = Ov009_UpdateKeypad(&gOv009_Keypad);
    int isDisplayOver = Ov009_UpdateDisplay(&gOv009_Display);

    ScriptPlayer_Update();
    Object3d_Update();
    Ov009_DrawKeypad(&gOv009_Keypad);
    Ov009_DrawDisplay(&gOv009_Display);
    ScriptPlayer_Draw();
    Object3d_Draw();
    REG_SWAP_BUFFERS = (gDepthBufferW << 1) | gManualSort;
    return isKeypadOver != 0 && isDisplayOver != 0;
}
