#include "../game/ov016_core.h"

/* The stylus has just left the screen on the button. */
int Ov016_IsReleaseInRect(Button *button) {
    int x;
    int y;

    func_0200612c(&x, &y);
    if (func_02006160() != 0 && button->x <= x && button->x + button->width > x && button->y <= y
        && button->y + button->height > y) {
        return 1;
    }
    return 0;
}
