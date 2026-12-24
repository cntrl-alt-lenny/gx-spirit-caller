#include "../game/ov015_core.h"

int Ov015_IsButtonDown(TouchButton *button) {
    int down;

    switch (button->kind) {
    case BUTTON_PUSH:
        down = button->state == PUSH_DOWN;
        break;
    case BUTTON_SWITCH:
        if (button->state == SWITCH_OFF) {
            down = 0;
        } else {
            down = 1;
        }
        break;
    default:
        down = 0;
        break;
    }
    return down;
}
