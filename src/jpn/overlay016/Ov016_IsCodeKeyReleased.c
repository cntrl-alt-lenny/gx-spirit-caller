#include "../game/ov016_core.h"

/* The stylus was let go on one of the keys; the back button is not one of them. */
int Ov016_IsCodeKeyReleased(CodeInput *input) {
    int i;

    for (i = 0; i < CODE_BUTTONS - 1; i++) {
        if (Ov016_IsReleaseInRect(&gOv016_CodeButtons[i + 1])) {
            return 1;
        }
    }
    return 0;
}
