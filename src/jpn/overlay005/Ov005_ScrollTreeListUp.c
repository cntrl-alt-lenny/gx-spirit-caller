#include "../game/ov005_core.h"

/* Does nothing during another scroll or at the top. */
void Ov005_ScrollTreeListUp(TreeList *list, int time) {
    if (list->direction) {
        return;
    }
    if (list->y < 16) {
        return;
    }
    list->timer = time;
    list->duration = time;
    list->direction = LIST_GOES_UP;
    list->startY = list->y;
}
