#include "../game/ov000_story.h"

/* Which part of the bar is at a point: SCROLL_... */
int Ov000_FindScrollBarPart(Ov000Curve *bar, u32 x, u32 y) {
    int thumbY = Ov000_PlaceThumb(bar);

    if (x >= bar->x && x < bar->x + bar->width && y >= bar->y && y < bar->y + bar->height) {
        if (y < bar->y + bar->arrowHeight) {
            return SCROLL_ARROW_UP;
        }
        if ((int)y < thumbY) {
            return SCROLL_ABOVE_THUMB;
        }
        if (y < thumbY + bar->thumbHeight) {
            return SCROLL_THUMB;
        }
        if (y < bar->y + bar->height - bar->arrowHeight) {
            return SCROLL_BELOW_THUMB;
        }
        return SCROLL_ARROW_DOWN;
    }
    return SCROLL_NOTHING;
}
