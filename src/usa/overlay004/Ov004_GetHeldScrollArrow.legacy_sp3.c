#include "ov004_wifi.h"

/* Which arrow the stylus is on. The argument is not used. */
int Ov004_GetHeldScrollArrow(int unusedPart) {
    UiRect rect;
    int i;

    for (i = SCROLL_PART_ARROW_UP; i <= SCROLL_PART_ARROW_DOWN; i++) {
        Ov004_GetScrollBarRect(i, &rect);
        if (Ov004_IsRectHeld(&rect)) {
            return i;
        }
    }
    return SCROLL_PART_NONE;
}
