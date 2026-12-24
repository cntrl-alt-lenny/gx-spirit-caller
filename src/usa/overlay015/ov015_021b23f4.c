#include "../game/ov015_core.h"

int Ov015_CanScroll(RangeScrollBar *bar) {
    if (bar->page == 0 || bar->max == bar->min) {
        return 0;
    }
    return 1;
}
