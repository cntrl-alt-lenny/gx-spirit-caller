#include "../game/ov015_core.h"

extern int func_ov005_021aa3c0(RangeScrollBar *bar);    /* the constructor of overlay 5's bar */

RangeScrollBar *Ov015_ConstructScrollBar(RangeScrollBar *bar) {
    func_ov005_021aa3c0(bar);
    return bar;
}
