#include "../game/ov016_core.h"

/* From a key, as Ov016_GetChosenKey returns it, to its place in gOv016_CodeButtons. */
int Ov016_GetKeyButton(CodeInput *input, int key) {
    if (key >= KEYPAD_LEFT) {
        return key - (KEYPAD_LEFT - BUTTON_LEFT);
    }
    return key + BUTTON_DIGITS;
}
