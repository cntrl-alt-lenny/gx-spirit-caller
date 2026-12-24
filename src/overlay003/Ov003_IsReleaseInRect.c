#include "game/ov003_core.h"

/* Was the pen lifted from this button? */
int Ov003_IsReleaseInRect(Janken *janken, JankenButton *button) {
    int x, y;

    func_02006148(&x, &y);
    if (func_0200617c() != 0 && button->x <= x && button->x + button->width > x && button->y <= y &&
        button->y + button->height > y) {
        return 1;
    }
    return 0;
}
