#include "../game/ov015_core.h"

extern void Ov005_DestructScrollBarBase(RangeScrollBar *bar);   /* of overlay 5's bar */

RangeScrollBar *Ov015_DestructScrollBar(RangeScrollBar *bar) {
    Ov005_DestructScrollBarBase(bar);
    return bar;
}
