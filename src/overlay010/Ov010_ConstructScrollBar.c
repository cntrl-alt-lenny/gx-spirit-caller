#include "game/ov010_core.h"

extern int func_ov005_021aa4a0(RangeScrollBar *bar);    /* the constructor of overlay 5's bar */

RangeScrollBar *Ov010_ConstructScrollBar(RangeScrollBar *bar) {
    func_ov005_021aa4a0(bar);
    return bar;
}
