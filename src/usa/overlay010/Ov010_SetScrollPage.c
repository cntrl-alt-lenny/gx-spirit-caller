#include "../game/ov010_core.h"

/* Sets how much is on the screen. A touch of the track then moves the thumb by half a page. */
void Ov010_SetScrollPage(RangeScrollBar *bar, int page) {
    int travel = bar->base.thumbEnd.top - bar->base.thumb.top;
    int range;

    bar->page = page;
    if (bar->page == 0) {
        bar->base.page = 0;
        return;
    }
    if (bar->max == bar->min) {
        bar->base.page = 0;
        return;
    }
    range = bar->max - bar->min;
    if (bar->page >= range * 2) {
        bar->base.page = travel;
        return;
    }
    bar->base.page = travel * bar->page / (range * 2);
}
