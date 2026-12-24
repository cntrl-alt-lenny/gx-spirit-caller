#include "../game/ov019_core.h"

/* The stylus is on the button now. */
int Ov019_IsTouchInRect(Button *button) {
    int x;
    int y;

    Touch_GetPoint(&x, &y);
    if (Touch_IsHeldRaw() != 0 && button->x <= x && button->x + button->width > x && button->y <= y
        && button->y + button->height > y) {
        return 1;
    }
    return 0;
}
