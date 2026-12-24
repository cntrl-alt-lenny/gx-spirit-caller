#include "../game/ov007_core.h"

int Ov007_UpdateView(EffectView *view) {
    switch (view->state) {
    case VIEWER_START:
        if (view->timer == 2) {
            Ov007_OpenMonsterScript(view);
            view->state = VIEWER_RUN;
            view->timer = 0;
        }
        break;
    case VIEWER_RUN:
        if (func_02021584(view->card) == 0) {
            view->card = 0;
            view->state = VIEWER_DONE;
            view->timer = 0;
        } else {
            Ov007_UpdateAttack(view);
        }
        break;
    case VIEWER_DONE:
        return 1;
    }
    view->timer++;
    return 0;
}
