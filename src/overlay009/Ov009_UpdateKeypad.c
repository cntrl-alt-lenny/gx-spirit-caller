#include "game/hw_registers.h"
#include "game/ov009_core.h"

/* Turns the screens on after four frames, runs the keypad, and turns them off at the end. */
int Ov009_UpdateKeypad(Keypad *keypad) {
    int isOver = 0;

    switch (keypad->state) {
    case KEYPAD_WAIT:
        keypad->timer++;
        if (keypad->timer == 4) {
            REG_DISPCNT = (REG_DISPCNT & ~PLANES_MASK) | PLANES(PLANE_BG0 | PLANE_BG3 | PLANE_OBJ);
            REG_DB_DISPCNT = (REG_DB_DISPCNT & ~PLANES_MASK) | PLANES(PLANE_BG3 | PLANE_OBJ);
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
            REG_DISPCNT &= ~PLANES_MASK;
            REG_DB_DISPCNT &= ~PLANES_MASK;
        }
        if (Script_IsOpen(keypad->script) == 0) {
            isOver = 1;
        }
        keypad->timer++;
        break;
    }
    return isOver;
}
