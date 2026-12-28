#include "../game/ov009_core.h"

extern u32 gKeypadSceneScript[];                 /* the script of the scene */

/* Clears the keypad, starts the script and loads the graphics of the touch screen. */
int Ov009_InitKeypad(Keypad *keypad) {
    MIi_CpuClearFast(0, &gOv009_Keypad, sizeof(Keypad));
    keypad->timer = 0;
    keypad->state = KEYPAD_WAIT;
    keypad->step = STEP_TYPE;
    keypad->digits = -1;
    keypad->position = DIGITS - 1;
    keypad->price = 0;
    keypad->column = 1;
    keypad->row = 0;
    keypad->script = Script_Open(gKeypadSceneScript);
    Script_Start(keypad->script);
    Ov009_LoadKeypadGraphics(keypad);
    Ov009_SetDisplayCardShown(&gOv009_Display, 0);
    return 1;
}
