#include "../game/ov005_core.h"
#include <nitro/mi.h>

/* Without a parameter, although some callers give it one: it always clears the same scroll bar. */
int Ov005_ClearScrollBar(void) {
    Fill32(0, &gOv005_ScrollBar, sizeof(ScrollBar));
    return 1;
}
