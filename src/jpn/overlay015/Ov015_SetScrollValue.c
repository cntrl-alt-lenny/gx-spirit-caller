#include "../game/ov015_core.h"

/* Sets the value, within the limits, and puts the thumb there. */
void Ov015_SetScrollValue(RangeScrollBar *bar, int value) {
    int travel = bar->base.thumbEnd.top - bar->base.thumb.top;
    int position;

    if (value < bar->min) {
        value = bar->min;
    }
    if (value > bar->max) {
        value = bar->max;
    }
    bar->value = value;
    if (bar->min == bar->max) {
        position = 0;
    } else {
        position = travel * (value - bar->min) / (bar->max - bar->min);
    }
    bar->base.value = position;
}
