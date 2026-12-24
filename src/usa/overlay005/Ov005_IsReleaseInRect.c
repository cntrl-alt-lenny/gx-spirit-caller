#include "../game/ov005_local.h"

/* Was the touch let go on the button? */
int Ov005_IsReleaseInRect(Keyboard *keyboard, Button *button) {
    int x, y;

    Touch_GetReleasePoint(&x, &y);
    if (Touch_IsReleased() != 0 && button->x <= x && button->x + button->width > x
        && button->y <= y && button->y + button->height > y) {
        return 1;
    }
    return 0;
}
