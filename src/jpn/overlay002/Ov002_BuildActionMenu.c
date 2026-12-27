#include "../game/ov002_buttons.h"

void Ov002_BuildActionMenu(Ov002ActionMenu *menu, int mask) {
    int action;
    int button;

    button = 0;
    action = button;
    menu->count = 0;
    while (action < 11 && button < ACTION_BUTTONS) {
        if (mask & (1 << action)) {
            menu->actions[button] = action;
            button++;
            menu->count++;
        }
        action++;
    }
    while (button < ACTION_BUTTONS) {
        int index = button;
        button++;
        menu->actions[index] = -1;
    }
}
