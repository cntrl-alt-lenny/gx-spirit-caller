#include "../game/ov005_core.h"

int Ov005_GetVisibleRowCount(TreeList *list) {
    int shown = Ov005_CountShownItems(list->tree, list->levels);
    int fitting = (list->window.bottom - list->window.top) / 16;
    int count = fitting;

    if (shown <= fitting) {
        count = shown;
    }
    return count;
}
