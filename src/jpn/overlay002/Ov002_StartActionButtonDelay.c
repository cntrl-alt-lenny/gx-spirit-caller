#include "../game/ov002_buttons.h"

extern void Ov002_SetCardTextView(int showText);

void Ov002_StartActionButtonDelay(Ov002ActionMenu *obj, int button) {
    int delay;

    if (obj->actions[button] < 0) {
        return;
    }
    obj->current = button;
    if (gOv002_DuelScene.cardText != 0) {
        Ov002_SetCardTextView(0);
    }
    obj->timer = 7;
    delay = gOv002_DuelScene.inputDelay;
    if (delay < 8) {
        delay = 8;
    }
    gOv002_DuelScene.inputDelay = delay;
}
