#include "../game/ov015_core.h"

extern void Ov005_ConstructScrollBarBase(RangeScrollBar *bar);  /* of overlay 5's bar */

RangeScrollBar *Ov015_ConstructScrollBar(RangeScrollBar *bar) {
    Ov005_ConstructScrollBarBase(bar);
    return bar;
}
