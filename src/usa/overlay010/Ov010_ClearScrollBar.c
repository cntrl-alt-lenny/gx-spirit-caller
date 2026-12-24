#include "../game/ov010_core.h"

/* Clears gOv010_ScrollBar whatever the parameter is; only the last line uses that. */
void Ov010_ClearScrollBar(RangeScrollBar *bar) {
    Fill32(0, &gOv010_ScrollBar, sizeof(RangeScrollBar));
    Ov005_ClearScrollBar(bar);
    bar->base.horizontal = 0;
}
