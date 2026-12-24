#include "../game/ov010_core.h"

void Ov010_SetScrollRange(RangeScrollBar *bar, int min, int max) {
    bar->min = min;
    bar->max = max;
    Ov010_SetScrollValue(bar, Ov010_GetScrollValue(bar));
    Ov010_SetScrollPage(bar, bar->page);
}
