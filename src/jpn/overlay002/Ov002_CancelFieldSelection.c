#include "../game/ov002_buttons.h"
#include "../game/ov002_field_selection.h"

void Ov002_CancelFieldSelection(Ov002ActionMenu *obj) {
    int delay;

    if (Ov002_CanCancelFieldSelection(1) == 0) {
        return;
    }
    Ov002_ClearSelectionAction();
    Ov002_SetActionMenuActive(obj, 0);
    delay = gOv002_DuelScene.inputDelay;
    if (delay < 8) {
        delay = 8;
    }
    gOv002_DuelScene.inputDelay = delay;
    obj->hover = 4;
    obj->pressed = 1;
}
