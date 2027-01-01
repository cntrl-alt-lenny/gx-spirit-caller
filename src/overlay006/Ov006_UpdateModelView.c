#include "game/ov006_core.h"

enum { STEP_START, STEP_MODEL, STEP_DONE };

/* Returns 1 after the script has closed. */
int Ov006_UpdateModelView(ModelView *view) {
    switch (view->step) {
    case STEP_START:
        if (view->frame == 2) {
            Ov006_OpenModelView(view);
            view->step = STEP_MODEL;
            view->frame = 0;
        }
        break;
    case STEP_MODEL:
        if (view->frame == 3) {
            Ov006_ShowModelBackground(view, 1);
        }
        if (Script_IsOpen(view->script) == 0) {
            view->script = 0;
            view->step = STEP_DONE;
            view->frame = 0;
        } else {
            Ov006_UpdateModelScript(view);
        }
        break;
    case STEP_DONE:
        return 1;
    }

    view->frame++;
    return 0;
}
