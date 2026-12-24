#include "../game/ov009_core.h"

/* Is the pen on the button now? */
int Ov009_IsButtonTouched(Keypad *keypad, Button *button) {
    int x, y;

    Touch_GetPoint(&x, &y);
    if (Touch_IsHeldRaw() != 0 && button->x <= x && button->x + button->width > x && button->y <= y
        && button->y + button->height > y) {
        return 1;
    }
    return 0;
}
