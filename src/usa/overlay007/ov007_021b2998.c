#include "../game/ov007_core.h"

int Ov007_InitView(EffectView *view) {
    Fill32(0, &gOv007_View, sizeof(EffectView));
    view->state = VIEWER_START;
    view->timer = 0;
    return 1;
}
