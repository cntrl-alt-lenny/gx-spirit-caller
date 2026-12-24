#include "../game/ov005_core.h"

/* Does nothing during another scroll or at the end. */
void Ov005_ScrollTreeListDown(TreeList *list, int time) {
    if (list->direction != LIST_STILL) {
        return;
    }
    {
        int shown = Ov005_CountShownItems(list->tree, list->levels);
        int visible = Ov005_GetVisibleRowCount(list);
        int last = shown - visible - 1;

        if (list->y > last * 16) {
            return;
        }
        list->timer = time;
        list->duration = time;
        list->direction = LIST_GOES_DOWN;
        list->startY = list->y;
    }
}
