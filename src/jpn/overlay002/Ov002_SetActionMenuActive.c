struct Ov002BoardMarkers;
#include "../game/ov002_view.h"

extern Ov002BoardView gOv002_BoardView;
extern void Ov002_ClearSelectableMasks(struct Ov002BoardMarkers *board);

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
    Ov002_ClearSelectableMasks(&gOv002_BoardView.markers);
}
