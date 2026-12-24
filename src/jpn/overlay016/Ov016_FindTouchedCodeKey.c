#include "../game/ov016_core.h"

/* Moves the choice to the key under the stylus; returns 0 if there is none. */
int Ov016_FindTouchedCodeKey(CodeInput *input) {
    int found = CODE_BUTTONS;       /* from here on the buttons count from BUTTON_LEFT */
    int i;

    for (i = 0; i < CODE_BUTTONS - 1; i++) {
        if (Ov016_IsTouchInRect(&gOv016_CodeButtons[i + 1])) {
            found = i;
            break;
        }
    }
    if (found < CODE_BUTTONS) {
        switch (found) {
        case BUTTON_LEFT - 1:
        case BUTTON_RIGHT - 1:
            input->column = found + 1;
            input->row = 3;
            break;
        case BUTTON_OK - 1:
            input->column = 3;
            input->row = 2;
            break;
        case BUTTON_ERASE_ALL - 1:
            input->column = 3;
            input->row = 1;
            break;
        default: {
            int digit = found - (BUTTON_DIGITS - 1);

            if (digit == 0) {
                input->column = 0;
                input->row = 3;
            } else if (digit >= 1 && digit <= 9) {
                found -= BUTTON_DIGITS;     /* the digit 1 becomes 0 */
                input->column = found % 3;
                input->row = found / 3;
            }
            break;
        }
        }
        return 1;
    }
    return 0;
}
