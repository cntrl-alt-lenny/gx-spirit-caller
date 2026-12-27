#include "../game/ov002_view.h"

extern char data_ov002_022d1330[];
extern void Ov002_ClearSelectableMasks(void *board);

void Ov002_SetActionMenuActive(Ov002ActionMenu *menu, u16 active) {
    int i = 0;

    menu->active = active;
    menu->timer = 0;
    menu->count = 0;
    menu->selection.location.area = NO_ACTION_AREA;
    if (menu->active != 0) {
        for (; i < ACTION_BUTTONS; i++) {
            menu->actions[i] = -1;
        }
    } else {
        for (; i < ACTION_BUTTONS; i++) {
            menu->actions[i] = -1;
        }
    }
    Ov002_ClearSelectableMasks(data_ov002_022d1330);
}
