#include "../game/ov017_core.h"

/* The stylus is on the button now. */
int Ov017_IsTouchInRect(Button *button) {
    int x;
    int y;

    func_020060f4(&x, &y);
    if (func_02006190() != 0 && button->x <= x && button->x + button->width > x && button->y <= y
        && button->y + button->height > y) {
        return 1;
    }
    return 0;
}
