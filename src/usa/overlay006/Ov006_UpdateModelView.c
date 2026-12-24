#include "../game/ov006_core.h"

/* Returns 1 after the script has closed. */
int Ov006_UpdateModelView(ModelView *view) {
    switch (view->step) {
    case 0:
        if (view->frame == 2) {
            Ov006_OpenModelView(view);
            view->step = 1;
            view->frame = 0;
        }
        break;
    case 1:
        if (view->frame == 3) {
            Ov006_ShowModelBackground(view, 1);
        }
        if (Script_IsOpen(view->script) == 0) {
            view->script = 0;
            view->step = 2;
            view->frame = 0;
        } else {
            Ov006_UpdateModelScript(view);
        }
        break;
    case 2:
        return 1;
    }

    view->frame++;
    return 0;
}
