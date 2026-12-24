#include "../game/ov000_story.h"

/* The value from the place of the thumb. */
u32 Ov000_FindScrollValue(Ov000Curve *bar) {
    int arrowHeight = bar->arrowHeight;
    int done = bar->thumbY - (arrowHeight + bar->y);
    int last = bar->total - bar->page;
    int product = done * last;
    int way = bar->height - 2 * arrowHeight - bar->thumbHeight;

    return (u32)(product + way / 2) / (u32)way;
}
