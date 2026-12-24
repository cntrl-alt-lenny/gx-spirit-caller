#include "../game/ov006_core.h"

int Ov006_InitModelView(ModelView *view) {
    Fill32(0, &gOv006_ModelView, sizeof(ModelView));
    view->step = 0;
    view->frame = 0;
    view->card = 0;
    view->shownModel = -1;
    view->timer = 0;
    return 1;
}
