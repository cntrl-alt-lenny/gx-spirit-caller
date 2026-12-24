#include "../game/ov000_story.h"

/* Where the thumb belongs, from the value. */
u32 Ov000_PlaceThumb(Ov000Curve *bar) {
    u32 arrowHeight = bar->arrowHeight;
    u32 way = bar->height - 2 * arrowHeight - bar->thumbHeight;
    u32 last = bar->total - bar->page;

    return arrowHeight + bar->y + (bar->value * way + (last >> 1)) / last;
}
