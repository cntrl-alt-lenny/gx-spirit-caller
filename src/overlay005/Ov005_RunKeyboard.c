#include "game/ov005_local.h"

#define FADE_STEPS 16

int Ov005_RunKeyboard(Keyboard *keyboard) {
    int isFinished = 0;

    switch (keyboard->phase) {
    case KEYBOARD_COMES:
        keyboard->timer++;
        GXx_SetMasterBrightness_((u16 *)&REG_MASTER_BRIGHT, keyboard->timer - FADE_STEPS);
        GXx_SetMasterBrightness_((u16 *)&REG_DB_MASTER_BRIGHT, keyboard->timer - FADE_STEPS);
        if (keyboard->timer >= FADE_STEPS) {
            keyboard->phase = KEYBOARD_RUNS;
            keyboard->timer = 0;
        }
        break;
    case KEYBOARD_RUNS:
        if (Ov005_ReadKeyboardInput(keyboard)) {
            keyboard->phase = KEYBOARD_GOES;
            keyboard->timer = 0;
        }
        break;
    case KEYBOARD_GOES:
        keyboard->timer++;
        GXx_SetMasterBrightness_((u16 *)&REG_MASTER_BRIGHT, -keyboard->timer);
        GXx_SetMasterBrightness_((u16 *)&REG_DB_MASTER_BRIGHT, -keyboard->timer);
        if (keyboard->timer >= FADE_STEPS) {
            isFinished = 1;
        }
        break;
    }
    return isFinished;
}
