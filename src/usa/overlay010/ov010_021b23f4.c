#include "../game/ov010_core.h"

int Ov010_CanScroll(RangeScrollBar *bar) {
    if (bar->page == 0 || bar->max == bar->min) {
        return 0;
    }
    return 1;
}
