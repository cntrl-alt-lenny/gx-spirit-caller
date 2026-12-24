#include "../game/ov006_core.h"

int Ov006_SetModelSecondView(ModelView *view, int second) {
    view->isSecondView = second;
    view->viewChanged = 1;
    return 1;
}
