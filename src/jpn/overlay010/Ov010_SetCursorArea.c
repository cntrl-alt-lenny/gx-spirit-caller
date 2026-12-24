#include "../game/ov010_core.h"

/* Sets the area and allows all of its rows. */
void Ov010_SetCursorArea(Cursor *cursor, const Area *area) {
    cursor->area.left = area->left;
    cursor->area.top = area->top;
    cursor->area.right = area->right;
    cursor->area.bottom = area->bottom;
    cursor->min = 0;
    cursor->max = (cursor->area.bottom - cursor->area.top) / cursor->rowHeight - 1;
}
