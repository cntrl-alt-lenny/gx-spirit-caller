#include "../game/ov009_core.h"

/* Frees the sprites and closes the script. */
int Ov009_EndKeypad(Keypad *keypad) {
    if (keypad->files[0] != 0) {
        func_0201eee8(keypad->animationBank, &keypad->animation, keypad->files);
        keypad->files[1] = 0;
        keypad->files[0] = 0;
    }
    if (keypad->script != 0) {
        func_02021278(keypad->script);
    }
    return 1;
}
