#include "../game/ov015_core.h"

/* The value, worked out from the place of the thumb when that has moved. */
int Ov015_GetScrollValue(RangeScrollBar *bar) {
    int travel = bar->base.thumbEnd.top - bar->base.thumb.top;
    int position = bar->base.value;

    if (bar->moved == 1) {
        int max = bar->max;
        int min = bar->min;

        if (min == max) {
            bar->value = min;
        } else {
            bar->value = min + position * (max - min) / travel;
        }
        bar->moved = 0;
    }
    return bar->value;
}
