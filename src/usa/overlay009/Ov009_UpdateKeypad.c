#include "../game/ov009_core.h"

#define DISPCNT (*(u32 *)0x04000000)
#define DB_DISPCNT (*(u32 *)0x04001000)

/* Turns the screens on after four frames, runs the keypad, and turns them off at the end. */
int Ov009_UpdateKeypad(Keypad *keypad) {
    int isOver = 0;

    switch (keypad->state) {
    case KEYPAD_WAIT:
        keypad->timer++;
        if (keypad->timer == 4) {
            DISPCNT = (DISPCNT & ~PLANES_MASK) | PLANES(PLANE_BG0 | PLANE_BG3 | PLANE_OBJ);
            DB_DISPCNT = (DB_DISPCNT & ~PLANES_MASK) | PLANES(PLANE_BG3 | PLANE_OBJ);
            keypad->timer = 0;
            keypad->state = KEYPAD_RUN;
        }
        break;
    case KEYPAD_RUN:
        if (Ov009_RunKeypad(keypad)) {
            keypad->timer = 0;
            keypad->state = KEYPAD_LEAVE;
        }
        break;
    case KEYPAD_LEAVE:
        if (keypad->timer == 14) {
            DISPCNT &= ~PLANES_MASK;
            DB_DISPCNT &= ~PLANES_MASK;
        }
        if (func_02021584(keypad->script) == 0) {
            isOver = 1;
        }
        keypad->timer++;
        break;
    }
    return isOver;
}
