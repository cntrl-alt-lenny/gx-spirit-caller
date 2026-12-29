#include "../game/ov005_core.h"
#include <nitro/mi.h>

int Ov005_ClearGlobalScrollBar(ScrollBar *unused) {
    Fill32(0, &gOv005_ScrollBar, sizeof(ScrollBar));
    return 1;
}
