#include "../game/ov010_core.h"

struct RangeScrollBar;
extern void Ov005_DestructScrollBarBase(struct RangeScrollBar *bar);   /* of overlay 5's bar */

RangeScrollBar *Ov010_DestructScrollBar(RangeScrollBar *bar) {
    Ov005_DestructScrollBarBase(bar);
    return bar;
}
