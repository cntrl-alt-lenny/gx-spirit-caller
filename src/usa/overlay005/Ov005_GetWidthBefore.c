#include "../game/ov005_local.h"

/* The width of the first letters of the text, for the place of the cursor. */
int Ov005_GetWidthBefore(Keyboard *keyboard, int count) {
    int length = Runtime_GetStringLength(keyboard->text);
    int width = 0;
    int i;

    if (count > length) {
        count = length;
    }
    for (i = 0; i < count; i++) {
        width += keyboard->widths[i];
    }
    return width;
}
