#include "../game/ov005_local.h"

#define LIST_SCROLL ((list->x & 0xff) | SCROLL_Y((list->y & 0xff) - list->window.top))

void Ov005_SendTreeListScroll(TreeList *list) {
    switch (list->background) {
    case 0:
        REG_DB_BG0OFS = LIST_SCROLL;
        break;
    case 1:
        REG_DB_BG1OFS = LIST_SCROLL;
        break;
    case 2:
        REG_DB_BG2OFS = LIST_SCROLL;
        break;
    case 3:
        REG_DB_BG3OFS = LIST_SCROLL;
        break;
    }
}
