#include "../game/ov015_core.h"

void Ov015_SetScrollRange(RangeScrollBar *bar, int min, int max) {
    bar->min = min;
    bar->max = max;
    Ov015_SetScrollValue(bar, Ov015_GetScrollValue(bar));
    Ov015_SetScrollPage(bar, bar->page);
}
