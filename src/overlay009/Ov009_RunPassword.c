#include "game/ov009_core.h"

#define REG_SWAP_BUFFERS (*(int *)0x04000540)

extern void func_0200ddc4(void);        /* updates the 3D objects */
extern void func_0200e9c4(void);        /* draws them */
extern int data_020c3e48, data_02103da0;        /* see Ov009_InitPassword */

/* Second step: one frame of the scene. */
int Ov009_RunPassword(void) {
    int isKeypadOver = Ov009_UpdateKeypad(&gOv009_Keypad);
    int isDisplayOver = Ov009_UpdateDisplay(&gOv009_Display);

    func_0202111c();
    func_0200ddc4();
    Ov009_DrawKeypad(&gOv009_Keypad);
    Ov009_DrawDisplay(&gOv009_Display);
    func_02021158();
    func_0200e9c4();
    REG_SWAP_BUFFERS = (data_020c3e48 << 1) | data_02103da0;
    return isKeypadOver != 0 && isDisplayOver != 0;
}
