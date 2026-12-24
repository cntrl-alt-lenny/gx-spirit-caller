#include "../game/ov015_core.h"

/* Clears gOv015_ScrollBar whatever the parameter is; only the last line uses that. */
void Ov015_ClearScrollBar(RangeScrollBar *bar) {
    Fill32(0, &gOv015_ScrollBar, sizeof(RangeScrollBar));
    Ov005_ClearScrollBar(bar);
    bar->base.horizontal = 0;
}
