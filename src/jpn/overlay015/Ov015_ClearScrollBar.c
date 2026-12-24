#include "../game/ov015_core.h"

/* Clears the two global bars, then sets the direction on the supplied bar. */
void Ov015_ClearScrollBar(RangeScrollBar *bar) {
    Fill32(0, &gOv015_ScrollBar, sizeof(RangeScrollBar));
    Ov005_ClearScrollBar(&bar->base);
    bar->base.horizontal = 0;
}
