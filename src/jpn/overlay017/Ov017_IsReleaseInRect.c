#include "../game/ov017_core.h"

/* The stylus has just left the screen on the button. */
int Ov017_IsReleaseInRect(Button *button) {
    int x;
    int y;

    Touch_GetReleasePoint(&x, &y);
    if (Touch_IsReleased() != 0 && button->x <= x && button->x + button->width > x && button->y <= y
        && button->y + button->height > y) {
        return 1;
    }
    return 0;
}
