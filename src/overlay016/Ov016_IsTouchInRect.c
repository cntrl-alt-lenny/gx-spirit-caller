#include "game/ov016_core.h"

/* The stylus is on the button now. */
int Ov016_IsTouchInRect(Button *button) {
    int x;
    int y;

    func_02006110(&x, &y);
    if (func_020061ac() != 0 && button->x <= x && button->x + button->width > x && button->y <= y
        && button->y + button->height > y) {
        return 1;
    }
    return 0;
}
