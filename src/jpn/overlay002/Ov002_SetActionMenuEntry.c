#include "../game/ov002_view.h"

/* A negative action leaves the button as it is. */
void Ov002_SetActionMenuEntry(Ov002ActionMenu *menu, int button, int action) {
    if (action < 0) {
        return;
    }
    if (action != menu->actions[button]) {
        menu->actions[button] = action;
    }
}
