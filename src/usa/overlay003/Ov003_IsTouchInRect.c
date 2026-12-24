#include "../game/ov003_core.h"

/* Is this button touched now? */
int Ov003_IsTouchInRect(Janken *janken, JankenButton *button) {
    int x, y;

    Touch_GetPoint(&x, &y);
    if (Touch_IsHeldRaw() != 0 && button->x <= x && button->x + button->width > x && button->y <= y &&
        button->y + button->height > y) {
        return 1;
    }
    return 0;
}
