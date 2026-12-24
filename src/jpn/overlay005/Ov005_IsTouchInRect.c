#include "../game/ov005_local.h"

/* Is the button touched now? */
int Ov005_IsTouchInRect(Keyboard *keyboard, Button *button) {
    int x, y;

    Touch_GetPoint(&x, &y);
    if (Touch_IsHeldRaw() != 0 && button->x <= x && button->x + button->width > x
        && button->y <= y && button->y + button->height > y) {
        return 1;
    }
    return 0;
}
