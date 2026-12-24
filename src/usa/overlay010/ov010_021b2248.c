#include "../game/ov010_core.h"

extern void func_ov005_021aa3cc(RangeScrollBar *bar);   /* the destructor of overlay 5's bar */

RangeScrollBar *Ov010_DestructScrollBar(RangeScrollBar *bar) {
    func_ov005_021aa3cc(bar);
    return bar;
}
